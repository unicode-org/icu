// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#include "unicode/utypes.h"
#include "unicode/brkiter.h"
#include "unicode/parseerr.h"
#include "unicode/rbbi.h"
#include "unicode/segmenter_rulebased.h"

#include "segmenter_segments_impl.h"

U_NAMESPACE_BEGIN

namespace segmenter {

// ---------------------------------------------

RuleBasedSegmenter::RuleBasedSegmenter():
    breakIterPrototype_(nullptr)
{
    
}

RuleBasedSegmenter::RuleBasedSegmenter(std::unique_ptr<BreakIterator> && other) noexcept 
    : breakIterPrototype_(std::move(other))
{
    
}

RuleBasedSegmenter::RuleBasedSegmenter(RuleBasedSegmenter&& other) noexcept
    : breakIterPrototype_(std::move(other.breakIterPrototype_))
{

}

RuleBasedSegmenter& RuleBasedSegmenter::operator=(RuleBasedSegmenter&& other) noexcept {
    if (this != &other) {
        breakIterPrototype_ = std::move(other.breakIterPrototype_);
    }

    return *this;
}

RuleBasedSegmenter::~RuleBasedSegmenter() {
    
    breakIterPrototype_ = nullptr;
}

std::unique_ptr<Segments> RuleBasedSegmenter::segment(std::u16string_view s, UErrorCode & /*errorCode*/) {
    SegmentsImpl segments((*breakIterPrototype_), s);
    std::unique_ptr<SegmentsImpl> segmentsPtr = std::make_unique<SegmentsImpl>(std::move(segments));
    return segmentsPtr;
}

// ---------------------------------------------

}  // namespace segmenter

U_NAMESPACE_END