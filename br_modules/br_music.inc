#if defined _br_music_included
    #endinput
#endif
#define _br_music_included

// Pure-Pawn JSON parser. No additional server plugin is required.
#define JSON_MAX_NODES          (256)
#define JSON_MAX_VALUE_LEN      (1024)
#define JSON_MAX_STRING_LEN     (4096)
#define JSON_SERIALIZE_BUFFER   (4096)
#include "br_json_parser.inc"

#define BR_MUSIC_NAME_LEN       (64)

new gRadioStationCount;
new gRadioStationName[RADIO_STATION_COUNT][BR_MUSIC_NAME_LEN];
new gRadioStationURL[RADIO_STATION_COUNT][RADIO_URL_BUFFER_SIZE + 1];

stock bool:BR_MusicURLIsValid(const url[])
{
    if (strfind(url, "https://", true) == 0) return true;
    if (strfind(url, "http://", true) == 0) return true;
    return false;
}

stock BR_LoadMusicConfig()
{
    gRadioStationCount = 0;

    for (new i = 0; i < RADIO_STATION_COUNT; i++)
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
    for (new i = 0; i < sourceCount && gRadioStationCount < RADIO_STATION_COUNT; i++)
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

        new name[BR_MUSIC_NAME_LEN];
        new url[RADIO_URL_BUFFER_SIZE + 1];
        JSON_GetString(nameNode, name, sizeof(name));
        JSON_GetString(urlNode, url, sizeof(url));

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
        gRadioStationCount, RADIO_STATION_COUNT);

    if (sourceCount > RADIO_STATION_COUNT)
        printf("[Blink Russia] music.json has %d entries; only the first %d are supported by the current radio tablet.",
            sourceCount, RADIO_STATION_COUNT);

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
