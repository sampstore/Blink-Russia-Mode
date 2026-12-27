# Legacy RP 2.0 — QA checklist

Run these checks using the target SA-MP 0.3.7 R2 Pawn compiler and Linux server.

## Build and startup
- [ ] Compile gamemodes/legacy.pwn with all required includes.
- [ ] All required Linux .so plugins load without missing-native/architecture errors.
- [ ] MySQL connects and database schema matches the gamemode version.
- [ ] Server startup has no Pawn runtime errors.

## Authentication and character data
- [ ] New account registers and creates one character.
- [ ] Existing account accepts the correct password and rejects a wrong password.
- [ ] Character loads cash, bank, skin, level, deaths, job, job rank and position.
- [ ] Disconnect/reconnect preserves all character fields.
- [ ] Five-minute autosave writes all connected logged-in character records.
- [ ] Database outage shows the retry panel and does not create duplicate accounts.

## RP gameplay
- [ ] Local IC chat obeys distance, interior and virtual world.
- [ ] /me, /do, /b, /low, /s and /w send to the intended range.
- [ ] /pay requires a nearby logged-in target and sufficient cash.
- [ ] Bank balance, deposits and withdrawals are validated against available funds.
- [ ] Payday pays only logged-in players and persists cash.

## Work and administration
- [ ] Courier work can only start near the job center.
- [ ] Checkpoint deliveries reward cash and increase job experience/rank.
- [ ] Stopping, disconnecting or dying disables the active checkpoint.
- [ ] Admin commands reject players below the required level.
- [ ] Admin level changes persist to the account record.
- [ ] /setmoney, /goto and /gethere only work for authorized admins.

Compilation and runtime tests are required before public deployment.