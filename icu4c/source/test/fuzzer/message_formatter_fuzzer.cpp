// © 2024 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

// Fuzzer for the MessageFormat (MF1) and MessageFormat v2 (MF2) parsers and
// evaluators.
//
// MF2 evaluation previously ran in no fuzzer: the original harness only
// built the MessageFormatter (parse + check), so the evaluator, the function
// registry, the Formattable layer and the serialization were unreferenced
// and got garbage-collected out of every fuzz binary. This harness evaluates
// as well as parses, with named arguments of both scalar types (string and
// number), because real applications evaluate untrusted message resources
// with attacker-influenceable argument values - that is the threat model.

#include <cstring>
#include <map>
#include <memory>
#include <stddef.h>
#include <stdint.h>
#include <string.h>


#include "fuzzer_utils.h"
#include "unicode/messageformat2.h"
#include "unicode/messageformat2_arguments.h"
#include "unicode/messageformat2_formattable.h"
#include "unicode/messagepattern.h"
#include "unicode/msgfmt.h"

static const int32_t MAX_ARG_STRING = 64;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  UParseError pe = { 0, 0, {0}, {0} };
  UErrorCode status = U_ZERO_ERROR;

  if (size < 4) {
    return 0;
  }

  // Two selector bytes (locale choice) keep the char16 payload 2-aligned.
  uint16_t opts;
  std::memcpy(&opts, data, sizeof(opts));
  data += 2;
  size -= 2;

  size_t unistr_size = size/2;
  std::unique_ptr<char16_t[]> fuzzbuff(new char16_t[unistr_size]);
  std::memcpy(fuzzbuff.get(), data, unistr_size * 2);
  icu::UnicodeString fuzzstr(false, fuzzbuff.get(), unistr_size);

  icu::MessageFormat mfmt(fuzzstr, status);

  status = U_ZERO_ERROR;
  icu::MessagePattern mpat(fuzzstr, &pe, status);
  pe = { 0, 0, {0}, {0} };

  status = U_ZERO_ERROR;
  icu::message2::MessageFormatter msgfmt2 =
      icu::message2::MessageFormatter::Builder(status)
      .setLocale(GetRandomLocale(opts))
      .setPattern(fuzzstr, pe, status)
      .build(status);
  if (U_SUCCESS(status)) {
    // Evaluation path: registry, formattable layer, serialization, errors.
    icu::message2::MessageArguments noArgs;
    status = U_ZERO_ERROR;
    msgfmt2.formatToString(noArgs, status);

    status = U_ZERO_ERROR;
    std::map<icu::UnicodeString, icu::message2::Formattable> argMap;
    argMap.emplace(icu::UnicodeString("n"),
                   icu::message2::Formattable((double) (opts % 1000)));
    argMap.emplace(icu::UnicodeString("s"),
                   icu::message2::Formattable(
                       fuzzstr.tempSubString(0, MAX_ARG_STRING)));
    icu::message2::MessageArguments args(argMap, status);
    if (U_SUCCESS(status)) {
      msgfmt2.formatToString(args, status);
    }
  }
  return 0;
}

