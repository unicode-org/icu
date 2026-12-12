// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#include "unicode/brkiter.h"
#include "unicode/segmenter.h"

U_NAMESPACE_BEGIN

namespace segmenter {

// ---------------------------------------------
// Segmenter
// ---------------------------------------------

template<>
std::unique_ptr<Segments<std::u16string_view>> Segmenter<std::u16string_view>::segment(std::u16string_view /*s*/, UErrorCode &errorCode) {
    if (U_SUCCESS(errorCode)) {
        errorCode = U_UNSUPPORTED_ERROR;
    }
    return nullptr;
}

template<>
std::unique_ptr<Segments<std::string_view>> Segmenter<std::string_view>::segment(std::string_view /*s*/, UErrorCode &errorCode) {
    if (U_SUCCESS(errorCode)) {
        errorCode = U_UNSUPPORTED_ERROR;
    }
    return nullptr;
}

}  // namespace segmenter

U_NAMESPACE_END