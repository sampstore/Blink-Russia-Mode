# Legacy RP dependencies — Linux / SA-MP 0.3.7 R2

This project targets a native Linux SA-MP server. Install Linux `.so` plugins and matching Pawn includes. Do not use Windows DLL builds.

Copy plugin binaries into `plugins/` and Pawn include files into the compiler's `pawno/include/` directory.

## Required plugins and includes

| Component | Linux plugin | Pawn include | Purpose | Upstream |
|---|---|---|---|---|
| BlueG MySQL R41-4 | `mysql.so` | `a_mysql.inc` | Accounts and character persistence | https://github.com/pBlueG/SA-MP-MySQL/releases |
| sscanf | `sscanf.so` | `sscanf2.inc` | Parameter parsing | https://github.com/Y-Less/sscanf/releases |
| Streamer | `streamer.so` | `streamer.inc` | Dynamic world entities | https://github.com/samp-incognito/samp-streamer-plugin/releases |
| bcrypt-samp | `bcrypt-samp.so` | `bcrypt.inc` | Password hashing and verification | https://github.com/lassir/bcrypt-samp |
| Pawn.CMD | `pawncmd.so` | `Pawn.CMD.inc` (usually installed as `Pawn.CMD`) | Command processor | https://github.com/katursis/Pawn.CMD |

## Development / diagnostics

| Component | Linux plugin | Include | Purpose | Upstream |
|---|---|---|---|---|
| CrashDetect | `crashdetect.so` | `crashdetect.inc` (optional) | Runtime errors and stack traces | https://github.com/sa-mp-kr/samp-plugin-crashdetect/releases |

CrashDetect is useful during development and may be removed from the production plugin list after testing.

## Include files

- `a_samp.inc` — supplied with the SA-MP server package.
- `a_mysql.inc` — supplied by BlueG MySQL.
- `sscanf2.inc` — supplied by sscanf.
- `streamer.inc` — supplied by Streamer.
- `bcrypt.inc` — supplied by bcrypt-samp.
- `Pawn.CMD` / `Pawn.CMD.inc` — supplied by Pawn.CMD.

Use the include filename provided by the exact Pawn.CMD release/package; keep it consistent with the include directive in `legacy.pwn`.

## server.cfg

Linux plugin line:

```cfg
plugins mysql.so sscanf.so streamer.so bcrypt-samp.so pawncmd.so crashdetect.so
```

Some MySQL release packages distinguish dynamic and static plugin builds. Follow the selected release's Linux README and use its actual filename.

Do not download random re-uploads of plugin binaries. Verify that every `.so` loads on the target SA-MP 0.3.7 R2 server.
