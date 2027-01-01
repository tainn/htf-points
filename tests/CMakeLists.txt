find_program(BZFS bzfs REQUIRED)

set(TEST_PLUGIN ${PROJECT_NAME}Test)
add_library(${TEST_PLUGIN} MODULE "${TEST_PLUGIN}.cpp" "Harness.cpp")
target_compile_definitions(${TEST_PLUGIN} PRIVATE PLUGIN_NAME="${PROJECT_NAME} ${PROJECT_VERSION}")
target_link_libraries(${TEST_PLUGIN} PRIVATE bzfs)
set_target_properties(${TEST_PLUGIN} PROPERTIES PREFIX "")
# GCC misjudges the coroutines of its own standard library
target_compile_options(${TEST_PLUGIN} PRIVATE "$<$<CXX_COMPILER_ID:GNU>:-fno-analyzer;-Wno-null-dereference>")

# bzfs leaves PlayerInfo::wasRabbit of bots uninitialized, so their kills are only judged right in zeroed memory
set(TEST_ENVIRONMENT "MALLOC_PERTURB_=255")
if(SANITIZE)
  execute_process(
    COMMAND "${CMAKE_CXX_COMPILER}" "-print-file-name=libclang_rt.asan.so"
    OUTPUT_VARIABLE SANITIZER_RUNTIME
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY
  )
  list(APPEND TEST_ENVIRONMENT
    "ASAN_OPTIONS=detect_leaks=0:malloc_fill_byte=0"
    "LD_PRELOAD=${SANITIZER_RUNTIME}"
    "LLVM_PROFILE_FILE=${PROJECT_BINARY_DIR}/coverage/%p.profraw"
  )
endif()

# The builds are tested at the same time, so each has ports of its own
set(PORT ${FIRST_PORT})
function(add_scenario NAME)
  cmake_parse_arguments(PARSE_ARGV 1 SCENARIO "" "CONFIG" "SERVER")
  math(EXPR NEXT_PORT "${PORT} + 1")
  set(PORT ${NEXT_PORT} PARENT_SCOPE)
  if(NOT DEFINED SCENARIO_CONFIG)
    set(SCENARIO_CONFIG "")
  endif()
  if(NOT DEFINED SCENARIO_SERVER)
    set(SCENARIO_SERVER "")
  endif()
  add_test(NAME ${NAME}
    COMMAND "${BZFS}" -d -p ${PORT} -noMasterBanlist -a 0 0 -set _explodeTime 0 ${SCENARIO_SERVER}
      -loadplugin "$<TARGET_FILE:${PROJECT_NAME}>,${SCENARIO_CONFIG}"
      -loadplugin "$<TARGET_FILE:${TEST_PLUGIN}>,${NAME}"
  )
  set_tests_properties(${NAME} PROPERTIES
    ENVIRONMENT "${TEST_ENVIRONMENT}"
    FAIL_REGULAR_EXPRESSION "FAILED;Sanitizer;runtime error"
    PASS_REGULAR_EXPRESSION "PASSED ${NAME}:"
    TIMEOUT 20
  )
endfunction()

add_scenario(awards-own-flag SERVER -c)
add_scenario(leaves-enemy-flag-alone SERVER -c)
add_scenario(ignores-other-events SERVER -c)
