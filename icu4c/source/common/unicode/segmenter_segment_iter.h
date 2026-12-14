// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#ifndef __SEGMENTER_SEGMENT_ITER_H__
#define __SEGMENTER_SEGMENT_ITER_H__

/**
 * \file
 * \brief C++ API: An iterator class for Segment.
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

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {


// ---------------------------------------------
// enums
// ---------------------------------------------

// ---------------------------------------------
// SegmentIterator
// ---------------------------------------------

template <typename T>
class SegmentIterator {
public:
    SegmentIterator() = delete;

    SegmentIterator(std::unique_ptr<BreakIterator> breakIter, int32_t startIdx, T source) :
            startIdx_(startIdx),
            limitIdx_(startIdx),
            source_(source),
            breakIter_(std::move(breakIter)),
            iterLogicState_(IterLogicalState::HERE) {
    }

    /**
     * Copy constructor for SegmentIterator. *Note* This constructor clones
     * the BreakIterator.
     */
    SegmentIterator(const SegmentIterator & other) :
            startIdx_(other.startIdx_),
            limitIdx_(other.limitIdx_),
            source_(other.source_),
            iterLogicState_(other.iterLogicState_) {
        auto tempBreakIter = std::unique_ptr<BreakIterator>(other.breakIter_->clone());
        breakIter_ = std::move(tempBreakIter);
    }

    /**
     * Copy assignment operator for SegmentIterator. *Note* This method clones
     * the BreakIterator.
     */
    SegmentIterator& operator=(const SegmentIterator & other) {
        SegmentIterator temp(other);
        std::swap(*this, temp);
        return *this;
    }

    bool operator==(const SegmentIterator &other) const {
        return startIdx_ == other.startIdx_
            && source_ == other.source_;
    }

    bool operator!=(const SegmentIterator &other) const {
        return !(*this == other);
    }

    Segment<T> operator*() const {    
        if (iterLogicState_ == IterLogicalState::HERE) {

            // Note: BreakIterator.isBoundary() is a stateful operation. It resets the position in the
            // BreakIterator, and thus doesn't just return whether the input is on a boundary.
            bool startIdxIsBoundary = breakIter_->isBoundary(startIdx_);
            
            if (startIdxIsBoundary) {
                limitIdx_ = breakIter_->next();
                ruleStatus_ = breakIter_->getRuleStatus();
            } else {
                // if startIdx wasn't on a boundary, then the call to isBoundary will have advanced
                // it to the next boundary, which is the limit of the segment
                limitIdx_ = breakIter_->current();
                ruleStatus_ = breakIter_->getRuleStatus();
                // go back to get the start of the segment
                startIdx_ = breakIter_->previous();
                // reset current position of BreakIterator to be limit of segment
                breakIter_->isBoundary(limitIdx_);
            }
            iterLogicState_ = IterLogicalState::FORWARDS;
        }

        Segment<T> s(startIdx_, limitIdx_, ruleStatus_, source_);
        return s;
    }

    SegmentIterator & operator++() {
        if (iterLogicState_ == IterLogicalState::FORWARDS) {
            startIdx_ = limitIdx_;
            iterLogicState_ = IterLogicalState::HERE;
        } else if (iterLogicState_ == IterLogicalState::HERE) {
            // Note: BreakIterator.isBoundary() is a stateful operation. It resets the position in the
            // BreakIterator, and thus doesn't just return whether the input is on a boundary.
            bool startIdxIsBoundary = breakIter_->isBoundary(startIdx_);

            if (startIdxIsBoundary) {
                limitIdx_ = breakIter_->next();
                ruleStatus_ = breakIter_->getRuleStatus();
                startIdx_ = limitIdx_;
            }
        } else /* iterLogicState_ == IterLogicalState::BACKWARDS */ {
            startIdx_ = limitIdx_;
            // TODO: ask Robin if breakIter_->isBoundary(i) or breakIter_->next()
            // is faster, and whether that affects the ability to compute rule status
            breakIter_->isBoundary(limitIdx_);
            ruleStatus_ = breakIter_->getRuleStatus();
            iterLogicState_ = IterLogicalState::HERE;
        }

        return *this;
    }

    SegmentIterator & operator--() {
        if (iterLogicState_ == IterLogicalState::FORWARDS) {
            breakIter_->isBoundary(startIdx_);
            ruleStatus_ = breakIter_->getRuleStatus();
            limitIdx_ = startIdx_;
            startIdx_ = breakIter_->previous();
            iterLogicState_ = IterLogicalState::BACKWARDS;
        } else {
            limitIdx_ = startIdx_;

            // Note: BreakIterator.isBoundary() is a stateful operation. It resets the position in the
            // BreakIterator, and thus doesn't just return whether the input is on a boundary.
            bool limitIdxIsBoundary = breakIter_->isBoundary(limitIdx_);
            if (!limitIdxIsBoundary) {
                limitIdx_ = breakIter_->current();
            }
            
            ruleStatus_ = breakIter_->getRuleStatus();
            startIdx_ = breakIter_->previous();
            iterLogicState_ = IterLogicalState::BACKWARDS;
        }

        return *this;
    }

    // TODO: implement operator->()

    /**
     * Post-increment operator for SegmentIterator.
     * *Note* This operator's implementation clones the BreakIterator because
     * it does a copy assignment. Consider using the pre-increment operator if
     * performance is a concern.
     */
    SegmentIterator operator++(int) {
        auto tmp = *this;
        ++*this;
        return tmp;
    }

    /**
     * Post-decrement operator for SegmentIterator.
     * *Note* This operator's implementation clones the BreakIterator because
     * it does a copy assignment. Consider using the pre-decrement operator if
     * performance is a concern.
     */
    SegmentIterator operator--(int) {
        auto tmp = *this;
        --*this;
        return tmp;
    }

private:
    enum IterLogicalState {
        // Represents the state in which we know both the start
        // and limit of the segment that we are logically "at"
        // (more precisely: the iterator is logically at the start
        // index), and the actual index of the breakIter_ is at
        // the start
        //
        // Invariant:
        // startIdx_ == breakIter_->current()
        // we have computed startIdx_ and limitIdx_
        BACKWARDS = -1,
        // Represents the state in which we only know the
        // current index (both the logical index of the iterator
        // and the actual index of the breakIter_ are the same),
        // meaning that we don't know the full info needed yet
        // for operator* to return its Segment.
        //
        // Invariant:
        // startIdx_ == limitIdx_ == breakIter_->current()
        //
        // Note: you can think of the logical position of the iterator
        // as tracking the startIdx_.
        // This, in turn, implies that operator== only should & only needs to
        // compare startIdx_.
        // Ex: an iterator in the HERE state with the iterator initialized
        // to index 0 will have
        // startIdx_ == limitIdx_ == breakIter_->current() == 0,
        // while the last segment when iterating backwards will have
        // start = 0, limit = x when the state = BACKWARDS, for some x
        // (length of first segment is x-1),
        // yet they both represent the logical position of the iterator being
        // at the start of the text.
        HERE = 0,
        // Represents the state in which we know both the start
        // and limit of the segment that we are logically "at"
        // (more precisely: the iterator is logically at the start
        // index), and the actual index of the breakIter_ is at
        // the limit
        //
        // Invariant:
        // limitIdx_ == breakIter_->current()
        // we have computed startIdx_ and limitIdx_
        FORWARDS = 1,
    };

    mutable int32_t startIdx_;
    mutable int32_t limitIdx_;
    mutable int32_t ruleStatus_;
    T source_;
    std::unique_ptr<BreakIterator> breakIter_;
    mutable IterLogicalState iterLogicState_;

    bool isCurrentSegmentValid() const {
        return (
            startIdx_ != BreakIterator::DONE
                && limitIdx_ != BreakIterator::DONE
        );
    }
};

}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif // __SEGMENTER_SEGMENT_ITER_H__