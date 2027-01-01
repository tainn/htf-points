# htf-points

Plugin to award points in the `hold-the-flag` mode, where players capture the flag of their own team

- a player who captures their own flag gains a win, and is told so
- their team gains a win as well, instead of the loss that the server would count
- captures of enemy flags are scored by the server as usual

```sh
-loadplugin HtfPoints.so
```

The server has to run in the capture-the-flag mode, `-c`

## Install

Made for BZFlag 2.4.32 on x86-64 Linux

- download `HtfPoints.so` from the [latest release](https://github.com/tainn/htf-points/releases/latest), or build it
- pass its path to `-loadplugin`, either as an argument of `bzfs` or in its configuration file

## Build

Requires only Docker and [just](https://just.systems)

```sh
just build
```

The plugin ends up in `plugins`, after its tests have passed in a real server. Run `just check` for the linters and all tests
