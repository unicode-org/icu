// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#ifndef __SEGMENTER_BOUNDARY_ITER_H__
#define __SEGMENTER_BOUNDARY_ITER_H__

/**
 * \file
 * \brief C++ API: An iterator class for boundaries of a Segmenter.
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
#include "uassert.h"

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {

// ---------------------------------------------
// BoundaryIterator
// ---------------------------------------------

template <typename T>
class BoundaryIterator {
public:
    BoundaryIterator() = delete;

    BoundaryIterator(std::unique_ptr<BreakIterator> breakIter, int32_t startIdx, T source, bool isDone, BoundaryIterDirection direction) :
            source_(source),
            breakIter_(std::move(breakIter)),
            isDone_(isDone),
            currIdx_(0),
            iterDirection_(direction) {
        
        if (iterDirection_ == BoundaryIterDirection::FORWARDS) {
            currIdx_ = breakIter_->following(startIdx);
        } else {
            U_ASSERT(iterDirection_ == BoundaryIterDirection::BACKWARDS);

            auto sourceLength = source.size();
            if (startIdx == 0) {
                currIdx_ = breakIter_->first();
            } else if (startIdx == static_cast<int32_t>(sourceLength)) {
                currIdx_ = breakIter_->last();
            } else {
                bool isOnBoundary =
                    0 <= startIdx
                    && startIdx < static_cast<int32_t>(sourceLength)
                    && breakIter_->isBoundary(startIdx);
                
                // The previous call to BreakIterator.isBoundary(startIdx) will have advanced
                // breakIter's
                // current position forwards to the next boundary if the argument, startIdx, is not
                // a
                // boundary. Therefore, in that case, we have to move back to the previous boundary.
                //
                // BreakIterator.isBoundary(startIdx) should have cached the surrounding 2
                // boundaries in the
                // BreakIterator, which means that BreakIterator.preceding(startIdx) shouldn't cost
                // significant extra time.
                //
                // BreakIterator.preceding(startIdx) is used in initialization instead of a simple
                // call to
                // BreakIterator.previous() since BreakIterator.preceding() can accept arguments
                // larger than
                // the last boundary and return the last boundary, whereas .previous() would return
                // DONE.
                // Thus, .preceding() provides symmetrical behavior to .following(), which we use in
                // the
                // forwards direction.
                currIdx_ = isOnBoundary ? startIdx : breakIter_->preceding(startIdx);
            }
        }

        if (currIdx_ == BreakIterator::DONE) {
            isDone_ = true;
        }
    }

    /**
     * Copy constructor for BoundaryIterator. *Note* This constructor clones
     * the BreakIterator.
     */
    BoundaryIterator(const BoundaryIterator & other) :
            source_(other.source_),
            isDone_(other.isDone_),
            currIdx_(other.currIdx_) {
        auto tempBreakIter = std::unique_ptr<BreakIterator>(other.breakIter_->clone());
        breakIter_ = std::move(tempBreakIter);
    }

    /**
     * Copy assignment operator for BoundaryIterator. *Note* This method clones
     * the BreakIterator.
     */
    BoundaryIterator& operator=(const BoundaryIterator & other) {
        BoundaryIterator temp(other);
        std::swap(*this, temp);
        return *this;
    }

    bool operator==(const BoundaryIterator &other) const {
        return source_ == other.source_
            && isDone_ == other.isDone_
            && (isDone_ || (currIdx_ == other.currIdx_));
    }

    bool operator!=(const BoundaryIterator &other) const {
        return !(*this == other);
    }

    // TODO: (can wait until TC discussion) in new API, should we return int32_t or int64_t boundaries?
    int32_t operator*() const {
        if (isDone_) {
            return -1;
        }

        return currIdx_;
    }

    BoundaryIterator & operator++() {
        currIdx_ = breakIter_->next();
        if (currIdx_ == BreakIterator::DONE) {
            isDone_ = true;
        }
        return *this;
    }

    BoundaryIterator & operator--() {
        currIdx_ = breakIter_->previous();
        if (currIdx_ == BreakIterator::DONE) {
            isDone_ = true;
        }
        return *this;
    }

    // TODO: implement operator->()

    /**
     * Post-increment operator for BoundaryIterator.
     * *Note* This operator's implementation clones the BreakIterator because
     * it does a copy assignment. Consider using the pre-increment operator if
     * performance is a concern.
     */
    BoundaryIterator operator++(int) {
        auto tmp = *this;
        ++*this;
        return tmp;
    }

    /**
     * Post-decrement operator for BoundaryIterator.
     * *Note* This operator's implementation clones the BreakIterator because
     * it does a copy assignment. Consider using the pre-decrement operator if
     * performance is a concern.
     */
    BoundaryIterator operator--(int) {
        auto tmp = *this;
        --*this;
        return tmp;
    }

private:
    T source_;
    std::unique_ptr<BreakIterator> breakIter_;
    mutable bool isDone_;
    mutable int32_t currIdx_;
    mutable BoundaryIterDirection iterDirection_;
};

}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif // __SEGMENTER_BOUNDARY_ITER_H__