# CLAUDE.md

C++ plugin for the BZFlag server, built, checked and tested in Docker against the real server.

## Commands

Everything runs in containers without network access, so the host needs only Docker and `just`. Never install or run
compilers, CMake or BZFlag for it on the host. Each recipe starts a container and removes it when done.

- `just fix`: lint fixes and formatting, then everything in `just check`. Run it after every change and resolve
  everything it reports. The configuration is strict on purpose: fix the code instead of loosening it.
- `just check`: the same without changing files: formatting, lint, and the tests of every build.
- `just test <arguments>`: only the tests of the sanitized build. Arguments go to ctest, e.g. `just test -R <name>`.
- `just build`: the plugin, tested and stripped, into `plugins`. This is the file that releases carry.
- `just move`: the same, then copies it to the neighboring `bzfs` repository.
- `just container-build`: rebuilds the image. Run it after changing the `Containerfile`.
- `just container-prune` wipes all unused Docker data on the machine, other projects' included: leave it to the user.

## Strictness

- clang-tidy runs with all checks. Only those for other projects' conventions, and those that contradict the style of
  this code, are off. To silence a check, use `// NOLINTNEXTLINE(<check>): <reason>`.
- All warnings are errors, with `-Weverything` of clang and the static analyzer of GCC.
- The tests run in three builds: `release`, which is what ships, `gcc`, and `sanitize` with the address and undefined
  behavior sanitizers. The last one also measures coverage, and fails below 100 % of the lines and branches of `src`.

## Structure

- `src`: the plugin.
- `tests/Harness.hpp`: a second plugin that the server loads next to the real one. It adds bots and lets them play, one
  step per tick of the server. A scenario is a coroutine: `co_yield {}` waits for the next tick, by which the server has
  delivered its messages.
- `tests/HtfPointsTest.cpp`: the scenarios. Each is also listed in `tests/CMakeLists.txt`, with the configuration of the
  plugin and the options of the server it needs, and runs in a server of its own.
- `tests/Harness.*`, `tools` and the configuration in the root are the same in all plugin repositories, apart from
  names. Carry a change in them over to the others: `htf-points`, `impersonator`, `no-stealth` and `streak-limiter`.

## Conventions

- The source of BZFlag is the reference for what the server does, since its API is barely documented. Events often fire
  before the server updates its own state, such as scores.
- Code in `tests` may call functions of the server that are not in its API, but `src` may not.

## Versions

- The version in `CMakeLists.txt` is the one that the plugin reports to the server. Set it to the next tag before
  tagging.
- BZFlag is pinned in the `Containerfile`, to the version that the `bzfs` repository runs. So is Fedora, which decides
  the versions of the compilers and of the C++ library that the plugin needs at runtime.
