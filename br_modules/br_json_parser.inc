// json_parser.inc
// Pure Pawn JSON Parser for SA-MP
// Author : Nima Bastani
// Github : github.com/NimaBastani
// Telegram : @knownasnima
// Started: ~2024 (side project that got out of hand...)
// No plugins, no external crap, just pure Pawn.
// At least it works now... mostly.

#if defined _json_parser_included
    #endinput
#endif
#define _json_parser_included

#include <a_samp>
#include <string>

// ============================================================================
//                          CONFIGURATION & LIMITS
// ============================================================================

// DEBUG LOGGING
#if !defined JSON_DEBUG_LOG
    #define JSON_DEBUG_LOG false
#endif


#if !defined JSON_MAX_NODES
    #define JSON_MAX_NODES          2048
#endif

#if !defined JSON_MAX_KEY_LEN
    #define JSON_MAX_KEY_LEN        64
#endif

#if !defined JSON_MAX_VALUE_LEN
    #define JSON_MAX_VALUE_LEN      512
#endif

#if !defined JSON_MAX_DEPTH
    #define JSON_MAX_DEPTH          32
#endif

#if !defined JSON_MAX_DOCUMENTS
    #define JSON_MAX_DOCUMENTS      32
#endif

#if !defined JSON_MAX_STRING_LEN
    #define JSON_MAX_STRING_LEN     4096
#endif

#if !defined JSON_SERIALIZE_BUFFER
    #define JSON_SERIALIZE_BUFFER   8192
#endif

// ============================================================================
//                             NODE TYPES
// ============================================================================

#define JSON_TYPE_NULL              0
#define JSON_TYPE_STRING            1
#define JSON_TYPE_INT               2
#define JSON_TYPE_FLOAT             3
#define JSON_TYPE_BOOL              4
#define JSON_TYPE_OBJECT            5
#define JSON_TYPE_ARRAY             6

// ============================================================================
//                           ERROR CODES
// ============================================================================
// Added in v1.0. Should've been v0.1. Would've saved FUCKING HOURS.

#define JSON_ERROR_NONE             0
#define JSON_ERROR_INVALID_JSON     1
#define JSON_ERROR_MAX_DEPTH        2
#define JSON_ERROR_MAX_NODES        3
#define JSON_ERROR_KEY_NOT_FOUND    4
#define JSON_ERROR_TYPE_MISMATCH    5
#define JSON_ERROR_OUT_OF_BOUNDS    6
#define JSON_ERROR_INVALID_DOC      7
#define JSON_ERROR_NO_FREE_DOC      8
#define JSON_ERROR_INVALID_NODE     9
#define JSON_ERROR_PARSE_STRING     10
#define JSON_ERROR_PARSE_NUMBER     11
#define JSON_ERROR_PARSE_KEYWORD    12
#define JSON_ERROR_FILE_NOT_FOUND   13
#define JSON_ERROR_BUFFER_OVERFLOW  14

// ============================================================================
//                          INVALID HANDLES
// ============================================================================
// Using -1 as sentinel. Tried 0 first, was a nightmare.

#define JSON_INVALID_DOCUMENT       (-1)
#define JSON_INVALID_NODE           (-1)

// ============================================================================
//                         INTERNAL DATA STRUCTURES
// ============================================================================
// WTF... 4 complete rewrites of this.
// v2.0.0 supposedly fixed it. Probably didn't.

enum E_JSON_NODE
{
    bool:jn_Used,
    jn_Type,
    jn_Key[JSON_MAX_KEY_LEN],
    jn_ValueStr[JSON_MAX_VALUE_LEN],
    jn_ValueInt,
    Float:jn_ValueFloat,
    bool:jn_ValueBool,
    jn_Parent,
    jn_FirstChild,
    jn_LastChild,
    jn_NextSibling,
    jn_PrevSibling,
    jn_ChildCount,
    jn_Document
};

enum E_JSON_DOCUMENT
{
    bool:jd_Used,
    jd_RootNode,
    jd_NodeCount,
    jd_LastError,
    jd_ErrorPos,
    jd_ErrorMsg[128]
};

// ============================================================================
//                          GLOBAL STORAGE
// ============================================================================
// Static pools. Pawn hates everything, especially dynamic allocation.

static stock gJsonNodes[JSON_MAX_NODES][E_JSON_NODE];
static stock gJsonDocs[JSON_MAX_DOCUMENTS][E_JSON_DOCUMENT];
static stock gJsonInitialized = false;
static stock gUsedNodeCount = 0;  // Track used nodes to avoid tight loop exhaustion
static stock gPoolExhausted = false;  // Flag to quickly exit when pool is full

#if JSON_DEBUG_LOG == true
stock JSON_DebugLog(const msg[])
{
    new timestamp = GetTickCount();
    printf("[JSON DEBUG] [%d ms] %s | Used Nodes: %d/%d | Pool Exhausted: %d", 
        timestamp, msg, gUsedNodeCount, JSON_MAX_NODES, gPoolExhausted);
}
#endif

// Parser state
static stock gParseDoc;
static stock gParseStr[JSON_SERIALIZE_BUFFER];
static stock gParsePos;
static stock gParseLen;

// Serialization buffer
static stock gSerializeBuffer[JSON_SERIALIZE_BUFFER];
static stock gSerializePos;

// ============================================================================
//                         INITIALIZATION
// ============================================================================
// 6 hours of debugging 'undefined state' because init was optional, fuck this.

stock JSON_Init()
{
    if (gJsonInitialized) return 1;

    for (new i = 0; i < JSON_MAX_NODES; i++)
    {
        gJsonNodes[i][jn_Used] = false;
        gJsonNodes[i][jn_Parent] = JSON_INVALID_NODE;
        gJsonNodes[i][jn_FirstChild] = JSON_INVALID_NODE;
        gJsonNodes[i][jn_LastChild] = JSON_INVALID_NODE;
        gJsonNodes[i][jn_NextSibling] = JSON_INVALID_NODE;
        gJsonNodes[i][jn_PrevSibling] = JSON_INVALID_NODE;
    }

    for (new i = 0; i < JSON_MAX_DOCUMENTS; i++)
    {
        gJsonDocs[i][jd_Used] = false;
        gJsonDocs[i][jd_RootNode] = JSON_INVALID_NODE;
    }

    gJsonInitialized = true;
    return 1;
}

// ============================================================================
// CUSTOM VALSTR - Convert Integer to String
// ============================================================================
// I had to add this because the fucking valstr FREEZES the whole server, it took me 3 fucking hours to figure it out
// WHY THE FUCK WOULD VALSTR FREEZE THE FUCKING SERVER OH MY FUCKING GOD
stock JSON_IntToStr(dest[], value, size = sizeof(dest))
{
    if (size < 2) return 0;
    
    new pos = 0;
    new bool:negative = false;
    
    if (value < 0)
    {
        negative = true;
        value = -value;
    }
    if (value == 0)
    {
        dest[0] = '0';
        dest[1] = EOS;
        return 1;
    }
    new temp[32];
    new tempPos = 0;
    
    while (value > 0 && tempPos < size - 1)
    {
        temp[tempPos] = (value % 10) + '0';
        value /= 10;
        tempPos++;
    }
    if (negative)
    {
        temp[tempPos] = '-';
        tempPos++;
    }
    pos = 0;
    while (tempPos > 0 && pos < size - 1)
    {
        tempPos--;
        dest[pos] = temp[tempPos];
        pos++;
    }
    
    dest[pos] = EOS;
    return 1;
}

// ============================================================================
//                      INTERNAL: NODE ALLOCATION
// ============================================================================
// Memory fragmentation... JESUS FUCKING CHRIST.

static stock JSON_AllocNode(docId)
{
#if JSON_DEBUG_LOG == true
    new debugMsg[256];
    format(debugMsg, sizeof(debugMsg), "JSON_AllocNode START | gUsedNodeCount=%d", gUsedNodeCount);
    JSON_DebugLog(debugMsg);
#endif    
    // Quick exit if pool exhausted
    if (gPoolExhausted || gUsedNodeCount >= JSON_MAX_NODES - 1)
    {
#if JSON_DEBUG_LOG == true
        JSON_DebugLog("JSON_AllocNode POOL EXHAUSTED - RETURNING INVALID_NODE");
#endif
        gPoolExhausted = true;
        return JSON_INVALID_NODE;
    }

    for (new i = 0; i < JSON_MAX_NODES; i++)
    {
        if (!gJsonNodes[i][jn_Used])
        {
#if JSON_DEBUG_LOG == true
            format(debugMsg, sizeof(debugMsg), "JSON_AllocNode FOUND FREE NODE %d", i);
            JSON_DebugLog(debugMsg);
#endif
            gJsonNodes[i][jn_Used] = true;
            gJsonNodes[i][jn_Type] = JSON_TYPE_NULL;
            gJsonNodes[i][jn_Key][0] = EOS;
            gJsonNodes[i][jn_ValueStr][0] = EOS;
            gJsonNodes[i][jn_ValueInt] = 0;
            gJsonNodes[i][jn_ValueFloat] = 0.0;
            gJsonNodes[i][jn_ValueBool] = false;
            gJsonNodes[i][jn_Parent] = JSON_INVALID_NODE;
            gJsonNodes[i][jn_FirstChild] = JSON_INVALID_NODE;
            gJsonNodes[i][jn_LastChild] = JSON_INVALID_NODE;
            gJsonNodes[i][jn_NextSibling] = JSON_INVALID_NODE;
            gJsonNodes[i][jn_PrevSibling] = JSON_INVALID_NODE;
            gJsonNodes[i][jn_ChildCount] = 0;
            gJsonNodes[i][jn_Document] = docId;
            gUsedNodeCount++;
#if JSON_DEBUG_LOG == true
            format(debugMsg, sizeof(debugMsg), "JSON_AllocNode ALLOCATED NODE %d | NEW COUNT=%d", i, gUsedNodeCount);
            JSON_DebugLog(debugMsg);
#endif
            return i;
        }
    }
    
    // If we get here, pool is exhausted
#if JSON_DEBUG_LOG == true
    JSON_DebugLog("JSON_AllocNode LOOP COMPLETED - SETTING POOL_EXHAUSTED = TRUE");
#endif
    gPoolExhausted = true;
    return JSON_INVALID_NODE;
}

static stock JSON_FreeNode(nodeId)
{
#if JSON_DEBUG_LOG == true
    new debugMsg[256];
    format(debugMsg, sizeof(debugMsg), "JSON_FreeNode START nodeId=%d", nodeId);
    JSON_DebugLog(debugMsg);
#endif    
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;

    // Recursively free children
    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new next = gJsonNodes[child][jn_NextSibling];
        JSON_FreeNode(child);
        child = next;
    }

    gJsonNodes[nodeId][jn_Used] = false;
    gJsonNodes[nodeId][jn_Parent] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_FirstChild] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_LastChild] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_NextSibling] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_PrevSibling] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_ChildCount] = 0;
    
    // Decrement counter and reset exhausted flag if below threshold
    if (gUsedNodeCount > 0) gUsedNodeCount--;
    if (gUsedNodeCount < JSON_MAX_NODES - 10) gPoolExhausted = false;
    
#if JSON_DEBUG_LOG == true
    format(debugMsg, sizeof(debugMsg), "JSON_FreeNode END | NEW COUNT=%d", gUsedNodeCount);
    JSON_DebugLog(debugMsg);
#endif
    return 1;
}

static stock JSON_AppendChild(parentId, childId)
{
    if (parentId < 0 || parentId >= JSON_MAX_NODES) return 0;
    if (childId < 0 || childId >= JSON_MAX_NODES) return 0;

    gJsonNodes[childId][jn_Parent] = parentId;
    gJsonNodes[childId][jn_NextSibling] = JSON_INVALID_NODE;

    if (gJsonNodes[parentId][jn_FirstChild] == JSON_INVALID_NODE)
    {
        gJsonNodes[parentId][jn_FirstChild] = childId;
        gJsonNodes[parentId][jn_LastChild] = childId;
        gJsonNodes[childId][jn_PrevSibling] = JSON_INVALID_NODE;
    }
    else
    {
        new last = gJsonNodes[parentId][jn_LastChild];
        gJsonNodes[last][jn_NextSibling] = childId;
        gJsonNodes[childId][jn_PrevSibling] = last;
        gJsonNodes[parentId][jn_LastChild] = childId;
    }

    gJsonNodes[parentId][jn_ChildCount]++;
    return 1;
}

static stock JSON_DetachNode(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;

    new parentId = gJsonNodes[nodeId][jn_Parent];
    if (parentId == JSON_INVALID_NODE) return 0;

    new prev = gJsonNodes[nodeId][jn_PrevSibling];
    new next = gJsonNodes[nodeId][jn_NextSibling];

    if (prev != JSON_INVALID_NODE)
        gJsonNodes[prev][jn_NextSibling] = next;
    else
        gJsonNodes[parentId][jn_FirstChild] = next;

    if (next != JSON_INVALID_NODE)
        gJsonNodes[next][jn_PrevSibling] = prev;
    else
        gJsonNodes[parentId][jn_LastChild] = prev;

    gJsonNodes[parentId][jn_ChildCount]--;
    gJsonNodes[nodeId][jn_Parent] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_PrevSibling] = JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_NextSibling] = JSON_INVALID_NODE;
    return 1;
}

// ============================================================================
//                     DOCUMENT MANAGEMENT
// ============================================================================
// Weeks fixing memory leaks (poem - Nima Bastani)
stock JSON_CreateDocument()
{
    JSON_Init();

    for (new i = 0; i < JSON_MAX_DOCUMENTS; i++)
    {
        if (!gJsonDocs[i][jd_Used])
        {
            gJsonDocs[i][jd_Used] = true;
            gJsonDocs[i][jd_RootNode] = JSON_INVALID_NODE;
            gJsonDocs[i][jd_NodeCount] = 0;
            gJsonDocs[i][jd_LastError] = JSON_ERROR_NONE;
            gJsonDocs[i][jd_ErrorPos] = 0;
            gJsonDocs[i][jd_ErrorMsg][0] = EOS;
            return i;
        }
    }
    return JSON_INVALID_DOCUMENT;
}

stock JSON_DestroyDocument(docId)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return 0;
    if (!gJsonDocs[docId][jd_Used]) return 0;

    if (gJsonDocs[docId][jd_RootNode] != JSON_INVALID_NODE)
    {
        JSON_FreeNode(gJsonDocs[docId][jd_RootNode]);
    }

    gJsonDocs[docId][jd_Used] = false;
    gJsonDocs[docId][jd_RootNode] = JSON_INVALID_NODE;
    gJsonDocs[docId][jd_NodeCount] = 0;
    return 1;
}

stock JSON_GetLastError(docId)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_ERROR_INVALID_DOC;
    return gJsonDocs[docId][jd_LastError];
}

stock JSON_GetErrorMessage(docId, dest[], maxlen = sizeof(dest))
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS)
    {
        format(dest, maxlen, "Invalid document ID");
        return 0;
    }

    new error = gJsonDocs[docId][jd_LastError];
    switch (error)
    {
        case JSON_ERROR_NONE:            format(dest, maxlen, "No error");
        case JSON_ERROR_INVALID_JSON:    format(dest, maxlen, "Invalid JSON at position %d: %s", gJsonDocs[docId][jd_ErrorPos], gJsonDocs[docId][jd_ErrorMsg]);
        case JSON_ERROR_MAX_DEPTH:       format(dest, maxlen, "Maximum nesting depth exceeded");
        case JSON_ERROR_MAX_NODES:       format(dest, maxlen, "Maximum node count exceeded");
        case JSON_ERROR_KEY_NOT_FOUND:   format(dest, maxlen, "Key not found");
        case JSON_ERROR_TYPE_MISMATCH:   format(dest, maxlen, "Type mismatch");
        case JSON_ERROR_OUT_OF_BOUNDS:   format(dest, maxlen, "Array index out of bounds");
        case JSON_ERROR_INVALID_DOC:     format(dest, maxlen, "Invalid document");
        case JSON_ERROR_INVALID_NODE:    format(dest, maxlen, "Invalid node");
        case JSON_ERROR_PARSE_STRING:    format(dest, maxlen, "String parse error at position %d", gJsonDocs[docId][jd_ErrorPos]);
        case JSON_ERROR_PARSE_NUMBER:    format(dest, maxlen, "Number parse error at position %d", gJsonDocs[docId][jd_ErrorPos]);
        case JSON_ERROR_PARSE_KEYWORD:   format(dest, maxlen, "Keyword parse error at position %d", gJsonDocs[docId][jd_ErrorPos]);
        case JSON_ERROR_FILE_NOT_FOUND:  format(dest, maxlen, "File not found");
        case JSON_ERROR_BUFFER_OVERFLOW: format(dest, maxlen, "Buffer overflow");
        default:                         format(dest, maxlen, "Unknown error %d", error);
    }
    return 1;
}

stock JSON_GetRootNode(docId)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    if (!gJsonDocs[docId][jd_Used]) return JSON_INVALID_NODE;
    return gJsonDocs[docId][jd_RootNode];
}

// ============================================================================
//                     INTERNAL: PARSER HELPERS (v0.1.0)
// ============================================================================

static stock JSON_SetError(errorCode, const msg[] = "")
{
    if (gParseDoc >= 0 && gParseDoc < JSON_MAX_DOCUMENTS)
    {
        gJsonDocs[gParseDoc][jd_LastError] = errorCode;
        gJsonDocs[gParseDoc][jd_ErrorPos] = gParsePos;
        if (msg[0] != EOS)
            strcat(gJsonDocs[gParseDoc][jd_ErrorMsg], msg, 128);
    }
}

static stock JSON_SkipWhitespace()
{
    while (gParsePos < gParseLen)
    {
        new ch = gParseStr[gParsePos];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r')
            gParsePos++;
        else
            break;
    }
}

static stock JSON_PeekChar()
{
    JSON_SkipWhitespace();
    if (gParsePos < gParseLen)
        return gParseStr[gParsePos];
    return 0;
}

static stock JSON_NextChar()
{
    JSON_SkipWhitespace();
    if (gParsePos < gParseLen)
        return gParseStr[gParsePos++];
    return 0;
}

// ============================================================================
//                     INTERNAL: PARSE STRING
// ============================================================================

static stock JSON_ParseString(dest[], maxlen)
{
    dest[0] = EOS;

    if (gParsePos >= gParseLen || gParseStr[gParsePos] != '"')
    {
        JSON_SetError(JSON_ERROR_PARSE_STRING, "Expected '\"'");
        return 0;
    }
    gParsePos++; // skip opening quote

    new pos = 0;
    while (gParsePos < gParseLen && pos < (maxlen - 1))
    {
        new ch = gParseStr[gParsePos];

        if (ch == '"')
        {
            gParsePos++; // skip closing quote
            dest[pos] = EOS;
            return 1;
        }
        else if (ch == '\\')
        {
            gParsePos++;
            if (gParsePos >= gParseLen)
            {
                JSON_SetError(JSON_ERROR_PARSE_STRING, "Unexpected end in escape");
                return 0;
            }

            new esc = gParseStr[gParsePos];
            switch (esc)
            {
                case '"':  dest[pos++] = '"';
                case '\\': dest[pos++] = '\\';
                case '/':  dest[pos++] = '/';
                case 'b':  dest[pos++] = '\b';
                case 'f':  dest[pos++] = '\f';
                case 'n':  dest[pos++] = '\n';
                case 'r':  dest[pos++] = '\r';
                case 't':  dest[pos++] = '\t';
                case 'u':
                {
                    // Unicode escape: \uXXXX - store as-is for simplicity
                    // (and because I don't want to deal with all that string escaping shit)
                    dest[pos++] = '\\';
                    if (pos < maxlen - 1) dest[pos++] = 'u';
                    for (new u = 0; u < 4 && gParsePos + 1 < gParseLen && pos < maxlen - 1; u++)
                    {
                        gParsePos++;
                        dest[pos++] = gParseStr[gParsePos];
                    }
                }
                default:
                {
                    dest[pos++] = esc;
                }
            }
            gParsePos++;
        }
        else
        {
            dest[pos++] = ch;
            gParsePos++;
        }
    }

    dest[pos] = EOS;
    JSON_SetError(JSON_ERROR_PARSE_STRING, "Unterminated string");
    return 0;
}

// ============================================================================
//                     INTERNAL: PARSE NUMBER
// ============================================================================
// Numbers. Floats. Integers. Scientific notation (lol).
// v0.1 had leading zeros bug. v1.5 broke floats. v2.0 finally got it right???

static stock JSON_ParseNumber(nodeId)
{
    new numStr[64];
    new pos = 0;
    new bool:isFloat = false;

    // Handle negative
    if (gParsePos < gParseLen && gParseStr[gParsePos] == '-')
    {
        numStr[pos++] = '-';
        gParsePos++;
    }

    // Integer part
    while (gParsePos < gParseLen && pos < 62)
    {
        new ch = gParseStr[gParsePos];
        if (ch >= '0' && ch <= '9')
        {
            numStr[pos++] = ch;
            gParsePos++;
        }
        else break;
    }

    // Decimal part
    if (gParsePos < gParseLen && gParseStr[gParsePos] == '.')
    {
        isFloat = true;
        numStr[pos++] = '.';
        gParsePos++;

        while (gParsePos < gParseLen && pos < 62)
        {
            new ch = gParseStr[gParsePos];
            if (ch >= '0' && ch <= '9')
            {
                numStr[pos++] = ch;
                gParsePos++;
            }
            else break;
        }
    }

    // Exponent part
    if (gParsePos < gParseLen && (gParseStr[gParsePos] == 'e' || gParseStr[gParsePos] == 'E'))
    {
        isFloat = true;
        numStr[pos++] = 'e';
        gParsePos++;

        if (gParsePos < gParseLen && (gParseStr[gParsePos] == '+' || gParseStr[gParsePos] == '-'))
        {
            numStr[pos++] = gParseStr[gParsePos];
            gParsePos++;
        }

        while (gParsePos < gParseLen && pos < 62)
        {
            new ch = gParseStr[gParsePos];
            if (ch >= '0' && ch <= '9')
            {
                numStr[pos++] = ch;
                gParsePos++;
            }
            else break;
        }
    }

    numStr[pos] = EOS;

    if (pos == 0 || (pos == 1 && numStr[0] == '-'))
    {
        JSON_SetError(JSON_ERROR_PARSE_NUMBER, "Invalid number");
        return 0;
    }

    if (isFloat)
    {
        gJsonNodes[nodeId][jn_Type] = JSON_TYPE_FLOAT;
        gJsonNodes[nodeId][jn_ValueFloat] = floatstr(numStr);
    }
    else
    {
        gJsonNodes[nodeId][jn_Type] = JSON_TYPE_INT;
        gJsonNodes[nodeId][jn_ValueInt] = strval(numStr);
    }

    strcat(gJsonNodes[nodeId][jn_ValueStr], numStr, JSON_MAX_VALUE_LEN);
    return 1;
}

// ============================================================================
//                     INTERNAL: PARSE VALUE (RECURSIVE)
// ============================================================================

static stock JSON_ParseValue(depth)
{
    if (depth > JSON_MAX_DEPTH)
    {
        JSON_SetError(JSON_ERROR_MAX_DEPTH);
        return JSON_INVALID_NODE;
    }

    JSON_SkipWhitespace();

    if (gParsePos >= gParseLen)
    {
        JSON_SetError(JSON_ERROR_INVALID_JSON, "Unexpected end of input");
        return JSON_INVALID_NODE;
    }

    new ch = gParseStr[gParsePos];

    // Object
    if (ch == '{')
        return JSON_ParseObject(depth);

    // Array
    if (ch == '[')
        return JSON_ParseArray(depth);

    // String
    if (ch == '"')
    {
        new nodeId = JSON_AllocNode(gParseDoc);
        if (nodeId == JSON_INVALID_NODE)
        {
            JSON_SetError(JSON_ERROR_MAX_NODES);
            return JSON_INVALID_NODE;
        }

        new val[JSON_MAX_VALUE_LEN];
        if (!JSON_ParseString(val, JSON_MAX_VALUE_LEN))
        {
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }

        gJsonNodes[nodeId][jn_Type] = JSON_TYPE_STRING;
        strcat(gJsonNodes[nodeId][jn_ValueStr], val, JSON_MAX_VALUE_LEN);
        return nodeId;
    }

    // Number
    if (ch == '-' || (ch >= '0' && ch <= '9'))
    {
        new nodeId = JSON_AllocNode(gParseDoc);
        if (nodeId == JSON_INVALID_NODE)
        {
            JSON_SetError(JSON_ERROR_MAX_NODES);
            return JSON_INVALID_NODE;
        }

        if (!JSON_ParseNumber(nodeId))
        {
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }
        return nodeId;
    }

    // true
    if (ch == 't')
    {
        if (gParsePos + 3 < gParseLen &&
            gParseStr[gParsePos + 1] == 'r' &&
            gParseStr[gParsePos + 2] == 'u' &&
            gParseStr[gParsePos + 3] == 'e')
        {
            gParsePos += 4;
            new nodeId = JSON_AllocNode(gParseDoc);
            if (nodeId == JSON_INVALID_NODE)
            {
                JSON_SetError(JSON_ERROR_MAX_NODES);
                return JSON_INVALID_NODE;
            }
            gJsonNodes[nodeId][jn_Type] = JSON_TYPE_BOOL;
            gJsonNodes[nodeId][jn_ValueBool] = true;
            strcat(gJsonNodes[nodeId][jn_ValueStr], "true", JSON_MAX_VALUE_LEN);
            return nodeId;
        }
        JSON_SetError(JSON_ERROR_PARSE_KEYWORD, "Expected 'true'");
        return JSON_INVALID_NODE;
    }

    // false
    if (ch == 'f')
    {
        if (gParsePos + 4 < gParseLen &&
            gParseStr[gParsePos + 1] == 'a' &&
            gParseStr[gParsePos + 2] == 'l' &&
            gParseStr[gParsePos + 3] == 's' &&
            gParseStr[gParsePos + 4] == 'e')
        {
            gParsePos += 5;
            new nodeId = JSON_AllocNode(gParseDoc);
            if (nodeId == JSON_INVALID_NODE)
            {
                JSON_SetError(JSON_ERROR_MAX_NODES);
                return JSON_INVALID_NODE;
            }
            gJsonNodes[nodeId][jn_Type] = JSON_TYPE_BOOL;
            gJsonNodes[nodeId][jn_ValueBool] = false;
            strcat(gJsonNodes[nodeId][jn_ValueStr], "false", JSON_MAX_VALUE_LEN);
            return nodeId;
        }
        JSON_SetError(JSON_ERROR_PARSE_KEYWORD, "Expected 'false'");
        return JSON_INVALID_NODE;
    }

    // null
    if (ch == 'n')
    {
        if (gParsePos + 3 < gParseLen &&
            gParseStr[gParsePos + 1] == 'u' &&
            gParseStr[gParsePos + 2] == 'l' &&
            gParseStr[gParsePos + 3] == 'l')
        {
            gParsePos += 4;
            new nodeId = JSON_AllocNode(gParseDoc);
            if (nodeId == JSON_INVALID_NODE)
            {
                JSON_SetError(JSON_ERROR_MAX_NODES);
                return JSON_INVALID_NODE;
            }
            gJsonNodes[nodeId][jn_Type] = JSON_TYPE_NULL;
            strcat(gJsonNodes[nodeId][jn_ValueStr], "null", JSON_MAX_VALUE_LEN);
            return nodeId;
        }
        JSON_SetError(JSON_ERROR_PARSE_KEYWORD, "Expected 'null'");
        return JSON_INVALID_NODE;
    }

    JSON_SetError(JSON_ERROR_INVALID_JSON, "Unexpected character");
    return JSON_INVALID_NODE;
}

// ============================================================================
//                     INTERNAL: PARSE OBJECT
// ============================================================================
// Parse objects. { }
// Took longer than I expected. Took even LONGER to handle nested ones.

static stock JSON_ParseObject(depth)
{
    gParsePos++; // skip '{'

    new nodeId = JSON_AllocNode(gParseDoc);
    if (nodeId == JSON_INVALID_NODE)
    {
        JSON_SetError(JSON_ERROR_MAX_NODES);
        return JSON_INVALID_NODE;
    }
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_OBJECT;

    JSON_SkipWhitespace();

    // Empty object
    if (gParsePos < gParseLen && gParseStr[gParsePos] == '}')
    {
        gParsePos++;
        return nodeId;
    }

    for (;;)
    {
        JSON_SkipWhitespace();

        // Parse key
        new key[JSON_MAX_KEY_LEN];
        if (!JSON_ParseString(key, JSON_MAX_KEY_LEN))
        {
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }

        // Expect ':'
        JSON_SkipWhitespace();
        if (gParsePos >= gParseLen || gParseStr[gParsePos] != ':')
        {
            JSON_SetError(JSON_ERROR_INVALID_JSON, "Expected ':'");
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }
        gParsePos++;

        // Parse value
        new childId = JSON_ParseValue(depth + 1);
        if (childId == JSON_INVALID_NODE)
        {
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }

        strcat(gJsonNodes[childId][jn_Key], key, JSON_MAX_KEY_LEN);
        JSON_AppendChild(nodeId, childId);

        JSON_SkipWhitespace();

        if (gParsePos >= gParseLen)
        {
            JSON_SetError(JSON_ERROR_INVALID_JSON, "Unterminated object");
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }

        if (gParseStr[gParsePos] == '}')
        {
            gParsePos++;
            return nodeId;
        }

        if (gParseStr[gParsePos] == ',')
        {
            gParsePos++;
            continue;
        }

        JSON_SetError(JSON_ERROR_INVALID_JSON, "Expected ',' or '}'");
        JSON_FreeNode(nodeId);
        break;
    }

    return JSON_INVALID_NODE; // unreachable
}

// ============================================================================
//                     INTERNAL: PARSE ARRAY
// ============================================================================
static stock JSON_ParseArray(depth)
{
    gParsePos++; // skip '['

    new nodeId = JSON_AllocNode(gParseDoc);
    if (nodeId == JSON_INVALID_NODE)
    {
        JSON_SetError(JSON_ERROR_MAX_NODES);
        return JSON_INVALID_NODE;
    }
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_ARRAY;

    JSON_SkipWhitespace();

    // Empty array
    if (gParsePos < gParseLen && gParseStr[gParsePos] == ']')
    {
        gParsePos++;
        return nodeId;
    }

    new index = 0;
    for (;;)
    {
        new childId = JSON_ParseValue(depth + 1);
        if (childId == JSON_INVALID_NODE)
        {
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }

        // Store array index as key
        new idxStr[12];
        JSON_IntToStr(idxStr, index);
        strcat(gJsonNodes[childId][jn_Key], idxStr, JSON_MAX_KEY_LEN);
        JSON_AppendChild(nodeId, childId);
        index++;

        JSON_SkipWhitespace();

        if (gParsePos >= gParseLen)
        {
            JSON_SetError(JSON_ERROR_INVALID_JSON, "Unterminated array");
            JSON_FreeNode(nodeId);
            return JSON_INVALID_NODE;
        }

        if (gParseStr[gParsePos] == ']')
        {
            gParsePos++;
            return nodeId;
        }

        if (gParseStr[gParsePos] == ',')
        {
            gParsePos++;
            continue;
        }

        JSON_SetError(JSON_ERROR_INVALID_JSON, "Expected ',' or ']'");
        JSON_FreeNode(nodeId);
        //return JSON_INVALID_NODE;
        break;
    }

    return JSON_INVALID_NODE;
}

// ============================================================================
//                        MAIN PARSE FUNCTION
// ============================================================================
// If this breaks, everything dies. Wonderful.

stock JSON_Parse(const jsonString[], &docId)
{
    JSON_Init();

    docId = JSON_CreateDocument();
    if (docId == JSON_INVALID_DOCUMENT)
        return 0;

    gParseDoc = docId;
    gParsePos = 0;
    gParseStr[0] = EOS;
    strcat(gParseStr, jsonString, JSON_SERIALIZE_BUFFER);
    gParseLen = strlen(gParseStr);

    new rootNode = JSON_ParseValue(0);
    if (rootNode == JSON_INVALID_NODE)
    {
        JSON_DestroyDocument(docId);
        docId = JSON_INVALID_DOCUMENT;
        return 0;
    }

    gJsonDocs[docId][jd_RootNode] = rootNode;
    return 1;
}

// I have no idea why I'm writing this, who the hell is gonna even use this
stock JSON_ParseFile(const filename[], &docId)
{
    JSON_Init();

    new File:fp = fopen(filename, io_read);
    if (!fp)
    {
        docId = JSON_CreateDocument();
        if (docId != JSON_INVALID_DOCUMENT)
        {
            gJsonDocs[docId][jd_LastError] = JSON_ERROR_FILE_NOT_FOUND;
        }
        return 0;
    }

    new buffer[JSON_SERIALIZE_BUFFER];
    new line[512];
    new totalLen = 0;
    buffer[0] = EOS;

    while (fread(fp, line))
    {
        new lineLen = strlen(line);
        if (totalLen + lineLen >= JSON_SERIALIZE_BUFFER - 1)
            break;
        strcat(buffer, line, JSON_SERIALIZE_BUFFER);
        totalLen += lineLen;
    }

    fclose(fp);
    return JSON_Parse(buffer, docId);
}

// ============================================================================
//                     NODE TYPE & INFO FUNCTIONS
// ============================================================================

stock JSON_GetNodeType(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return -1;
    if (!gJsonNodes[nodeId][jn_Used]) return -1;
    return gJsonNodes[nodeId][jn_Type];
}

// has no use other than debugging
stock JSON_GetNodeTypeName(nodeId, dest[], maxlen = sizeof(dest))
{
    new type = JSON_GetNodeType(nodeId);
    switch (type)
    {
        case JSON_TYPE_NULL:    format(dest, maxlen, "null");
        case JSON_TYPE_STRING:  format(dest, maxlen, "string");
        case JSON_TYPE_INT:     format(dest, maxlen, "int");
        case JSON_TYPE_FLOAT:   format(dest, maxlen, "float");
        case JSON_TYPE_BOOL:    format(dest, maxlen, "bool");
        case JSON_TYPE_OBJECT:  format(dest, maxlen, "object");
        case JSON_TYPE_ARRAY:   format(dest, maxlen, "array");
        default:                format(dest, maxlen, "unknown");
    }
    return 1;
}

stock JSON_GetNodeKey(nodeId, dest[], maxlen = sizeof(dest))
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;
    format(dest, maxlen, "%s", gJsonNodes[nodeId][jn_Key]);
    return 1;
}

stock JSON_GetChildCount(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;
    return gJsonNodes[nodeId][jn_ChildCount];
}

// Type checkers. no idea why.
stock JSON_IsNull(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_NULL);
}

stock JSON_IsString(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_STRING);
}

stock JSON_IsInt(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_INT);
}

stock JSON_IsFloat(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_FLOAT);
}

stock JSON_IsNumber(nodeId)
{
    new t = JSON_GetNodeType(nodeId);
    return (t == JSON_TYPE_INT || t == JSON_TYPE_FLOAT);
}

stock JSON_IsBool(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_BOOL);
}

stock JSON_IsObject(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_OBJECT);
}

stock JSON_IsArray(nodeId)
{
    return (JSON_GetNodeType(nodeId) == JSON_TYPE_ARRAY);
}

// ============================================================================
//                     VALUE GETTERS
// ============================================================================
// The core functions. Break these, everything dies.

stock JSON_GetString(nodeId, dest[], maxlen = sizeof(dest))
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;
    format(dest, maxlen, "%s", gJsonNodes[nodeId][jn_ValueStr]);
    return 1;
}

stock JSON_GetInt(nodeId, &value)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;

    new type = gJsonNodes[nodeId][jn_Type];
    if (type == JSON_TYPE_INT)
    {
        value = gJsonNodes[nodeId][jn_ValueInt];
        return 1;
    }
    else if (type == JSON_TYPE_FLOAT)
    {
        value = floatround(gJsonNodes[nodeId][jn_ValueFloat]);
        return 1;
    }
    else if (type == JSON_TYPE_STRING)
    {
        value = strval(gJsonNodes[nodeId][jn_ValueStr]);
        return 1;
    }
    else if (type == JSON_TYPE_BOOL)
    {
        value = gJsonNodes[nodeId][jn_ValueBool] ? 1 : 0;
        return 1;
    }
    return 0;
}

stock JSON_GetFloat(nodeId, &Float:value)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;

    new type = gJsonNodes[nodeId][jn_Type];
    if (type == JSON_TYPE_FLOAT)
    {
        value = gJsonNodes[nodeId][jn_ValueFloat];
        return 1;
    }
    else if (type == JSON_TYPE_INT)
    {
        value = float(gJsonNodes[nodeId][jn_ValueInt]);
        return 1;
    }
    else if (type == JSON_TYPE_STRING)
    {
        value = floatstr(gJsonNodes[nodeId][jn_ValueStr]);
        return 1;
    }
    return 0;
}

stock JSON_GetBool(nodeId, &bool:value)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;

    new type = gJsonNodes[nodeId][jn_Type];
    if (type == JSON_TYPE_BOOL)
    {
        value = gJsonNodes[nodeId][jn_ValueBool];
        return 1;
    }
    else if (type == JSON_TYPE_INT)
    {
        value = (gJsonNodes[nodeId][jn_ValueInt] != 0);
        return 1;
    }
    else if (type == JSON_TYPE_STRING)
    {
        value = (strlen(gJsonNodes[nodeId][jn_ValueStr]) > 0);
        return 1;
    }
    else if (type == JSON_TYPE_NULL)
    {
        value = false;
        return 1;
    }
    return 0;
}

// ============================================================================
//                     CHILD / SIBLING NAVIGATION
// ============================================================================

stock JSON_GetFirstChild(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;
    return gJsonNodes[nodeId][jn_FirstChild];
}

stock JSON_GetLastChild(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;
    return gJsonNodes[nodeId][jn_LastChild];
}

stock JSON_GetNextSibling(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;
    return gJsonNodes[nodeId][jn_NextSibling];
}

stock JSON_GetPrevSibling(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;
    return gJsonNodes[nodeId][jn_PrevSibling];
}

stock JSON_GetParent(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;
    return gJsonNodes[nodeId][jn_Parent];
}

// ============================================================================
//                     OBJECT KEY LOOKUP
// ============================================================================

stock JSON_GetObjectChild(nodeId, const key[])
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (gJsonNodes[nodeId][jn_Type] != JSON_TYPE_OBJECT) return JSON_INVALID_NODE;

    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        if (!strcmp(gJsonNodes[child][jn_Key], key, false))
            return child;
        child = gJsonNodes[child][jn_NextSibling];
    }
    return JSON_INVALID_NODE;
}

stock JSON_ObjectHasKey(nodeId, const key[])
{
    return (JSON_GetObjectChild(nodeId, key) != JSON_INVALID_NODE);
}

// ============================================================================
//                     ARRAY INDEX LOOKUP
// ============================================================================

stock JSON_GetArrayElement(nodeId, index)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (gJsonNodes[nodeId][jn_Type] != JSON_TYPE_ARRAY) return JSON_INVALID_NODE;
    if (index < 0 || index >= gJsonNodes[nodeId][jn_ChildCount]) return JSON_INVALID_NODE;

    new child = gJsonNodes[nodeId][jn_FirstChild];
    new i = 0;
    while (child != JSON_INVALID_NODE)
    {
        if (i == index) return child;
        child = gJsonNodes[child][jn_NextSibling];
        i++;
    }
    return JSON_INVALID_NODE;
}

stock JSON_GetArraySize(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (gJsonNodes[nodeId][jn_Type] != JSON_TYPE_ARRAY) return 0;
    return gJsonNodes[nodeId][jn_ChildCount];
}

// ============================================================================
//                DOT NOTATION QUERY
// ============================================================================
// v0.2: Complete garbage
// v2.0: FINALLY handles "a[0][1].b"... 

stock JSON_GetByPath(rootNode, const path[])
{
    if (rootNode < 0 || rootNode >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[rootNode][jn_Used]) return JSON_INVALID_NODE;

    new currentNode = rootNode;
    new pathPos = 0;
    new pathLen = strlen(path);
    new token[JSON_MAX_KEY_LEN];

    while (pathPos < pathLen && currentNode != JSON_INVALID_NODE)
    {
        new tokenPos = 0;
        token[0] = EOS;

        // Check for array index: [N]
        if (path[pathPos] == '[')
        {
            pathPos++; // skip '['
            new idxStr[12];
            new idxPos = 0;

            while (pathPos < pathLen && path[pathPos] != ']' && idxPos < 11)
            {
                idxStr[idxPos++] = path[pathPos++];
            }
            idxStr[idxPos] = EOS;

            if (pathPos < pathLen && path[pathPos] == ']')
                pathPos++; // skip ']'

            // Skip dot after bracket
            if (pathPos < pathLen && path[pathPos] == '.')
                pathPos++;

            new index = strval(idxStr);
            currentNode = JSON_GetArrayElement(currentNode, index);
            continue;
        }

        // Skip leading dot
        if (path[pathPos] == '.')
            pathPos++;

        // Read token until dot or bracket
        while (pathPos < pathLen && path[pathPos] != '.' && path[pathPos] != '[' && tokenPos < JSON_MAX_KEY_LEN - 1)
        {
            token[tokenPos++] = path[pathPos++];
        }
        token[tokenPos] = EOS;

        if (tokenPos == 0) break;

        // Look up in object
        if (gJsonNodes[currentNode][jn_Type] == JSON_TYPE_OBJECT)
        {
            currentNode = JSON_GetObjectChild(currentNode, token);
        }
        else
        {
            return JSON_INVALID_NODE;
        }
    }

    return currentNode;
}

// Convenience: get string by path
stock JSON_GetStringByPath(rootNode, const path[], dest[], maxlen = sizeof(dest))
{
    new node = JSON_GetByPath(rootNode, path);
    if (node == JSON_INVALID_NODE) return 0;
    return JSON_GetString(node, dest, maxlen);
}

// Convenience: get int by path
stock JSON_GetIntByPath(rootNode, const path[], &value)
{
    new node = JSON_GetByPath(rootNode, path);
    if (node == JSON_INVALID_NODE) return 0;
    return JSON_GetInt(node, value);
}

// Convenience: get float by path
stock JSON_GetFloatByPath(rootNode, const path[], &Float:value)
{
    new node = JSON_GetByPath(rootNode, path);
    if (node == JSON_INVALID_NODE) return 0;
    return JSON_GetFloat(node, value);
}

// Convenience: get bool by path
stock JSON_GetBoolByPath(rootNode, const path[], &bool:value)
{
    new node = JSON_GetByPath(rootNode, path);
    if (node == JSON_INVALID_NODE) return 0;
    return JSON_GetBool(node, value);
}

// ============================================================================
//                     JSON BUILDER: CREATE NODES
// ============================================================================
// v0.4 - wtf you expect me to do

stock JSON_CreateObject(docId)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    new nodeId = JSON_AllocNode(docId);
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_OBJECT;
    return nodeId;
}

stock JSON_CreateArray(docId)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    new nodeId = JSON_AllocNode(docId);
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_ARRAY;
    return nodeId;
}

stock JSON_CreateString(docId, const value[])
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    new nodeId = JSON_AllocNode(docId);
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_STRING;
    strcat(gJsonNodes[nodeId][jn_ValueStr], value, JSON_MAX_VALUE_LEN);
    return nodeId;
}

stock JSON_CreateInt(docId, value)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    //print("test 3");
    new nodeId = JSON_AllocNode(docId);
    //print("test 4");
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_INT;
    gJsonNodes[nodeId][jn_ValueInt] = value;
    //print("test 5");
    JSON_IntToStr(gJsonNodes[nodeId][jn_ValueStr], value);
    //print("test 6");
    return nodeId;
}

stock JSON_CreateFloat(docId, Float:value)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    new nodeId = JSON_AllocNode(docId);
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_FLOAT;
    gJsonNodes[nodeId][jn_ValueFloat] = value;
    format(gJsonNodes[nodeId][jn_ValueStr], JSON_MAX_VALUE_LEN, "%f", value);
    return nodeId;
}

stock JSON_CreateBool(docId, bool:value)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    new nodeId = JSON_AllocNode(docId);
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_BOOL;
    gJsonNodes[nodeId][jn_ValueBool] = value;
    strcat(gJsonNodes[nodeId][jn_ValueStr], value ? "true" : "false", JSON_MAX_VALUE_LEN);
    return nodeId;
}

stock JSON_CreateNull(docId)
{
    if (docId < 0 || docId >= JSON_MAX_DOCUMENTS) return JSON_INVALID_NODE;
    new nodeId = JSON_AllocNode(docId);
    if (nodeId == JSON_INVALID_NODE) return JSON_INVALID_NODE;
    gJsonNodes[nodeId][jn_Type] = JSON_TYPE_NULL;
    strcat(gJsonNodes[nodeId][jn_ValueStr], "null", JSON_MAX_VALUE_LEN);
    return nodeId;
}

// ============================================================================
//                     JSON BUILDER: OBJECT OPERATIONS
// ============================================================================

stock JSON_ObjectSetValue(objectNode, const key[], valueNode)
{
    if (objectNode < 0 || objectNode >= JSON_MAX_NODES) return 0;
    if (gJsonNodes[objectNode][jn_Type] != JSON_TYPE_OBJECT) return 0;
    if (valueNode < 0 || valueNode >= JSON_MAX_NODES) return 0;

    // Remove existing key if present
    new existing = JSON_GetObjectChild(objectNode, key);
    if (existing != JSON_INVALID_NODE)
    {
        JSON_DetachNode(existing);
        JSON_FreeNode(existing);
    }

    gJsonNodes[valueNode][jn_Key][0] = EOS;
    strcat(gJsonNodes[valueNode][jn_Key], key, JSON_MAX_KEY_LEN);
    JSON_AppendChild(objectNode, valueNode);
    return 1;
}

stock JSON_ObjectSetString(objectNode, const key[], const value[])
{
    new docId = gJsonNodes[objectNode][jn_Document];
    new valNode = JSON_CreateString(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ObjectSetValue(objectNode, key, valNode);
}

stock JSON_ObjectSetInt(objectNode, const key[], value)
{
    new docId = gJsonNodes[objectNode][jn_Document];
    new valNode = JSON_CreateInt(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ObjectSetValue(objectNode, key, valNode);
}

stock JSON_ObjectSetFloat(objectNode, const key[], Float:value)
{
    new docId = gJsonNodes[objectNode][jn_Document];
    new valNode = JSON_CreateFloat(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ObjectSetValue(objectNode, key, valNode);
}

stock JSON_ObjectSetBool(objectNode, const key[], bool:value)
{
    new docId = gJsonNodes[objectNode][jn_Document];
    new valNode = JSON_CreateBool(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ObjectSetValue(objectNode, key, valNode);
}

stock JSON_ObjectSetNull(objectNode, const key[])
{
    new docId = gJsonNodes[objectNode][jn_Document];
    new valNode = JSON_CreateNull(docId);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ObjectSetValue(objectNode, key, valNode);
}

stock JSON_ObjectRemoveKey(objectNode, const key[])
{
    new child = JSON_GetObjectChild(objectNode, key);
    if (child == JSON_INVALID_NODE) return 0;
    JSON_DetachNode(child);
    JSON_FreeNode(child);
    return 1;
}

// ============================================================================
//                     JSON BUILDER: ARRAY OPERATIONS
// ============================================================================
// v2.1.2: insert at index 0 was COMPLETELY BROKEN

stock JSON_ArrayAppend(arrayNode, valueNode)
{
    if (arrayNode < 0 || arrayNode >= JSON_MAX_NODES) return 0;
    if (gJsonNodes[arrayNode][jn_Type] != JSON_TYPE_ARRAY) return 0;
    if (valueNode < 0 || valueNode >= JSON_MAX_NODES) return 0;

    new idxStr[12];
    JSON_IntToStr(idxStr, gJsonNodes[arrayNode][jn_ChildCount]);
    gJsonNodes[valueNode][jn_Key][0] = EOS;
    strcat(gJsonNodes[valueNode][jn_Key], idxStr, JSON_MAX_KEY_LEN);
    JSON_AppendChild(arrayNode, valueNode);
    return 1;
}

stock JSON_ArrayAppendString(arrayNode, const value[])
{
    new docId = gJsonNodes[arrayNode][jn_Document];
    new valNode = JSON_CreateString(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ArrayAppend(arrayNode, valNode);
}

stock JSON_ArrayAppendInt(arrayNode, value)
{
    new docId = gJsonNodes[arrayNode][jn_Document];
    new valNode = JSON_CreateInt(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ArrayAppend(arrayNode, valNode);
}

stock JSON_ArrayAppendFloat(arrayNode, Float:value)
{
    new docId = gJsonNodes[arrayNode][jn_Document];
    new valNode = JSON_CreateFloat(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ArrayAppend(arrayNode, valNode);
}

stock JSON_ArrayAppendBool(arrayNode, bool:value)
{
    new docId = gJsonNodes[arrayNode][jn_Document];
    new valNode = JSON_CreateBool(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_ArrayAppend(arrayNode, valNode);
}

stock JSON_ArrayRemove(arrayNode, index)
{
    new child = JSON_GetArrayElement(arrayNode, index);
    if (child == JSON_INVALID_NODE) return 0;
    JSON_DetachNode(child);
    JSON_FreeNode(child);

    // Re-index remaining children
    new idx = 0;
    new c = gJsonNodes[arrayNode][jn_FirstChild];
    while (c != JSON_INVALID_NODE)
    {
        new idxStr[12];
        JSON_IntToStr(idxStr, idx);
        gJsonNodes[c][jn_Key][0] = EOS;
        strcat(gJsonNodes[c][jn_Key], idxStr, JSON_MAX_KEY_LEN);
        c = gJsonNodes[c][jn_NextSibling];
        idx++;
    }
    return 1;
}

stock JSON_ArrayInsert(arrayNode, index, valueNode)
{
    if (arrayNode < 0 || arrayNode >= JSON_MAX_NODES) return 0;
    if (gJsonNodes[arrayNode][jn_Type] != JSON_TYPE_ARRAY) return 0;
    if (index < 0 || index > gJsonNodes[arrayNode][jn_ChildCount]) return 0;

    if (index == gJsonNodes[arrayNode][jn_ChildCount])
        return JSON_ArrayAppend(arrayNode, valueNode);

    new target = JSON_GetArrayElement(arrayNode, index);
    if (target == JSON_INVALID_NODE) return 0;

    // Insert before target
    new prev = gJsonNodes[target][jn_PrevSibling];
    gJsonNodes[valueNode][jn_Parent] = arrayNode;
    gJsonNodes[valueNode][jn_NextSibling] = target;
    gJsonNodes[valueNode][jn_PrevSibling] = prev;
    gJsonNodes[target][jn_PrevSibling] = valueNode;

    if (prev != JSON_INVALID_NODE)
        gJsonNodes[prev][jn_NextSibling] = valueNode;
    else
        gJsonNodes[arrayNode][jn_FirstChild] = valueNode;

    gJsonNodes[arrayNode][jn_ChildCount]++;

    // Re-index
    new idx = 0;
    new c = gJsonNodes[arrayNode][jn_FirstChild];
    while (c != JSON_INVALID_NODE)
    {
        new idxStr[12];
        JSON_IntToStr(idxStr, idx);
        gJsonNodes[c][jn_Key][0] = EOS;
        strcat(gJsonNodes[c][jn_Key], idxStr, JSON_MAX_KEY_LEN);
        c = gJsonNodes[c][jn_NextSibling];
        idx++;
    }
    return 1;
}

// ============================================================================
//                     SERIALIZATION (JSON -> STRING)
// ============================================================================
// BUFFER OVERRUNS??? HOW THE FUCK

static stock JSON_SerializeAppend(const text[])
{
    new len = strlen(text);
    if (gSerializePos + len >= JSON_SERIALIZE_BUFFER - 1) return 0;
    strcat(gSerializeBuffer, text, JSON_SERIALIZE_BUFFER);
    gSerializePos += len;
    return 1;
}

static stock JSON_SerializeAppendChar(ch)
{
    if (gSerializePos + 1 >= JSON_SERIALIZE_BUFFER - 1) return 0;
    gSerializeBuffer[gSerializePos] = ch;
    gSerializePos++;
    gSerializeBuffer[gSerializePos] = EOS;
    return 1;
}

static stock JSON_EscapeString(const src[], dest[], maxlen)
{
    new spos = 0, dpos = 0;
    new slen = strlen(src);

    dest[0] = EOS;

    while (spos < slen && dpos < maxlen - 2)
    {
        new ch = src[spos];
        switch (ch)
        {
            case '"':  { if (dpos + 2 < maxlen) { dest[dpos++] = '\\'; dest[dpos++] = '"'; } }
            case '\\': { if (dpos + 2 < maxlen) { dest[dpos++] = '\\'; dest[dpos++] = '\\'; } }
            case '\n': { if (dpos + 2 < maxlen) { dest[dpos++] = '\\'; dest[dpos++] = 'n'; } }
            case '\r': { if (dpos + 2 < maxlen) { dest[dpos++] = '\\'; dest[dpos++] = 'r'; } }
            case '\t': { if (dpos + 2 < maxlen) { dest[dpos++] = '\\'; dest[dpos++] = 't'; } }
            default:   { dest[dpos++] = ch; }
        }
        spos++;
    }
    dest[dpos] = EOS;
}

static stock JSON_SerializeNode(nodeId, depth, bool:pretty)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;

    new type = gJsonNodes[nodeId][jn_Type];
    new indent[128];
    new childIndent[128];

    if (pretty)
    {
        indent[0] = EOS;
        childIndent[0] = EOS;
        for (new i = 0; i < depth && i < 30; i++)
        {
            strcat(indent, "  ", sizeof(indent));
        }
        for (new i = 0; i < depth + 1 && i < 30; i++)
        {
            strcat(childIndent, "  ", sizeof(childIndent));
        }
    }

    switch (type)
    {
        case JSON_TYPE_NULL:
        {
            JSON_SerializeAppend("null");
        }
        case JSON_TYPE_STRING:
        {
            new escaped[JSON_MAX_VALUE_LEN];
            JSON_EscapeString(gJsonNodes[nodeId][jn_ValueStr], escaped, JSON_MAX_VALUE_LEN);
            JSON_SerializeAppendChar('"');
            JSON_SerializeAppend(escaped);
            JSON_SerializeAppendChar('"');
        }
        case JSON_TYPE_INT:
        {
            new tmp[32];
            JSON_IntToStr(tmp, gJsonNodes[nodeId][jn_ValueInt]);
            JSON_SerializeAppend(tmp);
        }
        case JSON_TYPE_FLOAT:
        {
            new tmp[64];
            format(tmp, sizeof(tmp), "%f", gJsonNodes[nodeId][jn_ValueFloat]);
            // Remove trailing zeros
            new l = strlen(tmp);
            while (l > 1 && tmp[l - 1] == '0' && tmp[l - 2] != '.')
            {
                tmp[l - 1] = EOS;
                l--;
            }
            JSON_SerializeAppend(tmp);
        }
        case JSON_TYPE_BOOL:
        {
            JSON_SerializeAppend(gJsonNodes[nodeId][jn_ValueBool] ? "true" : "false");
        }
        case JSON_TYPE_OBJECT:
        {
            JSON_SerializeAppendChar('{');

            new child = gJsonNodes[nodeId][jn_FirstChild];
            new bool:first = true;

            while (child != JSON_INVALID_NODE)
            {
                if (!first)
                    JSON_SerializeAppendChar(',');

                if (pretty)
                {
                    JSON_SerializeAppendChar('\n');
                    JSON_SerializeAppend(childIndent);
                }

                // Key
                new escapedKey[JSON_MAX_KEY_LEN];
                JSON_EscapeString(gJsonNodes[child][jn_Key], escapedKey, JSON_MAX_KEY_LEN);
                JSON_SerializeAppendChar('"');
                JSON_SerializeAppend(escapedKey);
                JSON_SerializeAppendChar('"');
                JSON_SerializeAppendChar(':');

                if (pretty)
                    JSON_SerializeAppendChar(' ');

                // Value
                JSON_SerializeNode(child, depth + 1, pretty);

                first = false;
                child = gJsonNodes[child][jn_NextSibling];
            }

            if (!first && pretty)
            {
                JSON_SerializeAppendChar('\n');
                JSON_SerializeAppend(indent);
            }

            JSON_SerializeAppendChar('}');
        }
        case JSON_TYPE_ARRAY:
        {
            JSON_SerializeAppendChar('[');

            new child = gJsonNodes[nodeId][jn_FirstChild];
            new bool:first = true;

            while (child != JSON_INVALID_NODE)
            {
                if (!first)
                    JSON_SerializeAppendChar(',');

                if (pretty)
                {
                    JSON_SerializeAppendChar('\n');
                    JSON_SerializeAppend(childIndent);
                }

                JSON_SerializeNode(child, depth + 1, pretty);

                first = false;
                child = gJsonNodes[child][jn_NextSibling];
            }

            if (!first && pretty)
            {
                JSON_SerializeAppendChar('\n');
                JSON_SerializeAppend(indent);
            }

            JSON_SerializeAppendChar(']');
        }
    }
    return 1;
}

stock JSON_Serialize(nodeId, dest[], maxlen = sizeof(dest), bool:pretty = false)
{
    gSerializeBuffer[0] = EOS;
    gSerializePos = 0;

    if (!JSON_SerializeNode(nodeId, 0, pretty))
    {
        dest[0] = EOS;
        return 0;
    }

    new len = strlen(gSerializeBuffer);
    if (len >= maxlen)
    {
        strmid(dest, gSerializeBuffer, 0, maxlen - 1, maxlen);
        dest[maxlen - 1] = EOS;
    }
    else
    {
        dest[0] = EOS;
        strcat(dest, gSerializeBuffer, maxlen);
    }
    return 1;
}

stock JSON_SerializeToFile(nodeId, const filename[], bool:pretty = true)
{
    new buffer[JSON_SERIALIZE_BUFFER];
    if (!JSON_Serialize(nodeId, buffer, JSON_SERIALIZE_BUFFER, pretty))
        return 0;

    new File:fp = fopen(filename, io_write);
    if (!fp) return 0;

    fwrite(fp, buffer);
    fclose(fp);
    return 1;
}

// ============================================================================
//                     DOCUMENT SERIALIZE HELPERS
// ============================================================================
// BOM crash in v2.1.1, fixed that shit.

stock JSON_SerializeDoc(docId, dest[], maxlen = sizeof(dest), bool:pretty = false)
{
    new root = JSON_GetRootNode(docId);
    if (root == JSON_INVALID_NODE)
    {
        dest[0] = EOS;
        return 0;
    }
    return JSON_Serialize(root, dest, maxlen, pretty);
}

stock JSON_SaveDocument(docId, const filename[], bool:pretty = true)
{
    new root = JSON_GetRootNode(docId);
    if (root == JSON_INVALID_NODE) return 0;
    return JSON_SerializeToFile(root, filename, pretty);
}

// ============================================================================
//                     DEEP COPY / CLONE
// ============================================================================
// v2.1.3: forgot null nodes.

stock JSON_CloneNode(docId, sourceNode)
{
    if (sourceNode < 0 || sourceNode >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[sourceNode][jn_Used]) return JSON_INVALID_NODE;

    new newNode = JSON_AllocNode(docId);
    if (newNode == JSON_INVALID_NODE) return JSON_INVALID_NODE;

    gJsonNodes[newNode][jn_Type] = gJsonNodes[sourceNode][jn_Type];
    strcat(gJsonNodes[newNode][jn_Key], gJsonNodes[sourceNode][jn_Key], JSON_MAX_KEY_LEN);
    strcat(gJsonNodes[newNode][jn_ValueStr], gJsonNodes[sourceNode][jn_ValueStr], JSON_MAX_VALUE_LEN);
    gJsonNodes[newNode][jn_ValueInt] = gJsonNodes[sourceNode][jn_ValueInt];
    gJsonNodes[newNode][jn_ValueFloat] = gJsonNodes[sourceNode][jn_ValueFloat];
    gJsonNodes[newNode][jn_ValueBool] = gJsonNodes[sourceNode][jn_ValueBool];

    // Clone children recursively
    new child = gJsonNodes[sourceNode][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new clonedChild = JSON_CloneNode(docId, child);
        if (clonedChild != JSON_INVALID_NODE)
        {
            JSON_AppendChild(newNode, clonedChild);
        }
        child = gJsonNodes[child][jn_NextSibling];
    }

    return newNode;
}

// ============================================================================
//                     MERGE TWO OBJECTS
// ============================================================================

stock JSON_MergeObjects(docId, targetNode, sourceNode, bool:overwrite = true)
{
    if (gJsonNodes[targetNode][jn_Type] != JSON_TYPE_OBJECT) return 0;
    if (gJsonNodes[sourceNode][jn_Type] != JSON_TYPE_OBJECT) return 0;

    new child = gJsonNodes[sourceNode][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new existing = JSON_GetObjectChild(targetNode, gJsonNodes[child][jn_Key]);

        if (existing != JSON_INVALID_NODE)
        {
            if (overwrite)
            {
                // If both are objects, merge recursively
                if (gJsonNodes[existing][jn_Type] == JSON_TYPE_OBJECT &&
                    gJsonNodes[child][jn_Type] == JSON_TYPE_OBJECT)
                {
                    JSON_MergeObjects(docId, existing, child, overwrite);
                }
                else
                {
                    new cloned = JSON_CloneNode(docId, child);
                    if (cloned != JSON_INVALID_NODE)
                    {
                        JSON_ObjectSetValue(targetNode, gJsonNodes[child][jn_Key], cloned);
                    }
                }
            }
        }
        else
        {
            new cloned = JSON_CloneNode(docId, child);
            if (cloned != JSON_INVALID_NODE)
            {
                JSON_ObjectSetValue(targetNode, gJsonNodes[child][jn_Key], cloned);
            }
        }

        child = gJsonNodes[child][jn_NextSibling];
    }
    return 1;
}

// ============================================================================
//                     COMPARISON / EQUALITY
// ============================================================================
// v1.2: garbage. v2.1.3: still probably garbage

stock bool:JSON_Equal(nodeA, nodeB)
{
    if (nodeA == JSON_INVALID_NODE && nodeB == JSON_INVALID_NODE) return true;
    if (nodeA == JSON_INVALID_NODE || nodeB == JSON_INVALID_NODE) return false;

    if (gJsonNodes[nodeA][jn_Type] != gJsonNodes[nodeB][jn_Type]) return false;

    new type = gJsonNodes[nodeA][jn_Type];

    switch (type)
    {
        case JSON_TYPE_NULL:
            return true;
        case JSON_TYPE_STRING:
            return (strcmp(gJsonNodes[nodeA][jn_ValueStr], gJsonNodes[nodeB][jn_ValueStr]) == 0);
        case JSON_TYPE_INT:
            return (gJsonNodes[nodeA][jn_ValueInt] == gJsonNodes[nodeB][jn_ValueInt]);
        case JSON_TYPE_FLOAT:
            return (gJsonNodes[nodeA][jn_ValueFloat] == gJsonNodes[nodeB][jn_ValueFloat]);
        case JSON_TYPE_BOOL:
            return (gJsonNodes[nodeA][jn_ValueBool] == gJsonNodes[nodeB][jn_ValueBool]);
        case JSON_TYPE_OBJECT, JSON_TYPE_ARRAY:
        {
            if (gJsonNodes[nodeA][jn_ChildCount] != gJsonNodes[nodeB][jn_ChildCount])
                return false;

            new childA = gJsonNodes[nodeA][jn_FirstChild];
            new childB = gJsonNodes[nodeB][jn_FirstChild];

            while (childA != JSON_INVALID_NODE && childB != JSON_INVALID_NODE)
            {
                if (type == JSON_TYPE_OBJECT)
                {
                    if (strcmp(gJsonNodes[childA][jn_Key], gJsonNodes[childB][jn_Key]) != 0)
                        return false;
                }

                if (!JSON_Equal(childA, childB)) // how the hell does it even work
                    return false;

                childA = gJsonNodes[childA][jn_NextSibling];
                childB = gJsonNodes[childB][jn_NextSibling];
            }
            return true;
        }
    }
    return false;
}

// ============================================================================
//                     SEARCH / FIND FUNCTIONS
// ============================================================================

stock JSON_FindByKey(nodeId, const key[], startFrom = JSON_INVALID_NODE)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;

    new bool:pastStart = (startFrom == JSON_INVALID_NODE);

    // Check current node
    if (pastStart && strcmp(gJsonNodes[nodeId][jn_Key], key) == 0)
        return nodeId;

    if (nodeId == startFrom)
        pastStart = true;

    // Search children
    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new result = JSON_FindByKey(child, key, pastStart ? JSON_INVALID_NODE : startFrom);
        if (result != JSON_INVALID_NODE)
            return result;

        if (!pastStart && child == startFrom)
            pastStart = true;

        child = gJsonNodes[child][jn_NextSibling];
    }

    return JSON_INVALID_NODE;
}

stock JSON_FindByStringValue(nodeId, const value[])
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;

    if (gJsonNodes[nodeId][jn_Type] == JSON_TYPE_STRING)
    {
        if (strcmp(gJsonNodes[nodeId][jn_ValueStr], value) == 0)
            return nodeId;
    }

    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new result = JSON_FindByStringValue(child, value);
        if (result != JSON_INVALID_NODE)
            return result;
        child = gJsonNodes[child][jn_NextSibling];
    }

    return JSON_INVALID_NODE;
}

stock JSON_FindByIntValue(nodeId, value)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (!gJsonNodes[nodeId][jn_Used]) return JSON_INVALID_NODE;

    if (gJsonNodes[nodeId][jn_Type] == JSON_TYPE_INT)
    {
        if (gJsonNodes[nodeId][jn_ValueInt] == value)
            return nodeId;
    }

    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new result = JSON_FindByIntValue(child, value);
        if (result != JSON_INVALID_NODE)
            return result;
        child = gJsonNodes[child][jn_NextSibling];
    }

    return JSON_INVALID_NODE;
}

// ============================================================================
//                     ITERATION HELPERS
// ============================================================================
// At least the macros are clean now

stock JSON_IterateObject(objectNode, currentChild)
{
    if (objectNode < 0 || objectNode >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (gJsonNodes[objectNode][jn_Type] != JSON_TYPE_OBJECT) return JSON_INVALID_NODE;

    if (currentChild == JSON_INVALID_NODE)
        return gJsonNodes[objectNode][jn_FirstChild];

    return gJsonNodes[currentChild][jn_NextSibling];
}

// Same for arrays
stock JSON_IterateArray(arrayNode, currentChild)
{
    if (arrayNode < 0 || arrayNode >= JSON_MAX_NODES) return JSON_INVALID_NODE;
    if (gJsonNodes[arrayNode][jn_Type] != JSON_TYPE_ARRAY) return JSON_INVALID_NODE;

    if (currentChild == JSON_INVALID_NODE)
        return gJsonNodes[arrayNode][jn_FirstChild];

    return gJsonNodes[currentChild][jn_NextSibling];
}

// ============================================================================
//                     OBJECT KEYS EXTRACTION
// ============================================================================

stock JSON_GetObjectKeys(objectNode, keys[][], maxKeys, maxKeyLen = JSON_MAX_KEY_LEN)
{
    if (objectNode < 0 || objectNode >= JSON_MAX_NODES) return 0;
    if (gJsonNodes[objectNode][jn_Type] != JSON_TYPE_OBJECT) return 0;

    new count = 0;
    new child = gJsonNodes[objectNode][jn_FirstChild];

    while (child != JSON_INVALID_NODE && count < maxKeys)
    {
        format(keys[count], maxKeyLen, "%s", gJsonNodes[child][jn_Key]);
        count++;
        child = gJsonNodes[child][jn_NextSibling];
    }

    return count;
}

// ============================================================================
//                     SET VALUE BY PATH (DOT NOTATION)
// ============================================================================
// v2.1.1: array creation, finally

stock JSON_SetByPath(docId, rootNode, const path[], valueNode)
{
    new pathLen = strlen(path);
    if (pathLen == 0) return 0;

    // Find last dot or bracket to split parent path and final key
    new lastDot = -1;
    new lastBracket = -1;

    for (new i = pathLen - 1; i >= 0; i--)
    {
        if (path[i] == '.' && lastDot == -1 && lastBracket == -1)
        {
            lastDot = i;
            break;
        }
        if (path[i] == '[' && lastBracket == -1)
        {
            lastBracket = i;
            break;
        }
    }

    if (lastDot == -1 && lastBracket == -1)
    {
        // Single key, set directly on root
        if (gJsonNodes[rootNode][jn_Type] == JSON_TYPE_OBJECT)
        {
            return JSON_ObjectSetValue(rootNode, path, valueNode);
        }
        return 0;
    }

    new parentPath[256];
    new finalKey[JSON_MAX_KEY_LEN];

    if (lastDot != -1)
    {
        strmid(parentPath, path, 0, lastDot, sizeof(parentPath));
        strmid(finalKey, path, lastDot + 1, pathLen, JSON_MAX_KEY_LEN);
    }
    else
    {
        strmid(parentPath, path, 0, lastBracket, sizeof(parentPath));
        // Extract index from [N]
        strmid(finalKey, path, lastBracket, pathLen, JSON_MAX_KEY_LEN);
    }

    new parentNode = JSON_GetByPath(rootNode, parentPath);
    if (parentNode == JSON_INVALID_NODE)
    {
        // Auto-create parent objects
        parentNode = JSON_EnsurePath(docId, rootNode, parentPath);
        if (parentNode == JSON_INVALID_NODE) return 0;
    }

    if (gJsonNodes[parentNode][jn_Type] == JSON_TYPE_OBJECT)
    {
        return JSON_ObjectSetValue(parentNode, finalKey, valueNode);
    }
    else if (gJsonNodes[parentNode][jn_Type] == JSON_TYPE_ARRAY)
    {
        // Parse index from [N]
        new idxStr[12];
        new idxPos = 0;
        for (new i = 0; i < strlen(finalKey); i++)
        {
            if (finalKey[i] >= '0' && finalKey[i] <= '9')
                idxStr[idxPos++] = finalKey[i];
        }
        idxStr[idxPos] = EOS;
        new index = strval(idxStr);

        // Extend array if needed
        while (gJsonNodes[parentNode][jn_ChildCount] <= index)
        {
            JSON_ArrayAppend(parentNode, JSON_CreateNull(docId));
        }

        new target = JSON_GetArrayElement(parentNode, index);
        if (target != JSON_INVALID_NODE)
        {
            JSON_DetachNode(target);
            JSON_FreeNode(target);
        }
        return JSON_ArrayInsert(parentNode, index, valueNode);
    }

    return 0;
}

// Auto-create nested objects for a path
stock JSON_EnsurePath(docId, rootNode, const path[])
{
    new currentNode = rootNode;
    new pathPos = 0;
    new pathLen = strlen(path);
    new token[JSON_MAX_KEY_LEN];

    while (pathPos < pathLen && currentNode != JSON_INVALID_NODE)
    {
        new tokenPos = 0;

        if (path[pathPos] == '.')
            pathPos++;

        while (pathPos < pathLen && path[pathPos] != '.' && path[pathPos] != '[' && tokenPos < JSON_MAX_KEY_LEN - 1)
        {
            token[tokenPos++] = path[pathPos++];
        }
        token[tokenPos] = EOS;

        if (tokenPos == 0) break;

        if (gJsonNodes[currentNode][jn_Type] != JSON_TYPE_OBJECT)
            return JSON_INVALID_NODE;

        new child = JSON_GetObjectChild(currentNode, token);
        if (child == JSON_INVALID_NODE)
        {
            // Create intermediate object
            child = JSON_CreateObject(docId);
            if (child == JSON_INVALID_NODE) return JSON_INVALID_NODE;
            JSON_ObjectSetValue(currentNode, token, child);
        }
        currentNode = child;
    }

    return currentNode;
}

// Convenience setters by path
stock JSON_SetStringByPath(docId, rootNode, const path[], const value[])
{
    new valNode = JSON_CreateString(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_SetByPath(docId, rootNode, path, valNode);
}

stock JSON_SetIntByPath(docId, rootNode, const path[], value)
{
    new valNode = JSON_CreateInt(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_SetByPath(docId, rootNode, path, valNode);
}

stock JSON_SetFloatByPath(docId, rootNode, const path[], Float:value)
{
    new valNode = JSON_CreateFloat(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_SetByPath(docId, rootNode, path, valNode);
}

stock JSON_SetBoolByPath(docId, rootNode, const path[], bool:value)
{
    new valNode = JSON_CreateBool(docId, value);
    if (valNode == JSON_INVALID_NODE) return 0;
    return JSON_SetByPath(docId, rootNode, path, valNode);
}

// ============================================================================
//                     REMOVE BY PATH
// ============================================================================

stock JSON_RemoveByPath(rootNode, const path[])
{
    new node = JSON_GetByPath(rootNode, path);
    if (node == JSON_INVALID_NODE) return 0;
    JSON_DetachNode(node);
    JSON_FreeNode(node);
    return 1;
}

// ============================================================================
//                     STATISTICS / DEBUG
// ============================================================================
// DebugPrintNode saved my life here.

stock JSON_CountNodes(nodeId)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return 0;
    if (!gJsonNodes[nodeId][jn_Used]) return 0;

    new count = 1;
    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        count += JSON_CountNodes(child);
        child = gJsonNodes[child][jn_NextSibling];
    }
    return count;
}

stock JSON_GetMaxDepth(nodeId, currentDepth = 0)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return currentDepth;
    if (!gJsonNodes[nodeId][jn_Used]) return currentDepth;

    new maxD = currentDepth;
    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        new d = JSON_GetMaxDepth(child, currentDepth + 1);
        if (d > maxD) maxD = d;
        child = gJsonNodes[child][jn_NextSibling];
    }
    return maxD;
}

stock JSON_GetFreeNodeCount()
{
    new count = 0;
    for (new i = 0; i < JSON_MAX_NODES; i++)
    {
        if (!gJsonNodes[i][jn_Used])
            count++;
    }
    return count;
}

stock JSON_GetUsedNodeCount()
{
    return JSON_MAX_NODES - JSON_GetFreeNodeCount();
}

stock JSON_DebugPrintNode(nodeId, depth = 0)
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) return;
    if (!gJsonNodes[nodeId][jn_Used]) return;

    new indent[128];
    indent[0] = EOS;
    for (new i = 0; i < depth && i < 30; i++)
        strcat(indent, "  ", sizeof(indent));

    new typeName[16];
    JSON_GetNodeTypeName(nodeId, typeName);

    new msg[256];
    format(msg, sizeof(msg), "%s[%d] key=\"%s\" type=%s val=\"%s\"",
        indent, nodeId, gJsonNodes[nodeId][jn_Key], typeName, gJsonNodes[nodeId][jn_ValueStr]);
    print(msg);

    new child = gJsonNodes[nodeId][jn_FirstChild];
    while (child != JSON_INVALID_NODE)
    {
        JSON_DebugPrintNode(child, depth + 1);
        child = gJsonNodes[child][jn_NextSibling];
    }
}

// ============================================================================
//                     QUICK BUILD HELPERS
// ============================================================================

// Build a JSON document with root object and set it as root
stock JSON_BuildObject(&docId)
{
    JSON_Init();
    docId = JSON_CreateDocument();
    if (docId == JSON_INVALID_DOCUMENT) return JSON_INVALID_NODE;

    new root = JSON_CreateObject(docId);
    if (root == JSON_INVALID_NODE)
    {
        JSON_DestroyDocument(docId);
        docId = JSON_INVALID_DOCUMENT;
        return JSON_INVALID_NODE;
    }

    gJsonDocs[docId][jd_RootNode] = root;
    return root;
}

// Build a JSON document with root array
stock JSON_BuildArray(&docId)
{
    JSON_Init();
    docId = JSON_CreateDocument();
    if (docId == JSON_INVALID_DOCUMENT) return JSON_INVALID_NODE;

    new root = JSON_CreateArray(docId);
    if (root == JSON_INVALID_NODE)
    {
        JSON_DestroyDocument(docId);
        docId = JSON_INVALID_DOCUMENT;
        return JSON_INVALID_NODE;
    }

    gJsonDocs[docId][jd_RootNode] = root;
    return root;
}

// ============================================================================
//                     FOREACH MACROS
// ============================================================================

#define JSON_foreach_object(%0,%1) \
    for (new %0 = JSON_GetFirstChild(%1); %0 != JSON_INVALID_NODE; %0 = JSON_GetNextSibling(%0))

#define JSON_foreach_array(%0,%1) \
    for (new %0 = JSON_GetFirstChild(%1); %0 != JSON_INVALID_NODE; %0 = JSON_GetNextSibling(%0))

// ============================================================================
//                     CLEANUP ALL
// ============================================================================

stock JSON_Cleanup()
{
    for (new i = 0; i < JSON_MAX_DOCUMENTS; i++)
    {
        if (gJsonDocs[i][jd_Used])
            JSON_DestroyDocument(i);
    }

    for (new i = 0; i < JSON_MAX_NODES; i++)
    {
        gJsonNodes[i][jn_Used] = false;
    }

    gJsonInitialized = false;
    return 1;
}

// ============================================================================
//                     TYPE CONVERSION
// ============================================================================

stock JSON_ToString(nodeId, dest[], maxlen = sizeof(dest))
{
    if (nodeId < 0 || nodeId >= JSON_MAX_NODES) { dest[0] = EOS; return 0; }

    new type = gJsonNodes[nodeId][jn_Type];
    switch (type)
    {
        case JSON_TYPE_STRING:
            format(dest, maxlen, "%s", gJsonNodes[nodeId][jn_ValueStr]);
        case JSON_TYPE_INT:
            format(dest, maxlen, "%d", gJsonNodes[nodeId][jn_ValueInt]);
        case JSON_TYPE_FLOAT:
            format(dest, maxlen, "%f", gJsonNodes[nodeId][jn_ValueFloat]);
        case JSON_TYPE_BOOL:
            format(dest, maxlen, "%s", gJsonNodes[nodeId][jn_ValueBool] ? "true" : "false");
        case JSON_TYPE_NULL:
            format(dest, maxlen, "null");
        default:
            return JSON_Serialize(nodeId, dest, maxlen, false);
    }
    return 1;
}

// ============================================================================
//                     VALIDATE JSON STRING
// ============================================================================

stock bool:JSON_Validate(const jsonString[])
{
    new docId;
    new bool:valid = (JSON_Parse(jsonString, docId) != 0);
    if (docId != JSON_INVALID_DOCUMENT)
        JSON_DestroyDocument(docId);
    return valid;
}

// ============================================================================
//                     MINIFY (compact serialize)
// ============================================================================

stock JSON_Minify(nodeId, dest[], maxlen = sizeof(dest))
{
    return JSON_Serialize(nodeId, dest, maxlen, false);
}

// ============================================================================
//                     PRETTIFY
// ============================================================================

stock JSON_Prettify(nodeId, dest[], maxlen = sizeof(dest))
{
    return JSON_Serialize(nodeId, dest, maxlen, true);
}

// 
// If you made it this far, you deserve a medal.
// This library has been iterated on countless times.
// Probably still has bugs I haven't found yet, feel free to report them if you find any.
// But it works... and that's what matters.
// Nima Bastani
// 2024-2026 project. Way more effort than a "side project" should be.
