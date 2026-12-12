// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html

#ifndef __SEGEMENTER_RULEBASED_H__
#define __SEGEMENTER_RULEBASED_H__

/**
 * \file
 * \brief C++ API: Rule based Segmenter impl class.
 */

#include "unicode/utypes.h"

#if U_SHOW_CPLUSPLUS_API

#if !UCONFIG_NO_BREAK_ITERATION

#include "unicode/brkiter.h"
#include "unicode/parseerr.h"
#include "unicode/rbbi.h"
#include "unicode/segmenter.h"
#include "segmenter_segments_impl.h"

#ifndef U_HIDE_DRAFT_API

U_NAMESPACE_BEGIN

namespace segmenter {

template <typename T>
class U_COMMON_API_CLASS RuleBasedSegmenterBuilder;

// ---------------------------------------------

template <typename T>
class U_COMMON_API_CLASS RuleBasedSegmenter : public Segmenter<T> {

public:
    ~RuleBasedSegmenter() override {
            breakIterPrototype_ = nullptr;
    }

    RuleBasedSegmenter(RuleBasedSegmenter&& other) noexcept :
            breakIterPrototype_(std::move(other.breakIterPrototype_)) {
    }

    RuleBasedSegmenter& operator=(RuleBasedSegmenter&& other) noexcept {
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

private:
    friend class RuleBasedSegmenterBuilder<T>;

    RuleBasedSegmenter() :
            breakIterPrototype_(nullptr) {
    }

    // move constructor to allow builder to build from a configured BreakIterator instance
    RuleBasedSegmenter(std::unique_ptr<BreakIterator> && other) noexcept :
            breakIterPrototype_(std::move(other)) {
    }

    std::unique_ptr<BreakIterator> breakIterPrototype_;
};

// ---------------------------------------------

template <typename T>
class U_COMMON_API_CLASS RuleBasedSegmenterBuilder : public UObject {
public:
    RuleBasedSegmenterBuilder() :
            rules_(u""),
            errorCode_(U_ZERO_ERROR) {
    }

    ~RuleBasedSegmenterBuilder()
    {}

    RuleBasedSegmenterBuilder& setRules(T rules) {
        rules_ = rules;

        return *this;
    }

    RuleBasedSegmenter<T> build(UErrorCode& errorCode) {
        if (U_FAILURE(errorCode)) {
            return makeEmptySegmenter();
        }
        if (U_FAILURE(errorCode_)) {
            errorCode = errorCode_;
            return makeEmptySegmenter();
        }
        if (rules_.empty()) {
            errorCode = U_BRK_RULE_SYNTAX;
            return makeEmptySegmenter();
        }

        UParseError parseError;

        // UnicodeString rulesUniStr(rules_);
        // auto breakIter = std::make_unique<RuleBasedBreakIterator>(rulesUniStr, parseError, errorCode_);
        auto breakIter = createRBBIFromRulesStr(rules_, parseError, errorCode_);

        if (U_FAILURE(errorCode_)) {
            errorCode = errorCode_;
            return makeEmptySegmenter();
        }

        RuleBasedSegmenter<T> rbSegmenter(std::move(breakIter));

        return rbSegmenter;
    }

private:
    T rules_;

    RuleBasedSegmenter<T> makeEmptySegmenter() {
        icu::segmenter::RuleBasedSegmenter<T> empty;
        return empty;
    }

    // extracted the string-specific functionality into a single method so that
    // template specialization can happen on this one single method
    // per string type / code unit length rather than potentially having to
    // write the full class's worth of methods for each string type / code unit
    // despite a lot of duplicate code
    std::unique_ptr<icu::RuleBasedBreakIterator> createRBBIFromRulesStr(const T & rulesStr, UParseError parseError, UErrorCode & errorCode_);

    UErrorCode errorCode_;
};

//---------------------------------------------
//
// std::u16string_view specialization
//
//---------------------------------------------

template<>
inline RuleBasedSegmenterBuilder<std::u16string_view>::RuleBasedSegmenterBuilder() :
        rules_(u""),
        errorCode_(U_ZERO_ERROR) {
}

template<>
inline std::unique_ptr<icu::RuleBasedBreakIterator> RuleBasedSegmenterBuilder<std::u16string_view>::createRBBIFromRulesStr(const std::u16string_view & rulesStr, UParseError parseError, UErrorCode & errorCode_) {
    UnicodeString rulesUniStr(rules_);
    auto breakIter = std::make_unique<RuleBasedBreakIterator>(rulesUniStr, parseError, errorCode_);

    return breakIter;
}

//---------------------------------------------
//
// std::string_view specialization
//
//---------------------------------------------

template<>
inline RuleBasedSegmenterBuilder<std::string_view>::RuleBasedSegmenterBuilder() :
        rules_(""),
        errorCode_(U_ZERO_ERROR) {
}

template<>
inline std::unique_ptr<icu::RuleBasedBreakIterator> RuleBasedSegmenterBuilder<std::string_view>::createRBBIFromRulesStr(const std::string_view & rulesStr, UParseError parseError, UErrorCode & errorCode_) {
    UnicodeString rulesUniStr(UnicodeString::fromUTF8(rules_));
    auto breakIter = std::make_unique<RuleBasedBreakIterator>(rulesUniStr, parseError, errorCode_);

    return breakIter;
}


}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif  // __SEGEMENTER_RULEBASED_H__
