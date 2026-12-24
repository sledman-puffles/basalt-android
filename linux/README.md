# Prism Linux client

`linux/prism` is the Linux x86_64 client for Prism. It has a command-line
interface and an external desktop window (`prism gui`). It starts a Roblox
Android-translation client in Flatpak and talks to the Prism library inside it
through the shared channel directory. Internal mode (default) preloads the
library inside the sandbox and has full features. External mode is limited to
direct scripts and injects the library from outside with ptrace under
sudo/pkexec.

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

The output is `native/libprism-linux-x86_64-dev.so`. A release build uses
`MODE=release` and produces `native/libprism-linux-x86_64.so`. The client
prefers the release library when it exists. To use a specific file instead:

```sh
export PRISM_LINUX_LIB=/path/to/libprism-linux-x86_64-dev.so
```

## Use the client

```sh
./linux/prism launch                    # start Nightcap in internal mode (default)
./linux/prism launch --mode external    # start Nightcap in external direct-only mode
./linux/prism launch --backend sober    # start Sober instead (experimental)
./linux/prism status                    # show session and process state
./linux/prism exec -e 'return 1 + 1'    # run Lua
./linux/prism exec script.luau          # run a Lua file
./linux/prism exec --direct -e 'return 1 + 1'
./linux/prism repl                      # interactive Lua prompt
./linux/prism log --lines 50            # show the engine log
./linux/prism workspace script.luau     # copy a script to autoexec
./linux/prism gui                       # open the external desktop window
./linux/prism stop                      # stop the client
```

## Modes

Choose a mode at launch with `--mode` or in Options in the Prism desktop
window. `exec` and `repl` use the active launch mode. To change mode, launch
again with the other mode; `launch` stops the old client first.

| Mode | Support | Loader |
| --- | --- | --- |
| `internal` (default) | Full support: scheduled scripts, `task`, `loadstring`, `readfile`, `writefile`, `identifyexecutor`, HTTP helper, autoexec, and direct mode. | Preloaded at launch through `/etc/ld.so.preload` inside the sandbox. Two inline hooks and the scheduler env. No sudo needed. |
| `external` | Limited support: direct scripts only. No scheduler, autoexec, workspace APIs, `loadstring`, `identifyexecutor`, or HTTP helper. | Launches Roblox without preload, then injects from outside with `ptrace`. Tries direct ptrace first and falls back to `sudo`/`pkexec` if permission is denied. One inline hook and no scheduler env. Higher detection surface. |

Internal mode is the full mode and the default. External mode is limited to
direct scripts; scripts that need scheduled mode fail with an error in external
mode. Neither mode is a guarantee against detection or anti-tamper.

## Desktop window

```sh
./linux/prism gui
```

The desktop window is called Prism. Its layout follows the Synapse X-style
Relapse interface: a custom title bar, script tabs, a dark Luau editor with line
numbers and syntax color, a Scripts sidebar, and a bottom action row.

- Add a tab with `+`. Click a script in the Scripts sidebar to open it in a new
  tab. The sidebar lists `.lua` and `.luau` files in the backend autoexec folder.
  Set `PRISM_SCRIPTS_DIR` or `PRISM_WORKSPACE` to use another folder.
- **Execute** (or `Ctrl+Enter` / `F5`) runs the active tab. **Clear** clears it.
  **Open File** and **Save File** use the dark Prism file dialog. **Output**
  toggles the output drawer. **Options** sets the backend and mode, refreshes
  status, and stops the client. **Launch** starts the client and **Stop** stops
  it.
- The title bar shows the state (`Offline`, `Waiting`, `Ready`, `Attached`, or
  `Error`). Its buttons roll the window up to the title bar and close it. Drag
  the title bar to move the window and drag the bottom-right grip to resize.
- `Ctrl+O` opens a file and `Ctrl+S` saves the active tab.

The window runs outside Roblox and uses the same local channel as the
command-line client.

`launch` accepts `--place <id>` or `--uri <roblox-uri>` to choose a game, and
`--wait <seconds>` to change the startup timeout. `exec` accepts `--timeout`,
`--verbose` to print the raw result log, and `--backend`.

You can symlink the client into your PATH:

```sh
ln -s "$PWD/linux/prism" ~/.local/bin/prism
```

## Data layout

The client keeps all state in the Flatpak app data directory:

- Nightcap: `~/.var/app/io.github.CoderDayton.nightcap/data/prism`
- Sober: `~/.var/app/org.vinegarhq.Sober/data/prism`

Inside that directory:

- `channel/in/` — command files
- `channel/out/` — session, command results, and engine log
- `workspace/` — working directory for `readfile` and `writefile`
- `workspace/autoexec/` — `.lua` and `.luau` files run when a session starts

## Notes

- Internal mode (full, default) loads the library by writing `/etc/ld.so.preload`
  inside the Flatpak sandbox only. The host `/etc/ld.so.preload` is not changed.
  It enables scheduled mode, autoexec, workspace file APIs, `loadstring`,
  `identifyexecutor`, and the HTTP helper.
- External mode (limited) does not use `/etc/ld.so.preload`. It starts Roblox
  normally, finds the engine PID, and uses a small `ptrace` injector to call
  `dlopen` inside the process with the library path. It tries direct ptrace
  first. If permission is denied, it reruns only the injection helper with
  `sudo` (or `pkexec` when there is no terminal). The desktop window stays a
  normal user process. Run `prism launch` in a terminal if `pkexec` cannot
  show a password prompt. External mode runs direct scripts only; `exec` and
  `repl` force direct mode.
- Both modes still run the executor inside the Roblox VM. Lua cannot run
  fully outside the process because the VM lives inside Roblox.
- In internal mode, scheduled mode is the default and supports `task`,
  `loadstring`, `readfile`, `writefile`, and `identifyexecutor`.
- Nightcap command execution was tested on the unauthenticated login screen.
  Joining a real game and testing a VM change are not verified yet.
- Sober has anti-tamper. The engine is detected and hooks start, but command
  execution is not verified and Sober should be treated as experimental. Use
  Nightcap as the supported backend.
