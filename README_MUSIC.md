# Blink Russia music configuration

The existing in-car radio reads its station list from `music.json`; URLs are not hardcoded in Pawn.

## Install

1. Copy the repository's `music.json` into the SA-MP server's `scriptfiles/music.json`.
2. Replace the example URLs with direct HTTP(S) links to MP3 files or streams.
3. Restart the gamemode, or use `/musicreload` as an administrator with level 10 or higher.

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
    }
  ]
}
```

The current radio tablet has three station buttons, so up to three valid stations are loaded. Each entry must contain string fields `name` and `url`. URLs must begin with `http://` or `https://`. The client must be able to access the URL directly; a YouTube/Spotify page URL is not a direct MP3 URL.

The parser is pure Pawn and adds no server plugin. It is vendored in `br_modules/br_json_parser.inc`; its MIT license is kept in `br_modules/JSON_PARSER_LICENSE.txt`.

Playback uses SA-MP's `PlayAudioStreamForPlayer` native. The server does not download the MP3: it sends the URL to each client in the vehicle, and the client streams the audio.
