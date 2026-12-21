// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

// Fuzzer for the DateFormat pattern language through the C API: udat_open
// with UDAT_PATTERN over a fuzzed pattern, plus udat_format / udat_parse /
// udat_toPattern over fuzz text. The existing date_format_fuzzer never
// fuzzes pattern text (its udat_open call passes the skeleton buffer as the
// pattern argument), so the pattern mini-language parser and interpreter in
// smpdtfmt.cpp (992/2972 lines dark) and the udat.cpp C glue (46/807) are
// dark. Threat model: applications open date formats with user-supplied
// patterns and parse user-supplied date strings; the fuzzed bytes are
// exactly those two strings, with the locale held fixed (attacker does not
// choose the ICU locale in the common embedding).

#include <cstring>
#include <memory>

#include "fuzzer_utils.h"
#include "unicode/udat.h"
#include "unicode/unistr.h"

static const int32_t MAX_PATTERN = 200;
static const int32_t MAX_TEXT = 512;
static const int32_t RESULT_CAP = 256;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size < 7) {
    return 0;
  }

  // Two selector bytes (locale) + one style byte, then the 2-aligned
  // char16 payload.
  uint16_t rnd16;
  std::memcpy(&rnd16, data, sizeof(rnd16));
  uint8_t rnd8 = data[2];
  data += 3;
  size -= 3;

  size_t unistr_size = size / 2;
  std::unique_ptr<char16_t[]> fuzzbuff(new char16_t[unistr_size]);
  std::memcpy(fuzzbuff.get(), data, unistr_size * 2);
  icu::UnicodeString fuzzstr(false, fuzzbuff.get(), unistr_size);

  // First half of the payload: the pattern; second half: text to parse.
  icu::UnicodeString pattern =
      fuzzstr.tempSubString(0, fuzzstr.length() / 2).tempSubString(0, MAX_PATTERN);
  icu::UnicodeString text =
      fuzzstr.tempSubString(fuzzstr.length() / 2).tempSubString(0, MAX_TEXT);

  const icu::Locale& locale = GetRandomLocale(rnd16);

  UErrorCode status = U_ZERO_ERROR;
  UDateFormat* fmt = udat_open(UDAT_PATTERN, UDAT_PATTERN, locale.getName(),
                               nullptr, 0,
                               pattern.getBuffer(), pattern.length(), &status);
  if (fmt == nullptr || !U_SUCCESS(status)) {
    return 0;
  }

  UChar result[RESULT_CAP];

  // Pattern serialization, localized per selector.
  status = U_ZERO_ERROR;
  udat_toPattern(fmt, (rnd8 & 1) != 0, result, RESULT_CAP, &status);

  // Format an instant derived from the selector (bounded work).
  status = U_ZERO_ERROR;
  udat_format(fmt, (UDate) rnd16, result, RESULT_CAP, nullptr, &status);

  // Parse the fuzz text.
  status = U_ZERO_ERROR;
  int32_t pos = 0;
  udat_parse(fmt, text.getBuffer(), text.length(), &pos, &status);

  udat_close(fmt);
  return 0;
}
