# Basalt Linux client

`linux/basalt` is a small command-line client for the Linux x86_64 port of
Basalt. It starts a Roblox Android-translation client in Flatpak with the
preload library and talks to it through the shared channel directory.

## Requirements

- Linux x86_64
- Python 3
- Flatpak
- Nightcap (`io.github.CoderDayton.nightcap`, the default) and/or Sober
  (`org.vinegarhq.Sober`)
- Roblox 2.750.2046 x86_64 inside that Flatpak app

## Build the library

```sh
make -C native PLATFORM=linux MODE=development -j4
```

The output is `native/libbasalt-linux-x86_64-dev.so`. A release build uses
`MODE=release` and produces `native/libbasalt-linux-x86_64.so`. The client
prefers the release library when it exists. To use a specific file instead:

```sh
export BASALT_LINUX_LIB=/path/to/libbasalt-linux-x86_64-dev.so
```

## Use the client

```sh
./linux/basalt launch                    # start Nightcap with the executor
./linux/basalt launch --backend sober    # start Sober instead
./linux/basalt status                    # show session and process state
./linux/basalt exec -e 'return 1 + 1'    # run Lua in scheduled mode
./linux/basalt exec script.luau          # run a Lua file
./linux/basalt exec --direct -e 'return 1 + 1'
./linux/basalt repl                      # interactive Lua prompt
./linux/basalt log --lines 50            # show the engine log
./linux/basalt workspace script.luau     # copy a script to autoexec
./linux/basalt stop                      # stop the client
```

`launch` accepts `--place <id>` or `--uri <roblox-uri>` to choose a game, and
`--wait <seconds>` to change the startup timeout. `exec` accepts `--timeout`,
`--verbose` to print the raw result log, and `--backend`.

You can symlink the client into your PATH:

```sh
ln -s "$PWD/linux/basalt" ~/.local/bin/basalt
```

## Data layout

The client keeps all state in the Flatpak app data directory:

- Nightcap: `~/.var/app/io.github.CoderDayton.nightcap/data/basalt`
- Sober: `~/.var/app/org.vinegarhq.Sober/data/basalt`

Inside that directory:

- `channel/in/` — command files
- `channel/out/` — session, command results, and engine log
- `workspace/` — working directory for `readfile` and `writefile`
- `workspace/autoexec/` — `.lua` and `.luau` files run when a session starts

## Notes

- The library is injected by writing `/etc/ld.so.preload` inside the Flatpak
  sandbox only. The host `/etc/ld.so.preload` is not changed.
- Scheduled mode is the default. It supports `task`, `loadstring`, `readfile`,
  `writefile`, and `identifyexecutor`.
- Nightcap command execution was tested on the unauthenticated login screen.
  Joining a real game and testing a VM change are not verified yet.
- Sober has anti-tamper. The engine is detected and hooks start, but command
  execution is not verified and Sober should be treated as experimental. Use
  Nightcap as the supported backend.
