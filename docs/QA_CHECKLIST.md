# Legacy RP 2.0 — QA checklist

Run these checks on the target SA-MP 0.3.7 R2 Linux server after compiling the gamemode.

## Startup and database
- [ ] All required Linux plugins load without architecture or missing-native errors.
- [ ] The server log contains the MySQL connection success message.
- [ ] An unavailable database produces an in-game retry panel rather than an immediate kick.
- [ ] Retrying after correcting the database connection switches to registration or login.

## Registration and login
- [ ] A new nickname displays the registration TextDraw panel after the account lookup.
- [ ] Clicking registration opens the protected password dialog.
- [ ] Passwords shorter than 6 or longer than 64 characters are rejected.
- [ ] Successful registration creates exactly one account and one character.
- [ ] Existing nicknames display the login panel.
- [ ] A wrong password returns the player to the login panel.
- [ ] A correct password opens the spawn selector.

## Spawn and gameplay gating
- [ ] All four spawn choices work: last location, Los Santos, San Fierro and Las Venturas.
- [ ] Commands and local chat remain unavailable before spawn selection.
- [ ] The HUD appears only after the player spawns.
- [ ] /help, /mm, /stats, /spawn, /me, /do and /b work after login.
- [ ] Unknown commands show the command-reference dialog.
- [ ] Local chat is restricted by distance, interior and virtual world.

## Persistence and sessions
- [ ] Reconnecting restores money, level, skin, deaths and saved position.
- [ ] A stale callback from a disconnected session cannot modify a new session.
- [ ] Gamemode restart does not produce invalid PlayerTextDraw operations.

Compilation and runtime tests must be completed with the target Pawn compiler and Linux SA-MP server before public deployment.
