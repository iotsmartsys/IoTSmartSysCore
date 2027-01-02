#include "EspIdfCommandParser.h"
#include "Contracts/Commands/CommandTypes.h"

#include <string>
#include <cstring>
#include "cJSON.h"

namespace iotsmartsys::platform::espressif
{
    EspIdfCommandParser::EspIdfCommandParser(iotsmartsys::core::ILogger &logger)
        : _logger(logger)
    {
    }

    const char *EspIdfCommandParser::skipWhitespace(const char *p, const char *end) const
    {
        while (p && p < end)
        {
            const char c = *p;
            if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
                break;
            ++p;
        }
        return p;
    }

    const char *EspIdfCommandParser::findKeyValueStart(const char *json, const char *end, const char *key) const
    {
        if (!json || !key)
            return nullptr;

        const size_t keyLen = std::strlen(key);
        const char *p = json;

        while (p && p < end)
        {
            // find opening quote
            const void *qv = std::memchr(p, '"', (size_t)(end - p));
            if (!qv)
                return nullptr;
            const char *q = (const char *)qv;
            q++; // after opening quote

            if (q + (ptrdiff_t)keyLen < end && std::strncmp(q, key, keyLen) == 0 && (q + keyLen) < end && q[keyLen] == '"')
            {
                const char *after = q + keyLen + 1;
                after = skipWhitespace(after, end);
                if (after && after < end && *after == ':')
                {
                    after++;
                    return skipWhitespace(after, end);
                }
            }

            p = q;
        }

        return nullptr;
    }

    const char *EspIdfCommandParser::parseJsonString(const char *p, const char *end, std::string &out) const
    {
        p = skipWhitespace(p, end);
        if (!p || p >= end || *p != '"')
            return nullptr;

        ++p; // skip opening quote
        std::string tmp;
        tmp.reserve(64);

        bool escaped = false;
        while (p < end)
        {
            const char c = *p++;

            if (escaped)
            {
                // Keep escapes in a normalized form; we'll unescape afterwards.
                tmp.push_back('\\');
                tmp.push_back(c);
                escaped = false;
                continue;
            }

            if (c == '\\')
            {
                escaped = true;
                continue;
            }

            if (c == '"')
            {
                out = tmp;
                unescapeJsonStringInPlace(out);
                return p;
            }

            tmp.push_back(c);
        }

        return nullptr; // unterminated
    }

    void EspIdfCommandParser::unescapeJsonStringInPlace(std::string &s) const
    {
        std::string out;
        out.reserve(s.size());

        for (size_t i = 0; i < s.size(); i++)
        {
            const char c = s[i];
            if (c == '\\' && i + 1 < s.size())
            {
                const char n = s[i + 1];
                switch (n)
                {
                case '"':
                    out.push_back('"');
                    break;
                case '\\':
                    out.push_back('\\');
                    break;
                case '/':
                    out.push_back('/');
                    break;
                case 'n':
                    out.push_back('\n');
                    break;
                case 'r':
                    out.push_back('\r');
                    break;
                case 't':
                    out.push_back('\t');
                    break;
                default:
                    out.push_back(n);
                    break;
                }
                i++;
            }
            else
            {
                out.push_back(c);
            }
        }

        s.swap(out);
    }

    bool EspIdfCommandParser::tryExtractJsonStringField(const char *json, size_t len, const char *key, std::string &out) const
    {
        if (!json || len == 0 || !key)
            return false;

        const char *end = json + len;
        const char *p = findKeyValueStart(json, end, key);
        if (!p)
            return false;

        // Only string values are supported here.
        if (p >= end || *p != '"')
            return false;

        std::string value;
        const char *next = parseJsonString(p, end, value);
        (void)next;
        if (!next)
            return false;

        out = value;
        return true;
    }

    bool EspIdfCommandParser::tryExtractJsonArgs(const char *json, size_t len, std::vector<std::pair<std::string, std::string>> &out) const
    {
        out.clear();

        if (!json || len == 0)
            return false;

        const char *end = json + len;
        const char *p = findKeyValueStart(json, end, "args");
        if (!p)
            return false;

        p = skipWhitespace(p, end);
        if (!p || p >= end || *p != '[')
            return false;

        ++p;
        bool inString = false;
        bool escaped = false;
        int objectDepth = 0;
        const char *objectStart = nullptr;

        while (p < end)
        {
            const char c = *p;

            if (inString)
            {
                if (escaped)
                {
                    escaped = false;
                }
                else if (c == '\\')
                {
                    escaped = true;
                }
                else if (c == '"')
                {
                    inString = false;
                }
                ++p;
                continue;
            }

            if (c == '"')
            {
                inString = true;
            }
            else if (c == '{')
            {
                if (objectDepth == 0)
                    objectStart = p;
                objectDepth++;
            }
            else if (c == '}')
            {
                if (objectDepth > 0)
                {
                    objectDepth--;
                    if (objectDepth == 0 && objectStart)
                    {
                        std::string key;
                        std::string value;
                        const size_t objectLen = (size_t)((p + 1) - objectStart);
                        if (tryExtractJsonStringField(objectStart, objectLen, "key", key) &&
                            tryExtractJsonStringField(objectStart, objectLen, "value", value))
                        {
                            out.emplace_back(key, value);
                        }
                        objectStart = nullptr;
                    }
                }
            }
            else if (c == ']' && objectDepth == 0)
            {
                return true;
            }

            ++p;
        }

        return false;
    }

    bool EspIdfCommandParser::extractRequestId(const char *json, size_t len, std::string &literal) const
    {
        // Validate the command and the top-level field before retaining the
        // original string token, including Unicode escapes and empty strings.
        const char *end = json + len;
        const char *parsedEnd = nullptr;
        cJSON *root = cJSON_ParseWithLengthOpts(json, len, &parsedEnd, false);
        if (!cJSON_IsObject(root) || skipWhitespace(parsedEnd, end) != end)
        {
            cJSON_Delete(root);
            return false;
        }
        const cJSON *field = cJSON_GetObjectItemCaseSensitive(root, "request_id");
        const bool present = field != nullptr;
        const bool valid = !present || cJSON_IsString(field);
        cJSON_Delete(root);
        if (!valid || !present)
        {
            return valid;
        }

        int depth = 0;
        for (const char *p = json; p < end;)
        {
            if (*p == '"')
            {
                const char *keyStart = p;
                std::string key;
                p = parseJsonString(p, end, key);
                if (!p)
                {
                    return false;
                }
                const char *keyEnd = p;
                p = skipWhitespace(p, end);
                if (depth == 1 && p < end && *p == ':')
                {
                    if (key != "request_id")
                    {
                        cJSON *decoded = cJSON_ParseWithLength(keyStart, keyEnd - keyStart);
                        const char *name = cJSON_GetStringValue(decoded);
                        const bool matches = name && std::strcmp(name, "request_id") == 0;
                        cJSON_Delete(decoded);
                        if (!matches)
                        {
                            continue;
                        }
                    }
                    const char *value = skipWhitespace(p + 1, end);
                    std::string ignored;
                    const char *after = parseJsonString(value, end, ignored);
                    if (!after)
                    {
                        return false;
                    }
                    literal.assign(value, after);
                    return true;
                }
                continue;
            }
            if (*p == '{' || *p == '[')
            {
                ++depth;
            }
            else if (*p == '}' || *p == ']')
            {
                --depth;
            }
            ++p;
        }
        return false;
    }

    iotsmartsys::core::DeviceCommand *EspIdfCommandParser::parseCommand(const char *jsonPayload, size_t payloadLen)
    {
        if (!jsonPayload || payloadLen == 0)
        {
           _logger.error("Failed to parse JSON payload: empty payload.");
            return nullptr;
        }

        std::string capabilityName;
        std::string deviceId;
        std::string value;
        std::string type;
        std::vector<std::pair<std::string, std::string>> args;

        const bool okCap = tryExtractJsonStringField(jsonPayload, payloadLen, "capability_name", capabilityName);
        const bool okDev = tryExtractJsonStringField(jsonPayload, payloadLen, "device_id", deviceId);
        const bool okVal = tryExtractJsonStringField(jsonPayload, payloadLen, "value", value);
        const bool okTyp = tryExtractJsonStringField(jsonPayload, payloadLen, "type", type);
        tryExtractJsonArgs(jsonPayload, payloadLen, args);

        if (!okCap || !okDev || !okVal)
        {
            _logger.error("CMD", "Failed to parse JSON: missing required fields (cap=%s dev=%s val=%s typ=%s).",
                          okCap ? "ok" : "missing",
                          okDev ? "ok" : "missing",
                          okVal ? "ok" : "missing",
                          okTyp ? "ok" : "missing");
            return nullptr;
        }

        iotsmartsys::core::DeviceCommand *outCmd = new iotsmartsys::core::DeviceCommand();
        outCmd->capability_name = capabilityName.c_str();
        outCmd->device_id = deviceId.c_str();
        outCmd->value = value.c_str();
        outCmd->type = okTyp ? type.c_str() : iotsmartsys::core::CommandTypeStrings::CAPABILITY_STR;
        outCmd->args = args;
        if (outCmd->getSystemCommand() == iotsmartsys::core::SystemCommands::START_PROVISIONING &&
            !extractRequestId(jsonPayload, payloadLen, outCmd->requestIdJson))
        {
            _logger.warn("Provisioning", "START_PROVISIONING rejected: invalid JSON or request_id.");
            delete outCmd;
            return nullptr;
        }

        return outCmd;
    }
}
