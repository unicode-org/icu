// © 2016 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html
/*
 **********************************************************************
 *   Copyright (C) 2005-2016, International Business Machines
 *   Corporation and others.  All Rights Reserved.
 **********************************************************************
 */

#include <initializer_list>
#include <stddef.h>
#include <string_view>

#include "unicode/utypes.h"

#if !UCONFIG_NO_CONVERSION

#include "csmatch.h"
#include "csr2022.h"
#include "inputext.h"

U_NAMESPACE_BEGIN

int32_t CharsetRecog_2022::match_2022(
        std::string_view text, std::initializer_list<std::string_view> escapeSequences) const {
    int32_t hits = 0;
    int32_t misses = 0;
    int32_t shifts = 0;
    int32_t quality;

    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == 0x1B) {
            bool matched = false;
            const auto remaining = text.substr(i);
            for (const auto sequence : escapeSequences) {
                if (remaining.substr(0, sequence.size()) == sequence) {
                    ++hits;
                    i += sequence.size() - 1;
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                ++misses;
            }
        } else if (text[i] == 0x0E || text[i] == 0x0F) {
            ++shifts;
        }
    }

    if (hits == 0) {
        return 0;
    }

    //
    // Initial quality is based on relative proportion of recognized vs.
    //   unrecognized escape sequences. 
    //   All good:  quality = 100;
    //   half or less good: quality = 0;
    //   linear inbetween.
    quality = (100*hits - 100*misses) / (hits + misses);

    // Back off quality if there were too few escape sequences seen.
    //   Include shifts in this computation, so that KR does not get penalized
    //   for having only a single Escape sequence, but many shifts.
    if (hits+shifts < 5) {
        quality -= (5-(hits+shifts))*10;
    }

    if (quality < 0) {
        quality = 0;
    }

    return quality;
}

static constexpr std::initializer_list<std::string_view> escapeSequences_2022JP = {
    "\x1b\x24\x28\x43", // KS X 1001:1992
    "\x1b\x24\x28\x44", // JIS X 212-1990
    "\x1b\x24\x40",     // JIS C 6226-1978
    "\x1b\x24\x41",     // GB 2312-80
    "\x1b\x24\x42",     // JIS X 208-1983
    "\x1b\x26\x40",     // JIS X 208 1990, 1997
    "\x1b\x28\x42",     // ASCII
    "\x1b\x28\x48",     // JIS-Roman
    "\x1b\x28\x49",     // Half-width katakana
    "\x1b\x28\x4a",     // JIS-Roman
    "\x1b\x2e\x41",     // ISO 8859-1
    "\x1b\x2e\x46"      // ISO 8859-7
};

#if !UCONFIG_ONLY_HTML_CONVERSION
static constexpr std::initializer_list<std::string_view> escapeSequences_2022KR = {
    "\x1b\x24\x29\x43"};

static constexpr std::initializer_list<std::string_view> escapeSequences_2022CN = {
    "\x1b\x24\x29\x41", // GB 2312-80
    "\x1b\x24\x29\x47", // CNS 11643-1992 Plane 1
    "\x1b\x24\x2A\x48", // CNS 11643-1992 Plane 2
    "\x1b\x24\x29\x45", // ISO-IR-165
    "\x1b\x24\x2B\x49", // CNS 11643-1992 Plane 3
    "\x1b\x24\x2B\x4A", // CNS 11643-1992 Plane 4
    "\x1b\x24\x2B\x4B", // CNS 11643-1992 Plane 5
    "\x1b\x24\x2B\x4C", // CNS 11643-1992 Plane 6
    "\x1b\x24\x2B\x4D", // CNS 11643-1992 Plane 7
    "\x1b\x4e",         // SS2
    "\x1b\x4f",         // SS3
};
#endif

CharsetRecog_2022JP::~CharsetRecog_2022JP() {}

const char *CharsetRecog_2022JP::getName() const {
    return "ISO-2022-JP";
}

UBool CharsetRecog_2022JP::match(InputText *textIn, CharsetMatch *results) const {
    int32_t confidence = match_2022(textIn->inputBytes(), escapeSequences_2022JP);
    results->set(textIn, this, confidence);
    return (confidence > 0);
}

#if !UCONFIG_ONLY_HTML_CONVERSION
CharsetRecog_2022KR::~CharsetRecog_2022KR() {}

const char *CharsetRecog_2022KR::getName() const {
    return "ISO-2022-KR";
}

UBool CharsetRecog_2022KR::match(InputText *textIn, CharsetMatch *results) const {
    int32_t confidence = match_2022(textIn->inputBytes(), escapeSequences_2022KR);
    results->set(textIn, this, confidence);
    return (confidence > 0);
}

CharsetRecog_2022CN::~CharsetRecog_2022CN() {}

const char *CharsetRecog_2022CN::getName() const {
    return "ISO-2022-CN";
}

UBool CharsetRecog_2022CN::match(InputText *textIn, CharsetMatch *results) const {
    int32_t confidence = match_2022(textIn->inputBytes(), escapeSequences_2022CN);
    results->set(textIn, this, confidence);
    return (confidence > 0);
}
#endif

CharsetRecog_2022::~CharsetRecog_2022() {
    // nothing to do
}

U_NAMESPACE_END
#endif
