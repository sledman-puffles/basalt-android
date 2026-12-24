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
| Custom Linux client | `linux/basalt` verified for launch, stop, status, exec (scheduled and direct), errors, autoexec, workspace, and the external mode switch. |
| External mode (injected) | Full support. External ptrace injection without preload is verified on Nightcap: CLI launch, session, both hooks, readiness, scheduled script (`return 21*2` -> 42), and `identifyexecutor()` -> `Decode` worked. The sudo/pkexec fallback is implemented but was not exercised because direct ptrace worked and sudo needs a password here. |
| Internal mode (preload) | Limited support: verified direct commands and one-hook startup. Scheduled mode and workspace APIs are disabled. Not tested against detection. |
| Desktop window | `linux/basalt gui` opens outside Roblox with backend and mode controls, editor, Run, and output. Layout viewed; buttons use the verified CLI. |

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
