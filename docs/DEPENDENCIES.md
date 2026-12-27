# Legacy RP dependencies (SA-MP 0.3.7 R2)

Download binaries from the official project release pages. Match the binary to the server OS (Windows DLL or Linux SO) and architecture. Copy binaries into `server/plugins/`. Copy the matching Pawn include files into `pawno/include/`.

## Required

| Component | Server binary (Windows / Linux) | Pawn include | Purpose | Download |
|---|---|---|---|---|
| BlueG MySQL R41-4 | `mysql.dll` / `mysql.so` (some packages provide static/dynamic variants) | `a_mysql.inc` | Accounts and character persistence | https://github.com/pBlueG/SA-MP-MySQL/releases |
| sscanf | `sscanf.dll` / `sscanf.so` | `sscanf2.inc` | Safe command parameter parsing | https://github.com/Y-Less/sscanf/releases |
| Streamer | `streamer.dll` / `streamer.so` | `streamer.inc` | Dynamic objects, pickups, checkpoints, map entities | https://github.com/samp-incognito/samp-streamer-plugin/releases |
| bcrypt-samp | `bcrypt-samp.dll` / `bcrypt-samp.so` | `bcrypt.inc` | Password hashing and verification | https://github.com/lassir/bcrypt-samp |

## Development / diagnostics

| Component | Binary | Include | Purpose | Download |
|---|---|---|---|---|
| CrashDetect | `crashdetect.dll` / `crashdetect.so` | `crashdetect.inc` (optional) | Runtime errors and stack traces | https://github.com/sa-mp-kr/samp-plugin-crashdetect/releases |

CrashDetect is included in the development `plugins` line. It can be removed from the production server once the mode is stable, or retained if its overhead is acceptable.

## Include files

- `a_samp.inc` — supplied with the SA-MP server package.
- `a_mysql.inc` — supplied by the BlueG MySQL release.
- `sscanf2.inc` — supplied by the sscanf release.
- `streamer.inc` — supplied by the Streamer release.
- `bcrypt.inc` — supplied by bcrypt-samp.

Do not download random re-uploads of DLL/SO files. Use the upstream release pages above and verify that the plugin actually loads on SA-MP 0.3.7 R2.

## server.cfg plugin line

Windows:
```cfg
plugins mysql sscanf streamer bcrypt-samp crashdetect
```

Linux:
```cfg
plugins mysql.so sscanf.so streamer.so bcrypt-samp.so crashdetect.so
```

Some MySQL release packages distinguish `mysql` and `mysql_static`; follow the release's own README and use the matching plugin filename. The Pawn include API must match the installed plugin release.
