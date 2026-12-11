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
#include "unicode/segmenter_rulebased.h"
#include "unicode/segmenter_segment_iter.h"
#include "unicode/uobject.h"
#include "unicode/unistr.h"

#include <memory>

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {

template<typename T>
class SegmentsImpl : public Segments<T> {
public:
    bool isBoundary(int32_t i) override {
        return breakIterPrototype_->clone()->isBoundary(i);
    }

    Segment<T> segmentAt(int32_t i, UErrorCode &errorCode) override {
        auto breakIter = breakIterPrototype_->clone();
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

        Segment s(start, limit, ruleStatus, source_);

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

        // TODO: check type and use appropriate method for UTF-8 vs. UTF-16
        // construction of UnicodeString
        UnicodeString tmpSource(UnicodeString::readOnlyAlias(source));

        breakIterPrototype_ = std::unique_ptr<BreakIterator>(breakIter.clone());
        breakIterPrototype_->setText(tmpSource);
    }

    T source_;
    std::unique_ptr<BreakIterator> breakIterPrototype_;

};

}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif // __SEGMENTER_SEGMENTS_IMPL_H__