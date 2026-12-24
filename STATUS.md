# Status

## Linux port (Roblox 2.750.2046, x86_64)

| Area | Status |
| --- | --- |
| Linux engine init | Verified on Nightcap and Sober with 2.750.2046 build 13370089d386084707905b264a71676e09fdd532. |
| Nightcap command execution | Verified on the unauthenticated login screen: scheduled mode, direct mode, errors, autoexec, workspace file I/O, loadstring, identifyexecutor, task.wait. |
| Nightcap in-game DataModel | Not verified; no authenticated session was available. |
| Sober engine detection and hooks | Verified; libroblox is found in an anonymous memfd by build ID. |
| Sober command execution | Not verified. Sober has anti-tamper; treat it as experimental and use Nightcap. |
| VM change and recapture | Implemented, not verified in-game. |
| Custom Linux client | `linux/prism` verified for launch, stop, status, exec (scheduled and direct), errors, autoexec, workspace, and the internal/external mode switch. |
| External mode (injected) | Limited support verified on Nightcap: CLI launch with ptrace injection, session mode=external with schedule=0, direct script (`return 10+32` -> 42), `identifyexecutor`/`writefile` rejected as nil, a manual scheduled command rejected with `scheduled mode is disabled in external mode`, and autoexec did not run. The `sudo`/`pkexec` fallback is implemented but was not exercised. |
| Internal mode (preload) | Full support and default verified on the Nightcap login screen: CLI launch with mode=internal and schedule=1, scheduled script 42, `identifyexecutor()` -> `Decode`, `loadstring` 42, `writefile`/`readfile` ok, direct script 7, and autoexec ran. Not tested against detection. |
| Desktop window (Prism) | `linux/prism gui` opens Prism, a Synapse X-style dark window with custom title bar, script tabs, syntax-colored editor, Scripts sidebar, bottom action row, output drawer, and Prism Options/Open/Save dialogs. Viewed at 900x540; tab open/switch/close, autoexec listing, Open/Save file flows, Options/backends/mode, About, output drawer, roll-up, busy guards, and a read-only `status` refresh checked. Launch and Execute were not run against a live client in this pass. The default mode and mode description were later flipped to internal full/external limited; `py_compile` and a hidden-window mode default/text check passed, but the dialog was not re-viewed. |

## Android (Roblox 2.744.1081, ARM64)

| Area | Status |
| --- | --- |
| Native release build | Builds successfully with the 2.744 flags. |
| Standalone APK packaging | Local packaging works with matching client inputs. |
| Editor in a joined game | Needs investigation. The last MuMu run failed during editor startup. |
| Physical ARM64 phone | Not tested for this source revision. |
| 2.744 live compatibility suite | Not complete. |

## Android next steps

1. Capture the editor bootstrap error in a development build.
2. Fix startup, then test joining a second game in the same process.
3. Run the service, HTTP, and bypass checks against the 2.744 build.
4. Test a signed package on a physical ARM64 phone.

Older sUNC results belong to older client builds and do not describe this
revision.
