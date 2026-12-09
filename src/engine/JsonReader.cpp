#include "engine/JsonReader.h"
#include <fstream>
#include <iostream>
using namespace std;

bool JsonReader::isSpaceChar(char ch) const
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

bool JsonReader::isDigitChar(char ch) const
{
    return ch >= '0' && ch <= '9';
}

int JsonReader::skipWhitespace(int pos, int endPos) const
{
    while (pos < endPos && isSpaceChar(content[pos]))
    {
        pos++;
    }
    return pos;
}

// check braces and brackets match outside strings
bool JsonReader::checkBalanced() const
{
    int len = (int)content.length();
    int braceDepth = 0;
    int bracketDepth = 0;
    bool inString = false;
    bool sawRootBrace = false;

    for (int i = 0; i < len; i++)
    {
        char ch = content[i];
        if (inString)
        {
            if (ch == '\\')
            {
                i++;
                if (i >= len)
                {
                    return false;
                }
            }
            else if (ch == '"')
            {
                inString = false;
            }
        }
        else
        {
            if (ch == '"')
            {
                inString = true;
            }
            else if (ch == '{')
            {
                braceDepth++;
                sawRootBrace = true;
            }
            else if (ch == '}')
            {
                braceDepth--;
                if (braceDepth < 0)
                {
                    return false;
                }
            }
            else if (ch == '[')
            {
                bracketDepth++;
            }
            else if (ch == ']')
            {
                bracketDepth--;
                if (bracketDepth < 0)
                {
                    return false;
                }
            }
        }
    }

    if (inString || braceDepth != 0 || bracketDepth != 0 || !sawRootBrace)
    {
        return false;
    }
    return true;
}

bool JsonReader::load(string path)
{
    content = "";
    loaded = false;

    ifstream file(path.c_str());
    if (!file.is_open())
    {
        cout << "JsonReader error: could not open file " << path << endl;
        return false;
    }

    char ch;
    while (file.get(ch))
    {
        content += ch;
    }
    file.close();

    if (content.length() == 0)
    {
        cout << "JsonReader error: file is empty " << path << endl;
        return false;
    }

    if (!checkBalanced())
    {
        cout << "JsonReader error: malformed JSON structure in " << path << endl;
        content = "";
        return false;
    }

    loaded = true;
    return true;
}

bool JsonReader::isLoaded() const
{
    return loaded;
}

int JsonReader::getLength() const
{
    return (int)content.length();
}

int JsonReader::findKey(string key, int startPos) const
{
    return findKey(key, startPos, (int)content.length());
}

// find key inside range while ignoring string values
int JsonReader::findKey(string key, int startPos, int endPos) const
{
    if (!loaded)
    {
        return -1;
    }

    int len = (int)content.length();
    if (startPos < 0)
    {
        startPos = 0;
    }
    if (endPos > len)
    {
        endPos = len;
    }

    int braceDepth = 0;
    int bracketDepth = 0;
    int i = startPos;

    // If starting directly on an object's opening '{', step inside it
    if (i < endPos && content[i] == '{')
    {
        i++;
    }

    while (i < endPos)
    {
        char ch = content[i];

        if (ch == '"')
        {
            int strStart = i;
            string token = "";
            if (!parseStringAt(i, endPos, token))
            {
                return -1;
            }

            // Only match keys at the current object's own nesting level
            if (braceDepth == 0 && bracketDepth == 0 && token == key)
            {
                int after = skipWhitespace(i, endPos);
                if (after < endPos && content[after] == ':')
                {
                    return after + 1;
                }
            }
            if (i <= strStart)
            {
                i++;
            }
        }
        else if (ch == '{')
        {
            braceDepth++;
            i++;
        }
        else if (ch == '}')
        {
            if (braceDepth == 0)
            {
                return -1;
            }
            braceDepth--;
            i++;
        }
        else if (ch == '[')
        {
            bracketDepth++;
            i++;
        }
        else if (ch == ']')
        {
            if (bracketDepth > 0)
            {
                bracketDepth--;
            }
            i++;
        }
        else
        {
            i++;
        }
    }

    return -1;
}

bool JsonReader::parseIntAt(int& pos, int endPos, int& outValue) const
{
    pos = skipWhitespace(pos, endPos);
    if (pos >= endPos)
    {
        return false;
    }

    bool negative = false;
    if (content[pos] == '-')
    {
        negative = true;
        pos++;
    }

    if (pos >= endPos || !isDigitChar(content[pos]))
    {
        return false;
    }

    int value = 0;
    while (pos < endPos && isDigitChar(content[pos]))
    {
        value = value * 10 + (content[pos] - '0');
        pos++;
    }

    if (negative)
    {
        value = -value;
    }

    outValue = value;
    return true;
}

bool JsonReader::parseStringAt(int& pos, int endPos, string& outValue) const
{
    pos = skipWhitespace(pos, endPos);
    if (pos >= endPos || content[pos] != '"')
    {
        return false;
    }

    pos++; // skip opening quote
    string result = "";

    while (pos < endPos)
    {
        char ch = content[pos];
        if (ch == '\\')
        {
            pos++;
            if (pos >= endPos)
            {
                return false;
            }
            result += content[pos];
            pos++;
        }
        else if (ch == '"')
        {
            pos++; // skip closing quote
            outValue = result;
            return true;
        }
        else
        {
            result += ch;
            pos++;
        }
    }

    return false;
}

bool JsonReader::readInt(string key, int startPos, int endPos, int& outValue) const
{
    int pos = findKey(key, startPos, endPos);
    if (pos < 0)
    {
        return false;
    }
    return parseIntAt(pos, endPos, outValue);
}

// parse signed decimal number from json
bool JsonReader::readFloat(string key, int startPos, int endPos, float& outValue) const
{
    int pos = findKey(key, startPos, endPos);
    if (pos < 0)
    {
        return false;
    }

    pos = skipWhitespace(pos, endPos);
    if (pos >= endPos)
    {
        return false;
    }

    bool negative = false;
    if (content[pos] == '-')
    {
        negative = true;
        pos++;
    }

    if (pos >= endPos || !isDigitChar(content[pos]))
    {
        return false;
    }

    float value = 0.0f;
    while (pos < endPos && isDigitChar(content[pos]))
    {
        value = value * 10.0f + (float)(content[pos] - '0');
        pos++;
    }

    if (pos < endPos && content[pos] == '.')
    {
        pos++;
        float place = 0.1f;
        if (pos >= endPos || !isDigitChar(content[pos]))
        {
            return false;
        }
        while (pos < endPos && isDigitChar(content[pos]))
        {
            value += (float)(content[pos] - '0') * place;
            place *= 0.1f;
            pos++;
        }
    }

    if (negative)
    {
        value = -value;
    }

    outValue = value;
    return true;
}

bool JsonReader::readBool(string key, int startPos, int endPos, bool& outValue) const
{
    int pos = findKey(key, startPos, endPos);
    if (pos < 0)
    {
        return false;
    }

    pos = skipWhitespace(pos, endPos);
    if (pos + 4 <= endPos && content.substr(pos, 4) == "true")
    {
        outValue = true;
        return true;
    }
    if (pos + 5 <= endPos && content.substr(pos, 5) == "false")
    {
        outValue = false;
        return true;
    }
    return false;
}

bool JsonReader::readString(string key, int startPos, int endPos, string& outValue) const
{
    int pos = findKey(key, startPos, endPos);
    if (pos < 0)
    {
        return false;
    }
    return parseStringAt(pos, endPos, outValue);
}

// find start and end brackets of a json array
bool JsonReader::getArrayRange(string key, int startPos, int endPos, int& begin, int& end) const
{
    int pos = findKey(key, startPos, endPos);
    if (pos < 0)
    {
        return false;
    }

    pos = skipWhitespace(pos, endPos);
    if (pos >= endPos || content[pos] != '[')
    {
        return false;
    }

    begin = pos;
    int depth = 0;
    bool inString = false;

    for (int i = pos; i < endPos; i++)
    {
        char ch = content[i];
        if (inString)
        {
            if (ch == '\\')
            {
                i++;
            }
            else if (ch == '"')
            {
                inString = false;
            }
        }
        else
        {
            if (ch == '"')
            {
                inString = true;
            }
            else if (ch == '[')
            {
                depth++;
            }
            else if (ch == ']')
            {
                depth--;
                if (depth == 0)
                {
                    end = i;
                    return true;
                }
            }
        }
    }

    return false;
}

int* JsonReader::readIntArray(string key, int startPos, int endPos, int& outCount) const
{
    outCount = -1;
    int arrBegin = 0;
    int arrEnd = 0;
    if (!getArrayRange(key, startPos, endPos, arrBegin, arrEnd))
    {
        return nullptr;
    }

    // First pass: count valid integers
    int count = 0;
    int pos = skipWhitespace(arrBegin + 1, arrEnd);
    while (pos < arrEnd)
    {
        int temp = 0;
        if (!parseIntAt(pos, arrEnd, temp))
        {
            return nullptr;
        }
        count++;
        pos = skipWhitespace(pos, arrEnd);
        if (pos < arrEnd)
        {
            if (content[pos] != ',')
            {
                return nullptr;
            }
            pos = skipWhitespace(pos + 1, arrEnd);
            if (pos >= arrEnd)
            {
                return nullptr;
            }
        }
    }

    outCount = count;
    if (count == 0)
    {
        return nullptr;
    }

    // Second pass: allocate and fill
    int* result = new int[count];
    int idx = 0;
    pos = skipWhitespace(arrBegin + 1, arrEnd);
    while (pos < arrEnd && idx < count)
    {
        int val = 0;
        parseIntAt(pos, arrEnd, val);
        result[idx] = val;
        idx++;
        pos = skipWhitespace(pos, arrEnd);
        if (pos < arrEnd && content[pos] == ',')
        {
            pos = skipWhitespace(pos + 1, arrEnd);
        }
    }

    return result;
}

string* JsonReader::readStringArray(string key, int startPos, int endPos, int& outCount) const
{
    outCount = -1;
    int arrBegin = 0;
    int arrEnd = 0;
    if (!getArrayRange(key, startPos, endPos, arrBegin, arrEnd))
    {
        return nullptr;
    }

    // First pass: count strings
    int count = 0;
    int pos = skipWhitespace(arrBegin + 1, arrEnd);
    while (pos < arrEnd)
    {
        string temp = "";
        if (!parseStringAt(pos, arrEnd, temp))
        {
            return nullptr;
        }
        count++;
        pos = skipWhitespace(pos, arrEnd);
        if (pos < arrEnd)
        {
            if (content[pos] != ',')
            {
                return nullptr;
            }
            pos = skipWhitespace(pos + 1, arrEnd);
            if (pos >= arrEnd)
            {
                return nullptr;
            }
        }
    }

    outCount = count;
    if (count == 0)
    {
        return nullptr;
    }

    // Second pass: allocate and fill
    string* result = new string[count];
    int idx = 0;
    pos = skipWhitespace(arrBegin + 1, arrEnd);
    while (pos < arrEnd && idx < count)
    {
        string val = "";
        parseStringAt(pos, arrEnd, val);
        result[idx] = val;
        idx++;
        pos = skipWhitespace(pos, arrEnd);
        if (pos < arrEnd && content[pos] == ',')
        {
            pos = skipWhitespace(pos + 1, arrEnd);
        }
    }

    return result;
}

// count objects inside a json array
int JsonReader::countObjects(int begin, int end) const
{
    if (!loaded || begin < 0 || end >= (int)content.length() || begin > end)
    {
        return -1;
    }

    int count = 0;
    int depth = 0;
    bool inString = false;

    for (int i = begin + 1; i < end; i++)
    {
        char ch = content[i];
        if (inString)
        {
            if (ch == '\\')
            {
                i++;
            }
            else if (ch == '"')
            {
                inString = false;
            }
        }
        else
        {
            if (ch == '"')
            {
                inString = true;
            }
            else if (ch == '{')
            {
                if (depth == 0)
                {
                    count++;
                }
                depth++;
            }
            else if (ch == '}')
            {
                depth--;
                if (depth < 0)
                {
                    return -1;
                }
            }
        }
    }

    if (depth != 0 || inString)
    {
        return -1;
    }
    return count;
}

// step to the next object inside a json array
bool JsonReader::nextObject(int& pos, int end, int& objBegin, int& objEnd) const
{
    if (!loaded || pos < 0 || end >= (int)content.length())
    {
        return false;
    }

    bool inString = false;
    int i = pos;
    while (i < end)
    {
        char ch = content[i];
        if (inString)
        {
            if (ch == '\\')
            {
                i++;
            }
            else if (ch == '"')
            {
                inString = false;
            }
        }
        else
        {
            if (ch == '"')
            {
                inString = true;
            }
            else if (ch == '{')
            {
                objBegin = i;
                int depth = 1;
                i++;
                while (i < end && depth > 0)
                {
                    char inner = content[i];
                    if (inString)
                    {
                        if (inner == '\\')
                        {
                            i++;
                        }
                        else if (inner == '"')
                        {
                            inString = false;
                        }
                    }
                    else
                    {
                        if (inner == '"')
                        {
                            inString = true;
                        }
                        else if (inner == '{')
                        {
                            depth++;
                        }
                        else if (inner == '}')
                        {
                            depth--;
                            if (depth == 0)
                            {
                                objEnd = i;
                                pos = i + 1;
                                return true;
                            }
                        }
                    }
                    i++;
                }
                return false;
            }
        }
        i++;
    }

    return false;
}
