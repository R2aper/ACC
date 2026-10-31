#include "stringview.h"

#include <string.h>
#include <assert.h>

StringView StringViewCreate(const char* ptr, size_t len)
{
    StringView strv;
    strv.Data = (char*)ptr;
    strv.Length = len;
    return strv;
}

StringView StringViewFromCString(const char* cstr)
{
    if (cstr == NULL)
        return StringViewCreate(NULL, 0);

    return StringViewCreate(cstr, strlen(cstr));
}

const char* StringViewGetData(const StringView strv)
{
    return strv.Data;
}

size_t StringViewGetLength(const StringView strv)
{
    return strv.Length;
}

char StringViewAt(const StringView strv, size_t idx)
{
    return strv.Data[idx];
}

void StringViewRemovePrefix(StringView* strv, size_t amount)
{
    assert(strv != NULL);
    assert(amount <= strv->Length);

    if (amount == 0)
        return;

    if (amount == strv->Length)
    {
        strv->Length = 0;
        return;
    }

    strv->Data += amount;
    strv->Length -= amount;
}

void StringViewRemovePostfix(StringView* strv, size_t amount)
{
    assert(strv != NULL);
    assert(amount <= strv->Length);

    strv->Length -= amount;
}

StringView StringViewGetSubstring(StringView strv, size_t pos, size_t len)
{
    assert(pos <= strv.Length);
    assert(len <= strv.Length - pos);

    if (pos == strv.Length)
        return StringViewCreate(NULL, 0);

    return StringViewCreate(strv.Data + pos, len);
}

int StringViewCompare(StringView sv1, StringView sv2)
{
    size_t minLength = sv1.Length < sv2.Length
        ? sv1.Length
        : sv2.Length;

    if (minLength > 0)
    {
        int result = memcmp(sv1.Data, sv2.Data, minLength);

        if (result != 0)
            return result;
    }

    if (sv1.Length < sv2.Length)
        return -1;

    if (sv1.Length > sv2.Length)
        return 1;

    return 0;
}

bool StringViewEquals(StringView sv1, StringView sv2)
{
    return StringViewCompare(sv1, sv2) == 0;
}

bool StringViewStartsWith(StringView sv, StringView prefix)
{
    if (prefix.Length > sv.Length)
        return false;

    if (prefix.Length == 0)
        return true;

    return memcmp(sv.Data, prefix.Data, prefix.Length) == 0;
}

bool StringViewEndsWith(StringView sv, StringView postfix)
{
    if (postfix.Length > sv.Length)
        return false;

    if (postfix.Length == 0)
        return true;

    return memcmp(
        sv.Data + (sv.Length - postfix.Length),
        postfix.Data,
        postfix.Length
    ) == 0;
}