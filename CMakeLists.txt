cmake_minimum_required(VERSION 4.3)
project(HtfPoints VERSION 0.1.6 LANGUAGES CXX)
option(SANITIZE "Run the tests with sanitizers and measure their coverage" OFF)

find_path(BZFS_INCLUDE_DIR bzfsAPI.h PATH_SUFFIXES bzflag REQUIRED)
add_library(bzfs INTERFACE)
target_compile_features(bzfs INTERFACE cxx_std_23)
target_include_directories(bzfs SYSTEM INTERFACE "${BZFS_INCLUDE_DIR}")

if(SANITIZE)
  set(SANITIZERS -fsanitize=address,undefined -fno-sanitize-recover=all -shared-libasan)
  set(COVERAGE -fprofile-instr-generate -fcoverage-mapping)
  target_compile_options(bzfs INTERFACE ${SANITIZERS} ${COVERAGE})
  target_link_options(bzfs INTERFACE ${SANITIZERS} ${COVERAGE})
endif()

add_library(${PROJECT_NAME} MODULE "src/${PROJECT_NAME}.cpp")
target_compile_definitions(${PROJECT_NAME} PRIVATE PLUGIN_NAME="${PROJECT_NAME} ${PROJECT_VERSION}")
target_link_libraries(${PROJECT_NAME} PRIVATE bzfs)
set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")
install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION ".")

enable_testing()
add_subdirectory(tests)
