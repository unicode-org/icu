// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

// Fuzzer for the RFC 2445 VTIMEZONE parser and writer (vtzone.cpp), which is
// linked into the timezone stack but whose parser the existing fuzzers never
// enter (5% line coverage): the TimeZone and timezone_create fuzzers feed TZ
// IDs, never VTIMEZONE text. Calendar and sync applications parse VTIMEZONE
// blocks from untrusted iCalendar data - that is the threat model. The
// harness runs a parse -> write -> re-parse -> write round trip (no
// byte-identity assertion: write-format stability is not a documented
// invariant; the round trip is exercised for coverage under the sanitizer
// oracle), plus the write(start) and writeSimple(start) directions.

#include <cstring>
#include <memory>

#include "unicode/unistr.h"
#include "unicode/vtzone.h"

static const int32_t MAX_VTZ_TEXT = 4096;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size < 5) {
    return 0;
  }

  // Two selector bytes keep the char16 payload 2-byte aligned.
  uint16_t opts;
  std::memcpy(&opts, data, sizeof(opts));
  data += 2;
  size -= 2;

  size_t unistr_size = size / 2;
  std::unique_ptr<char16_t[]> fuzzbuff(new char16_t[unistr_size]);
  std::memcpy(fuzzbuff.get(), data, unistr_size * 2);
  icu::UnicodeString fuzzstr(false, fuzzbuff.get(), unistr_size);
  fuzzstr = fuzzstr.tempSubString(0, MAX_VTZ_TEXT);

  UErrorCode status = U_ZERO_ERROR;
  std::unique_ptr<icu::VTimeZone> vtz(
      icu::VTimeZone::createVTimeZone(fuzzstr, status));
  if (vtz == nullptr || !U_SUCCESS(status)) {
    return 0;
  }

  icu::UnicodeString written;
  vtz->write(written, status);
  if (!U_SUCCESS(status)) {
    return 0;
  }

  status = U_ZERO_ERROR;
  std::unique_ptr<icu::VTimeZone> vtz2(
      icu::VTimeZone::createVTimeZone(written, status));
  if (vtz2 != nullptr && U_SUCCESS(status)) {
    icu::UnicodeString written2;
    vtz2->write(written2, status);
  }

  if (opts & 1) {
    // Arbitrary instant derived from the selector.
    UDate start = (UDate) opts;
    status = U_ZERO_ERROR;
    icu::UnicodeString w3;
    vtz->write(start, w3, status);
    if (U_SUCCESS(status)) {
      status = U_ZERO_ERROR;
      icu::UnicodeString w4;
      vtz->writeSimple(start, w4, status);
    }
  }
  return 0;
}
