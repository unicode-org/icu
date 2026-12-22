// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

// Fuzzer for the Transliterator engine, which no existing fuzzer reaches
// (the whole translit/rbt stack is unreferenced by the other targets and is
// garbage-collected out of their binaries):
// - Transliterator::createFromRules(): the rules mini-language parser
//   (rbt_pars.cpp, rbt_rule.cpp, rbt_set.cpp) plus the transformation
//   engine (rbt.cpp, rbt_data.cpp, translit.cpp) and the toRules()
//   serialization direction;
// - Transliterator::createInstance(): the ICUService registry lookup
//   (common/serv*.cpp) driven by a fuzzed ID, plus the built-in system
//   transforms the ID resolves to.
//
// Threat model: real applications feed user-supplied rule text and IDs from
// untrusted sources into these public APIs. The fuzzed bytes are exactly
// those strings; everything else (locale-independent engine state) is held
// fixed. Rules and text are length-capped because Transliterator has no
// built-in time limit and pathological rules/text pairs must not become a
// fuzzer timeout.

#include <cstring>
#include <memory>

#include "unicode/localpointer.h"
#include "unicode/translit.h"
#include "unicode/unistr.h"

static const int32_t MAX_RULES = 2000;
static const int32_t MAX_TEXT = 512;
static const int32_t MAX_ID = 60;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size < 5) {
    return 0;
  }

  // Two selector bytes keep the char16 payload 2-byte aligned (the
  // build.sh seed-corpus convention reinterprets the rest of the input).
  uint16_t opts;
  std::memcpy(&opts, data, sizeof(opts));
  data += 2;
  size -= 2;

  size_t unistr_size = size / 2;
  std::unique_ptr<char16_t[]> fuzzbuff(new char16_t[unistr_size]);
  std::memcpy(fuzzbuff.get(), data, unistr_size * 2);
  icu::UnicodeString fuzzstr(false, fuzzbuff.get(), unistr_size);

  // First half of the payload: rule text; second half: text to transform.
  icu::UnicodeString rules =
      fuzzstr.tempSubString(0, fuzzstr.length() / 2).tempSubString(0, MAX_RULES);
  icu::UnicodeString text =
      fuzzstr.tempSubString(fuzzstr.length() / 2).tempSubString(0, MAX_TEXT);

  UTransDirection dir = (opts & 1) ? UTRANS_REVERSE : UTRANS_FORWARD;

  // Rules parser + transformation engine + serialization direction.
  UParseError parseError = { 0, 0, {0}, {0} };
  UErrorCode status = U_ZERO_ERROR;
  std::unique_ptr<icu::Transliterator> trans(
      icu::Transliterator::createFromRules("fuzz", rules, dir, parseError, status));
  if (trans != nullptr) {
    trans->transliterate(text);
    icu::UnicodeString out;
    trans->toRules(out, (opts & 2) != 0);
  }

  // ICUService registry lookup over a fuzzed ID; if it resolves to a system
  // transliterator, run it over the bounded text as well.
  status = U_ZERO_ERROR;
  std::unique_ptr<icu::Transliterator> byId(
      icu::Transliterator::createInstance(
          fuzzstr.tempSubString(0, MAX_ID), dir, parseError, status));
  if (byId != nullptr) {
    byId->transliterate(text);
  }
  return 0;
}
