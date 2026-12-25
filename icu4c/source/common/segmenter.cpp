// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#include "unicode/utypes.h"

#if !UCONFIG_NO_BREAK_ITERATION

#include "unicode/brkiter.h"
#include "unicode/segmenter.h"

#include <memory>

U_NAMESPACE_BEGIN

namespace segmenter {

// ---------------------------------------------
// Segmenter
// ---------------------------------------------

template<>
std::unique_ptr<Segments<std::u16string_view>> Segmenter<std::u16string_view>::segment(std::u16string_view /*s*/, UErrorCode &errorCode) const {
    if (U_SUCCESS(errorCode)) {
        errorCode = U_UNSUPPORTED_ERROR;
    }
    return nullptr;
}

template<>
std::unique_ptr<Segments<std::string_view>> Segmenter<std::string_view>::segment(std::string_view /*s*/, UErrorCode &errorCode) const {
    if (U_SUCCESS(errorCode)) {
        errorCode = U_UNSUPPORTED_ERROR;
    }
    return nullptr;
}

template<>
std::unique_ptr<Boundaries<std::u16string_view>> Segmenter<std::u16string_view>::boundaries(std::u16string_view /*s*/, UErrorCode &errorCode) const {
    if (U_SUCCESS(errorCode)) {
        errorCode = U_UNSUPPORTED_ERROR;
    }
    return nullptr;
}

template<>
std::unique_ptr<Boundaries<std::string_view>> Segmenter<std::string_view>::boundaries(std::string_view /*s*/, UErrorCode &errorCode) const {
    if (U_SUCCESS(errorCode)) {
        errorCode = U_UNSUPPORTED_ERROR;
    }
    return nullptr;
}

}  // namespace segmenter

U_NAMESPACE_END

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */