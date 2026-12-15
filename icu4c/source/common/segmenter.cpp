// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#include "unicode/utypes.h"

#if !UCONFIG_NO_BREAK_ITERATION

#include "unicode/brkiter.h"
#include "unicode/segmenter.h"
#include "segmenter_segments_impl.h"

#include <memory>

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

// ---------------------------------------------
// namespace segmenter::impl
// ---------------------------------------------

namespace impl {
namespace {
template<typename T>
std::unique_ptr<Segments<T>> makeSegmentsImpl(
        const BreakIterator &breakIter, T source, UErrorCode &errorCode) {
    if (U_FAILURE(errorCode)) {
        return nullptr;
    }
    // Also lets you avoid the redundant stack-construct + move in the current code
    // and propagate errorCode from setSourceStringInBreakIter.
    std::unique_ptr<Segments<T>> result(new SegmentsImpl<T>(breakIter, source));
    if (result == nullptr) {
        errorCode = U_MEMORY_ALLOCATION_ERROR;
    }
    return result;
}
}  // namespace

std::unique_ptr<Segments<std::u16string_view>> createSegments(
        const BreakIterator &breakIter, std::u16string_view source, UErrorCode &errorCode) {
    return makeSegmentsImpl(breakIter, source, errorCode);
}

std::unique_ptr<Segments<std::string_view>> createSegments(
        const BreakIterator &breakIter, std::string_view source, UErrorCode &errorCode) {
    return makeSegmentsImpl(breakIter, source, errorCode);
}
}  // namespace segmenter::impl

}  // namespace segmenter

U_NAMESPACE_END

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */