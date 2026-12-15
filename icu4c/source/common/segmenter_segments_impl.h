// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#ifndef __SEGMENTER_SEGMENTS_IMPL_H__
#define __SEGMENTER_SEGMENTS_IMPL_H__

/**
 * \file
 * \brief C++ API: Common Segments impl class that can be used by all specific types of Segments impls.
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
#include "unicode/segmenter.h"
#include "unicode/segmenter_segment_iter.h"
#include "unicode/unistr.h"

#include <memory>

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {

template<typename T>
class SegmentsImpl : public Segments<T> {
public:
    bool isBoundary(int32_t i) override {
        std::unique_ptr<BreakIterator> breakIter(breakIterPrototype_->clone());
        return breakIter->isBoundary(i);
    }

    Segment<T> segmentAt(int32_t i, UErrorCode &errorCode) override {
        std::unique_ptr<BreakIterator> breakIter(breakIterPrototype_->clone());
        int32_t start;
        int32_t limit;
        int32_t ruleStatus;

        if (i < 0 || i >= static_cast<int32_t>(source_.length())) {
            errorCode = U_INDEX_OUTOFBOUNDS_ERROR;
            return Segment<T>::emptySegment();
        }

        bool isBoundary = breakIter->isBoundary(i);

        if (isBoundary) {
            start = i;
            limit = breakIter->next();
            ruleStatus = breakIter->getRuleStatus();
        } else {
            // BreakIterator.isBoundary(i) will advance forwards to the next boundary if the
            // argument
            // is not a boundary.
            limit = breakIter->current();
            ruleStatus = breakIter->getRuleStatus();
            start = breakIter->previous();
        }

        if (start == BreakIterator::DONE || limit == BreakIterator::DONE) {
            errorCode = U_INTERNAL_PROGRAM_ERROR;
            return Segment<T>::emptySegment();
        }

        Segment<T> s(start, limit, ruleStatus, source_);

        return s;
    }

    SegmentIterator<T> segmentsFrom(int32_t i) override {
        auto breakIter = std::unique_ptr<BreakIterator>(breakIterPrototype_->clone());
        SegmentIterator<T> segIter(std::move(breakIter), i, source_);

        return segIter;
    }

    SegmentIterator<T> begin() override {
        return segmentsFrom(0);
    }
    
    SegmentIterator<T> end() override {
        return segmentsFrom(this->source_.length());
    }

private:

    template<typename U>
    friend class RuleBasedSegmenter;
    
    template<typename V>
    friend class LocalizedSegmenter;

    SegmentsImpl() = default;

    SegmentsImpl(const BreakIterator & breakIter, T source) :
            source_(source) {
        breakIterPrototype_ = std::unique_ptr<BreakIterator>(breakIter.clone());
        setSourceStringInBreakIter(breakIterPrototype_, source_);
    }

    // extracted the string-specific functionality into a single method so that
    // template specialization can happen on this one single method
    // per string type / code unit length rather than potentially having to
    // write the full class's worth of methods for each string type / code unit
    // despite a lot of duplicate code
    void setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, T source);

    T source_;
    std::unique_ptr<BreakIterator> breakIterPrototype_;

};

//---------------------------------------------
//
// std::u16string_view specialization
//
//---------------------------------------------

// TODO: annotate with U_COMMON_API if necessary

template<>
inline void SegmentsImpl<std::u16string_view>::setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, std::u16string_view source) {
    UnicodeString tmpSource(UnicodeString::readOnlyAlias(source));
    breakIter->setText(tmpSource);
}

//---------------------------------------------
//
// std::string_view specialization
//
//---------------------------------------------

// TODO: annotate with U_COMMON_API if necessary

template<>
inline void SegmentsImpl<std::string_view>::setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, std::string_view source) {
    UErrorCode errorCode = U_ZERO_ERROR;
    icu::StringPiece sp(source);  // implicit from std::string_view

    UText ut = UTEXT_INITIALIZER;
    // StringPiece::data() may be nullptr when empty, while utext_openUTF8 requires non-null s.
    const char* data = sp.empty() ? "" : sp.data();
    utext_openUTF8(&ut, data, sp.size(), &errorCode);
    breakIter->setText(&ut, errorCode);
    utext_close(&ut);  // Safe: setText() shallow-clones ut; underlying sv buffer must stay alive
}

}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif // __SEGMENTER_SEGMENTS_IMPL_H__