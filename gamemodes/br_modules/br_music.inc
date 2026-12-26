#if defined _br_music_included
    #endinput
#endif
#define _br_music_included

// Pure-Pawn JSON parser. No additional server plugin is required.
#define JSON_MAX_NODES          (256)
#define JSON_MAX_VALUE_LEN      (1024)
#define JSON_MAX_STRING_LEN     (8192)
#define JSON_SERIALIZE_BUFFER   (8192)
#include "br_json_parser.inc"

#define BR_MUSIC_NAME_LEN       (64)

new gRadioStationCount;
new gRadioPage[MAX_PLAYERS];
new gRadioStationName[MAX_RADIO_STATIONS][BR_MUSIC_NAME_LEN];
new gRadioStationURL[MAX_RADIO_STATIONS][RADIO_URL_BUFFER_SIZE + 1];

stock bool:BR_MusicNameToCP1251(const input[], output[], outputSize)
{
    new inputPos = 0;
    new outputPos = 0;
    new inputLength = strlen(input);

    while (inputPos < inputLength)
    {
        new first = input[inputPos] & 0xFF;
        new codepoint;

        if (first < 0x80)
        {
            codepoint = first;
            inputPos++;
        }
        else if ((first & 0xE0) == 0xC0)
        {
            if (inputPos + 1 >= inputLength) return false;
            new second = input[inputPos + 1] & 0xFF;
            if ((second & 0xC0) != 0x80) return false;
            codepoint = ((first & 0x1F) << 6) | (second & 0x3F);
            inputPos += 2;
        }
        else if ((first & 0xF0) == 0xE0)
        {
            if (inputPos + 2 >= inputLength) return false;
            new second = input[inputPos + 1] & 0xFF;
            new third = input[inputPos + 2] & 0xFF;
            if ((second & 0xC0) != 0x80 || (third & 0xC0) != 0x80) return false;
            codepoint = ((first & 0x0F) << 12) | ((second & 0x3F) << 6) | (third & 0x3F);
            inputPos += 3;
        }
        else if ((first & 0xF8) == 0xF0)
        {
            // Supplementary Unicode characters are not representable in CP1251.
            if (inputPos + 3 >= inputLength) return false;
            if ((input[inputPos + 1] & 0xC0) != 0x80 ||
                (input[inputPos + 2] & 0xC0) != 0x80 ||
                (input[inputPos + 3] & 0xC0) != 0x80) return false;
            inputPos += 4;
            codepoint = '?';
        }
        else return false;

        new converted = '?';
        if (codepoint <= 0x7F)
            converted = codepoint;
        else if (codepoint >= 0x0410 && codepoint <= 0x044F)
            converted = 0xC0 + (codepoint - 0x0410);
        else if (codepoint == 0x0401)
            converted = 0xA8;
        else if (codepoint == 0x0451)
            converted = 0xB8;
        else if (codepoint >= 0x0402 && codepoint <= 0x040F)
            converted = 0x80 + (codepoint - 0x0402);
        else if (codepoint >= 0x0452 && codepoint <= 0x045F)
            converted = 0x90 + (codepoint - 0x0452);
        else
        {
            switch (codepoint)
            {
                case 0x00A0: converted = 0xA0;
                case 0x2013: converted = 0x96;
                case 0x2014: converted = 0x97;
                case 0x2018: converted = 0x91;
                case 0x2019: converted = 0x92;
                case 0x201C: converted = 0x93;
                case 0x201D: converted = 0x94;
                case 0x20AC: converted = 0x88;
            }
        }

        if (outputPos >= outputSize - 1) return false;
        output[outputPos++] = converted;
    }

    output[outputPos] = EOS;
    return true;
}

stock bool:BR_MusicURLIsValid(const url[])
{
    if (strfind(url, "https://", true) == 0) return true;
    if (strfind(url, "http://", true) == 0) return true;
    return false;
}

stock BR_LoadMusicConfig()
{
    gRadioStationCount = 0;

    for (new i = 0; i < MAX_RADIO_STATIONS; i++)
    {
        gRadioStationName[i][0] = EOS;
        gRadioStationURL[i][0] = EOS;
    }

    new document = JSON_INVALID_DOCUMENT;
    if (!JSON_ParseFile("music.json", document))
    {
        new error[128];
        JSON_GetErrorMessage(document, error, sizeof(error));
        printf("[Blink Russia] music.json: failed to parse: %s", error);

        if (document != JSON_INVALID_DOCUMENT)
            JSON_DestroyDocument(document);
        return 0;
    }

    new root = JSON_GetRootNode(document);
    if (!JSON_IsObject(root))
    {
        print("[Blink Russia] music.json: root must be a JSON object.");
        JSON_DestroyDocument(document);
        return 0;
    }

    new stations = JSON_GetObjectChild(root, "stations");
    if (!JSON_IsArray(stations))
    {
        print("[Blink Russia] music.json: required array 'stations' is missing.");
        JSON_DestroyDocument(document);
        return 0;
    }

    new sourceCount = JSON_GetArraySize(stations);
    for (new i = 0; i < sourceCount && gRadioStationCount < MAX_RADIO_STATIONS; i++)
    {
        new item = JSON_GetArrayElement(stations, i);
        if (!JSON_IsObject(item)) continue;

        new nameNode = JSON_GetObjectChild(item, "name");
        new urlNode = JSON_GetObjectChild(item, "url");
        if (!JSON_IsString(nameNode) || !JSON_IsString(urlNode))
        {
            printf("[Blink Russia] music.json: station %d skipped (name/url must be strings).", i + 1);
            continue;
        }

        new nameUTF8[BR_MUSIC_NAME_LEN * 3];
        new name[BR_MUSIC_NAME_LEN];
        new url[RADIO_URL_BUFFER_SIZE + 1];
        JSON_GetString(nameNode, nameUTF8, sizeof(nameUTF8));
        JSON_GetString(urlNode, url, sizeof(url));

        if (!BR_MusicNameToCP1251(nameUTF8, name, sizeof(name)))
        {
            printf("[Blink Russia] music.json: station %d skipped (invalid or overlong UTF-8 name).", i + 1);
            continue;
        }

        // Keep station labels compact enough for the existing radio tablet.
        if (strlen(name) > 28) name[28] = EOS;

        if (!strlen(name) || !strlen(url) || !BR_MusicURLIsValid(url))
        {
            printf("[Blink Russia] music.json: station %d skipped (empty name or URL is not HTTP/HTTPS).", i + 1);
            continue;
        }

        format(gRadioStationName[gRadioStationCount], BR_MUSIC_NAME_LEN, "%s", name);
        format(gRadioStationURL[gRadioStationCount], RADIO_URL_BUFFER_SIZE + 1, "%s", url);
        gRadioStationCount++;
    }

    JSON_DestroyDocument(document);

    printf("[Blink Russia] Music config loaded: %d/%d station(s).",
        gRadioStationCount, MAX_RADIO_STATIONS);

    if (sourceCount > MAX_RADIO_STATIONS)
        printf("[Blink Russia] music.json has %d entries; only the first %d are supported by the current radio tablet.",
            sourceCount, MAX_RADIO_STATIONS);

    return gRadioStationCount;
}

stock GetRadioStationName(stationid, output[], outputSize)
{
    if (stationid < 1 || stationid > gRadioStationCount)
        return format(output, outputSize, "EMPTY SLOT"), 0;

    format(output, outputSize, "%s", gRadioStationName[stationid - 1]);
    return 1;
}

stock GetRadioStationURL(stationid, output[], outputSize)
{
    if (stationid < 1 || stationid > gRadioStationCount)
    {
        output[0] = EOS;
        return 0;
    }

    format(output, outputSize, "%s", gRadioStationURL[stationid - 1]);
    return 1;
}
