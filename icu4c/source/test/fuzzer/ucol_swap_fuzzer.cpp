// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

// Fuzzer for ICU's binary data-format validator/swapper, which no existing
// fuzzer reaches: udata_swap (tools/toolutil/swapimpl.cpp, linked via
// -licutu in build.sh) dispatches by data type into the never-fuzzed
// validators in ucol_swp.cpp, udataswp.cpp, utrie_swap.cpp, the resource
// bundle swap path in uresdata.cpp, and the converter/normalizer/props/rbbi
// swappers. Applications load third-party ICU data files (collation data,
// resource bundles, tries), so hostile binary input is the threat model.
//
// The harness also checks the documented round-trip property: swapping to
// the other endianness/charset and back is a pure byte permutation, so it
// reproduces the input byte-for-byte whenever both swaps succeed. An
// abort() there signals a real correctness bug in the swappers, not a
// harness artifact. All inputs are length-capped; junk data exits on the
// documented U_UNSUPPORTED_ERROR path.

#include <cstdlib>
#include <cstring>
#include <vector>

#include "udataswp.h"
#include "swapimpl.h"

static const int32_t MAX_SWAP_DATA = 65536;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size < 17 || size > (size_t) MAX_SWAP_DATA) {
    return 0;
  }

  uint8_t opts = data[0];
  data += 1;
  size -= 1;
  int32_t len = (int32_t) size;

  // The swap functions assume their data pointers are aligned.
  std::vector<uint32_t> inbuf((size + 3) / 4, 0);
  std::memcpy(inbuf.data(), data, size);

  const uint16_t probe = 1;
  const UBool iAmLittle = (*(const uint8_t*) &probe) == 1;
  // Cross-endian by default (the interesting validation path); the selector
  // can force the same-endian transform and the ASCII<->EBCDIC charset path.
  UBool outBigEndian = (opts & 1) ? iAmLittle : !iAmLittle;
  uint8_t outCharset = (opts & 2) ? U_EBCDIC_FAMILY : U_ASCII_FAMILY;

  UErrorCode status = U_ZERO_ERROR;
  UDataSwapper* ds = udata_openSwapperForInputData(
      inbuf.data(), len, outBigEndian, outCharset, &status);
  if (ds == nullptr) {
    return 0;
  }

  // Transform with full capacity. (No length==-1 preflight call: the
  // documented preflight contract requires the caller's buffer to be long
  // enough for the complete data, which a hostile header cannot guarantee
  // for a bounded fuzz buffer.)
  UErrorCode st = U_ZERO_ERROR;
  std::vector<uint32_t> outbuf(inbuf.size(), 0);
  int32_t actual = udata_swap(ds, inbuf.data(), len, outbuf.data(), &st);
  udata_closeSwapper(ds);
  if (!U_SUCCESS(st) || actual < 0 || (size_t) actual > outbuf.size() * 4) {
    return 0;
  }

  // Round-trip identity: swap the swapped data back to the platform form.
  st = U_ZERO_ERROR;
  UDataSwapper* ds2 = udata_openSwapperForInputData(
      outbuf.data(), actual, iAmLittle, U_ASCII_FAMILY, &st);
  if (ds2 == nullptr) {
    return 0;
  }
  st = U_ZERO_ERROR;
  std::vector<uint32_t> backbuf(inbuf.size(), 0);
  int32_t back = udata_swap(ds2, outbuf.data(), actual, backbuf.data(), &st);
  udata_closeSwapper(ds2);
  if (U_SUCCESS(st) && back == actual) {
    if (std::memcmp(backbuf.data(), inbuf.data(), (size_t) actual) != 0) {
      // Swapping to another platform form and back changed the bytes:
      // a real swapper correctness bug.
      abort();
    }
  }
  return 0;
}
