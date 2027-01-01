export HOST_UID := `id --user`

toolchain := "docker compose run --rm toolchain"

alias f := fix
alias c := check
alias t := test
alias b := build
alias m := move
alias cb := container-build
alias cdw := container-down
alias cp := container-prune-dev
alias c0 := container-prune

# command list
default:
    @just --list --unsorted

# clang-tidy lint && clang-format && _check
fix:
    {{ toolchain }} tools/fix.sh
    @just check

# lint && format && tests of the clang, gcc and sanitized builds && coverage
check:
    {{ toolchain }} tools/check.sh

# tests of the sanitized build, optionally with arguments of ctest
test *args:
    {{ toolchain }} tools/compile.sh sanitize {{ args }}

# build and test the plugin into plugins
build:
    {{ toolchain }} tools/build.sh

# _build && move the plugin to bzfs monorepo
move: build
    cp plugins/HtfPoints.so ../bzfs/plugins/

# container build && _prune-dev
container-build:
    docker compose build --pull
    @just container-prune-dev

# container down
container-down:
    docker compose down --remove-orphans
    @just container-prune-dev

# container prune of replaced images and unused build cache; keeps images and volumes
container-prune-dev:
    docker image prune --force --filter="label=project=htf-points"
    docker builder prune --force

# container prune of everything on the machine
container-prune:
    docker compose down --volumes --remove-orphans
    docker system prune --all --force --volumes
