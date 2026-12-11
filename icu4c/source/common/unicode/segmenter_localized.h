// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#ifndef __SEGEMENTER_LOCALIZED_H__
#define __SEGEMENTER_LOCALIZED_H__

/**
 * \file
 * \brief C++ API: Localized (locale based) Segmenter impl class.
 */

#include "unicode/utypes.h"

#if U_SHOW_CPLUSPLUS_API

#if !UCONFIG_NO_BREAK_ITERATION

#include "unicode/brkiter.h"
#include "unicode/locid.h"
#include "unicode/parseerr.h"
// #include "unicode/rbbi.h"
#include "unicode/segmenter.h"
#include "segmenter_segments_impl.h"

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {

// ---------------------------------------------
// forward declarations
// ---------------------------------------------

template <typename T>
class U_COMMON_API_CLASS LocalizedSegmenterBuilder;

// ---------------------------------------------
// enums
// ---------------------------------------------

enum SegmentationType {
    // Q: is it okay to include UNKNOWN? not present in Java version
    // because enums could be initialized to null and checked by
    // builder during validation phase.
    UNKNOWN,
    GRAPHEME_CLUSTER,
    WORD,
    LINE,
    SENTENCE,
};

// ---------------------------------------------
// LocalizedSegmenter
// ---------------------------------------------

template <typename T>
class U_COMMON_API_CLASS LocalizedSegmenter : public Segmenter<T> {

public:
    ~LocalizedSegmenter() {       
        breakIterPrototype_ = nullptr;
    }

    LocalizedSegmenter(LocalizedSegmenter&& other) noexcept :
            breakIterPrototype_(std::move(other.breakIterPrototype_)) {
    }

    LocalizedSegmenter& operator=(LocalizedSegmenter&& other) noexcept {
        if (this != &other) {
            breakIterPrototype_ = std::move(other.breakIterPrototype_);
        }

        return *this;
    }

    std::unique_ptr<Segments<T>> segment(T s, UErrorCode & /*errorCode*/) override {
        SegmentsImpl<T> segments((*breakIterPrototype_), s);
        std::unique_ptr<SegmentsImpl<T>> segmentsPtr = std::make_unique<SegmentsImpl<T>>(std::move(segments));
        return segmentsPtr;
    }

    std::unique_ptr<SegmentsUTF8> segment(StringPiece /*s*/, UErrorCode &errorCode) {
        if (U_SUCCESS(errorCode)) {
            errorCode = U_UNSUPPORTED_ERROR;
        }

        return nullptr;
    }

private:
    
    friend class LocalizedSegmenterBuilder<T>;

    LocalizedSegmenter() {
        breakIterPrototype_ = nullptr;
    }

    // move constructor to allow builder to build from a configured BreakIterator instance
    LocalizedSegmenter(Locale locale, SegmentationType segmentationType, UErrorCode &errorCode) {
        switch (segmentationType) {
            case SegmentationType::LINE:
                breakIterPrototype_.reset(BreakIterator::createLineInstance(locale, errorCode));
                break;
            case SegmentationType::SENTENCE:
                breakIterPrototype_.reset(BreakIterator::createSentenceInstance(locale, errorCode));
                break;
            case SegmentationType::WORD:
                breakIterPrototype_.reset(BreakIterator::createWordInstance(locale, errorCode));
                break;
            case SegmentationType::GRAPHEME_CLUSTER:
            case SegmentationType::UNKNOWN:
                breakIterPrototype_.reset(BreakIterator::createCharacterInstance(locale, errorCode));
                break;
        }
    }

    std::unique_ptr<BreakIterator> breakIterPrototype_;
};

// ---------------------------------------------
// LocalizedSegmenterBuilder
// ---------------------------------------------

template<typename T>
class U_COMMON_API_CLASS LocalizedSegmenterBuilder : public UObject {
public:
    ~LocalizedSegmenterBuilder()
    {}

    LocalizedSegmenterBuilder() :
            locale_(Locale::getRoot()),
            segmentationType_(SegmentationType::UNKNOWN),
            errorCode_(U_ZERO_ERROR) {
    }

    LocalizedSegmenterBuilder& setLocale(Locale locale) {
        locale_ = locale;

        return *this;
    }

    LocalizedSegmenterBuilder& setSegmentationType(SegmentationType segmentationType) {
        segmentationType_ = segmentationType;

        return *this;
    }

    LocalizedSegmenter<T> build(UErrorCode& errorCode) {
        if (U_FAILURE(errorCode)) {
            return makeEmptySegmenter();
        }
        if (U_FAILURE(errorCode_)) {
            errorCode = errorCode_;
            return makeEmptySegmenter();
        }
        if (segmentationType_ == SegmentationType::UNKNOWN) {
            errorCode = U_ILLEGAL_ARGUMENT_ERROR;
            return makeEmptySegmenter();
        }

        LocalizedSegmenter<T> segmenter(locale_, segmentationType_, errorCode_);

        if (U_FAILURE(errorCode_)) {
            errorCode = errorCode_;
            return makeEmptySegmenter();
        }

        return segmenter;
    }

private:
    Locale locale_;

    SegmentationType segmentationType_;

    LocalizedSegmenter<T> makeEmptySegmenter() {
        icu::segmenter::LocalizedSegmenter<T> empty;
        return empty;
    }

    UErrorCode errorCode_;
};


}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif  // __SEGEMENTER_LOCALIZED_H__
