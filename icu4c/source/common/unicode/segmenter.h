// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#ifndef __SEGMENTER_H__
#define __SEGMENTER_H__

/**
 * \file
 * \brief C++ API: Segmenter base class.
 */

#include "unicode/utypes.h"

#if U_SHOW_CPLUSPLUS_API

#if UCONFIG_NO_BREAK_ITERATION

U_NAMESPACE_BEGIN

/*
 * Allow the declaration of APIs with pointers to BreakIterator
 * and Segmenter
 * even when break iteration is removed from the build.
 */
class BreakIterator;
class Segmenter;

U_NAMESPACE_END

#else

#include "unicode/brkiter.h"
#include "unicode/uobject.h"

#include <memory>
#include <string_view>

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {

template<typename T>
class SegmentIterator;

// ---------------------------------------------
// Segment
// ---------------------------------------------

template<typename T>
class Segment {
public:
    Segment() :
            start_(BreakIterator::DONE),
            limit_(BreakIterator::DONE),
            ruleStatus_(-1),
            source_(u"") {
    }

    ~Segment()
    {
    }

    Segment(int32_t start, int32_t limit, int32_t ruleStatus, T source) :
            start_(start),
            limit_(limit),
            ruleStatus_(ruleStatus),
            source_(source) {
    }

    int32_t getStart() {
       return start_;
    }

    int32_t getLimit() {
       return limit_;
    }

    int32_t getRuleStatus() {
       return ruleStatus_;
    }

    T getSource() {
       return source_.substr(start_, (limit_ - start_));
    }

    T getSubstr() {
       return source_.substr(start_, (limit_ - start_));
    }

    static Segment emptySegment() {
        Segment s;
        return s;
    }

private:
    const int32_t start_;
    const int32_t limit_;
    const int32_t ruleStatus_;
    const T source_;
};

//---------------------------------------------
//
// std::u16string_view specialization
//
//---------------------------------------------

template<>
inline Segment<std::u16string_view>::Segment() :
        start_(BreakIterator::DONE),
        limit_(BreakIterator::DONE),
        ruleStatus_(-1),
        source_(u"") {
}


//---------------------------------------------
//
// std::string_view specialization
//
//---------------------------------------------

template<>
inline Segment<std::string_view>::Segment() :
        start_(BreakIterator::DONE),
        limit_(BreakIterator::DONE),
        ruleStatus_(-1),
        source_("") {
}

// ---------------------------------------------
// Segments
// ---------------------------------------------

// Q: Should Segments subclass UMemory according to this text?:
//
// (One minor note on oss/icu/icu4c/source/common/unicode/segmenter.h:138:
// because Segments<T> doesn't currently inherit from UMemory,
// new SegmentsImpl<T>(...) uses global ::operator new rather than ICU's
// noexcept UMemory::operator new. Having class Segments : public UMemory both
// makes the result == nullptr OOM check meaningful and prevents Windows
// cross-DLL heap mismatches.)

template<typename T>
class Segments {
public:
    virtual ~Segments() = default;

    virtual bool isBoundary(int32_t i) = 0;

    virtual Segment<T> segmentAt(int32_t i, UErrorCode &errorCode) = 0;

    virtual SegmentIterator<T> segmentsFrom(int32_t i) = 0;

    virtual SegmentIterator<T> begin() = 0;

    virtual SegmentIterator<T> end() = 0;
};

// ---------------------------------------------
// Segmenter
// ---------------------------------------------

template<typename T>
class U_COMMON_API_CLASS Segmenter : public UObject {
public:
    // TODO: discuss if we want to take input type of UnicodeString or std::u16string_view
    // Note: std::u16string_view is mentioned in the design doc, FWIW
    // Note: Should we take a pointer or a reference?
    //   -> UnicodeString take by const reference; [u16]string_view by value
    // Note: this API also is mentioned in the design doc
    //  -> For UTF-8, we should either take ICU StringPiece or C++ string_view
    //     Let's use StringPiece for now.
    //     // TODO: discuss whether StringPiece or string_view
    // Note: need to return a pointer,
    // so that we don't just return a copy of the
    // base class *slice* of the implementation.
    virtual std::unique_ptr<Segments<T>> segment(T s, UErrorCode &errorCode);
protected:
    Segmenter() {}
    
    ~Segmenter() {}
};

// ---------------------------------------------
// namespace segmenter::impl
// ---------------------------------------------

namespace impl {
// Do not guard with #ifndef U_HIDE_INTERNAL_API: called inline from public headers.
/** @internal \cond */
U_COMMON_API std::unique_ptr<Segments<std::u16string_view>>
createSegments(const BreakIterator &breakIter, std::u16string_view source, UErrorCode &errorCode);

U_COMMON_API std::unique_ptr<Segments<std::string_view>>
createSegments(const BreakIterator &breakIter, std::string_view source, UErrorCode &errorCode);
/** \endcond */
}  // namespace segmenter::impl


}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif // __SEGMENTER_H__