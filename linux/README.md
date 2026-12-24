# Basalt Linux client

`linux/basalt` is the Linux x86_64 client for Basalt. It has a command-line
interface and an external desktop window (`basalt gui`). It starts a Roblox
Android-translation client in Flatpak and talks to the Basalt library inside it
through the shared channel directory. External mode injects the library from
outside with ptrace under sudo/pkexec. Internal mode uses the sandbox preload path.

## Requirements

- Linux x86_64
- Python 3
- Tkinter (`python3-tk`) for the desktop window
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
./linux/basalt launch                    # start Nightcap in external mode
./linux/basalt launch --mode internal    # start Nightcap in internal mode
./linux/basalt launch --backend sober    # start Sober instead (experimental)
./linux/basalt status                    # show session and process state
./linux/basalt exec -e 'return 1 + 1'    # run Lua
./linux/basalt exec script.luau          # run a Lua file
./linux/basalt exec --direct -e 'return 1 + 1'
./linux/basalt repl                      # interactive Lua prompt
./linux/basalt log --lines 50            # show the engine log
./linux/basalt workspace script.luau     # copy a script to autoexec
./linux/basalt gui                       # open the external desktop window
./linux/basalt stop                      # stop the client
```

## Modes

Choose a mode at launch with `--mode` or with the mode buttons in the desktop
window. `exec` and `repl` use the active launch mode. To change mode, launch
again with the other mode; `launch` stops the old client first.

| Mode | Support | Footprint |
| --- | --- | --- |
| `external` | Full support: scheduled scripts, `task`, `loadstring`, `readfile`, `writefile`, `identifyexecutor`, HTTP helper, autoexec, and direct mode. | Launches Roblox without preload, then injects from outside with `ptrace`. Tries direct ptrace first and falls back to `sudo`/`pkexec` if permission is denied. Two inline hooks and the scheduler env. Higher detection surface. |
| `internal` | Limited support: direct scripts only. No scheduler, autoexec, workspace APIs, `loadstring`, or `identifyexecutor`. | Preloaded at launch through `/etc/ld.so.preload` inside the sandbox. One inline hook only and no scheduler env. No sudo needed. Smaller footprint. |

The internal mode has a smaller footprint, but it is not a guarantee against
detection or anti-tamper. Scripts that need scheduled mode fail with an error
in internal mode.

## Desktop window

```sh
./linux/basalt gui
```

The window has a Backend selector, an External/Internal mode switch, Launch,
Stop, Refresh, a Luau editor (Open, Save, Clear, Run), and an output console.
`Ctrl+Enter` runs the editor contents. The window runs outside Roblox and uses
the same local channel as the command-line client.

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

- Internal mode loads the library by writing `/etc/ld.so.preload` inside the
  Flatpak sandbox only. The host `/etc/ld.so.preload` is not changed.
- External mode does not use `/etc/ld.so.preload`. It starts Roblox normally,
  finds the engine PID, and uses a small `ptrace` injector to call `dlopen`
  inside the process with the library path. It tries direct ptrace first. If
  permission is denied, it reruns only the injection helper with `sudo` (or
  `pkexec` when there is no terminal). The desktop window stays a normal user
  process. Run `basalt launch` in a terminal if `pkexec` cannot show a password
  prompt.
- External mode still runs the executor inside the Roblox VM. Lua cannot run
  fully outside the process because the VM lives inside Roblox.
- Scheduled mode is the default. It supports `task`, `loadstring`, `readfile`,
  `writefile`, and `identifyexecutor`.
- Nightcap command execution was tested on the unauthenticated login screen.
  Joining a real game and testing a VM change are not verified yet.
- Sober has anti-tamper. The engine is detected and hooks start, but command
  execution is not verified and Sober should be treated as experimental. Use
  Nightcap as the supported backend.
