#pragma once

#include <stdbool.h>

typedef struct StringView {
    const char* Data;
    size_t Length;
} StringView;

StringView StringViewCreate(const char* ptr, size_t len);
StringView StringViewFromCString(const char* cstr);
const char* StringViewGetData(const StringView strv);
size_t StringViewGetLength(const StringView strv);
char StringViewAt(const StringView strv, size_t idx);

void StringViewRemovePrefix(StringView* strv, size_t amount);
void StringViewRemovePostfix(StringView* strv, size_t amount);
StringView StringViewGetSubstring(StringView strv, size_t pos, size_t len);

int StringViewCompare(StringView sv1, StringView sv2);
bool StringViewEquals(StringView sv1, StringView sv2);
bool StringViewStartsWith(StringView sv, StringView prefix);
bool StringViewEndsWith(StringView sv, StringView postfix);

