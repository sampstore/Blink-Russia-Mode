# Blink Russia music configuration

The in-car radio loads its playlist from `scriptfiles/music.json`. Station URLs are not hardcoded in Pawn.

## Install

1. Copy the repository's `music.json` into the SA-MP server's `scriptfiles/music.json`.
2. Edit the file as UTF-8 **without a BOM**.
3. Replace the sample URLs with direct HTTP(S) MP3 file/stream URLs.
4. Restart the gamemode, or use `/musicreload` as an administrator with level 10 or higher.

## Format

```json
{
  "stations": [
    {
      "name": "REDLINE BASS",
      "url": "https://your-host.example/audio/redline-bass.mp3"
    },
    {
      "name": "NIGHTSHIFT SUB",
      "url": "https://your-host.example/audio/nightshift-sub.mp3"
    },
    {
      "name": "OVERDRIVE 808",
      "url": "https://your-host.example/audio/overdrive-808.mp3"
    },
    {
      "name": "YOUR NEXT TRACK",
      "url": "https://your-host.example/audio/track-04.mp3"
    }
  ]
}
```

Each entry needs string fields `name` and `url`. Up to **32** valid tracks are loaded. The radio tablet shows three tracks per page; use **PREV PAGE** and **NEXT PAGE** to browse the full list. Selecting a track starts it for the driver and all passengers in that vehicle.

Names may contain Russian text: UTF-8 names are converted to Windows-1251 for SA-MP textdraws. URLs must begin with `http://` or `https://`. Use a direct audio URL, not a YouTube/Spotify webpage. The client must be able to access the host.

The JSON parser is pure Pawn and adds no server plugin. It is vendored in `br_modules/br_json_parser.inc`; its MIT license is kept in `br_modules/JSON_PARSER_LICENSE.txt`.

Playback uses SA-MP's `PlayAudioStreamForPlayer` native. The server sends the URL to each client in the vehicle; each client streams the audio itself. MP3 audio streams are supported by the native.
