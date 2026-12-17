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
// Segment - std::u16string_view specialization
//---------------------------------------------

template<>
inline Segment<std::u16string_view>::Segment() :
        start_(BreakIterator::DONE),
        limit_(BreakIterator::DONE),
        ruleStatus_(-1),
        source_(u"") {
}


//---------------------------------------------
// Segment - std::string_view specialization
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

template<typename T>
class Segments {
public:
    ~Segments() = default;

    Segments() = default;

    Segments(const BreakIterator & breakIter, T source, UErrorCode & errorCode) :
            source_(source) {
        breakIterPrototype_ = std::unique_ptr<BreakIterator>(breakIter.clone());
        setSourceStringInBreakIter(breakIterPrototype_, source_, errorCode);
    }

    Segment<T> segmentAt(int32_t i, UErrorCode &errorCode) {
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

    SegmentIterator<T> segmentsFrom(int32_t i) {
        auto breakIter = std::unique_ptr<BreakIterator>(breakIterPrototype_->clone());
        SegmentIterator<T> segIter(std::move(breakIter), i, source_);

        return segIter;
    }

    SegmentIterator<T> begin() {
        return segmentsFrom(0);
    }

    SegmentIterator<T> end() {
        return segmentsFrom(this->source_.length());
    }

private:

    // extracted the string-specific functionality into a single method so that
    // template specialization can happen on this one single method
    // per string type / code unit length rather than potentially having to
    // write the full class's worth of methods for each string type / code unit
    // despite a lot of duplicate code
    void setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, T source, UErrorCode & errorCode);

    T source_;
    std::unique_ptr<BreakIterator> breakIterPrototype_;
};


//---------------------------------------------
// Segments - std::u16string_view specialization
//---------------------------------------------

template<>
inline void Segments<std::u16string_view>::setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, std::u16string_view source, UErrorCode & /*errorCode*/) {
    UnicodeString tmpSource(UnicodeString::readOnlyAlias(source));
    breakIter->setText(tmpSource);
}

//---------------------------------------------
// Segments - std::string_view specialization
//---------------------------------------------

template<>
inline void Segments<std::string_view>::setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, std::string_view source, UErrorCode & errorCode) {
    if (! U_SUCCESS(errorCode)) {
        return;
    }

    icu::StringPiece sp(source);  // implicit from std::string_view

    UText ut = UTEXT_INITIALIZER;
    // StringPiece::data() may be nullptr when empty, while utext_openUTF8 requires non-null s.
    const char* data = sp.empty() ? "" : sp.data();
    utext_openUTF8(&ut, data, sp.size(), &errorCode);
    breakIter->setText(&ut, errorCode);
    utext_close(&ut);  // Safe: setText() shallow-clones ut; underlying sv buffer must stay alive
}

// ---------------------------------------------
// Boundaries
// ---------------------------------------------

template<typename T>
class Boundaries {
    public:
        ~Boundaries() = default;

        Boundaries() = default;

        Boundaries(const BreakIterator & breakIter, T source, UErrorCode & errorCode) :
                source_(source) {
            breakIterPrototype_ = std::unique_ptr<BreakIterator>(breakIter.clone());
            setSourceStringInBreakIter(breakIterPrototype_, source_, errorCode);
        }

        bool isBoundary(int32_t i) {
            std::unique_ptr<BreakIterator> breakIter(breakIterPrototype_->clone());
            return breakIter->isBoundary(i);
        }

    private:

        // extracted the string-specific functionality into a single method so that
        // template specialization can happen on this one single method
        // per string type / code unit length rather than potentially having to
        // write the full class's worth of methods for each string type / code unit
        // despite a lot of duplicate code
        void setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, T source, UErrorCode & errorCode);

        T source_;
        std::unique_ptr<BreakIterator> breakIterPrototype_;
};


//---------------------------------------------
// Boundaries - std::u16string_view specialization
//---------------------------------------------

template<>
inline void Boundaries<std::u16string_view>::setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, std::u16string_view source, UErrorCode & /*errorCode*/) {
    UnicodeString tmpSource(UnicodeString::readOnlyAlias(source));
    breakIter->setText(tmpSource);
}

//---------------------------------------------
// Boundaries - std::string_view specialization
//---------------------------------------------

template<>
inline void Boundaries<std::string_view>::setSourceStringInBreakIter(std::unique_ptr<BreakIterator> & breakIter, std::string_view source, UErrorCode & errorCode) {
    if (! U_SUCCESS(errorCode)) {
        return;
    }

    icu::StringPiece sp(source);  // implicit from std::string_view

    UText ut = UTEXT_INITIALIZER;
    // StringPiece::data() may be nullptr when empty, while utext_openUTF8 requires non-null s.
    const char* data = sp.empty() ? "" : sp.data();
    utext_openUTF8(&ut, data, sp.size(), &errorCode);
    breakIter->setText(&ut, errorCode);
    utext_close(&ut);  // Safe: setText() shallow-clones ut; underlying sv buffer must stay alive
}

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

    virtual std::unique_ptr<Boundaries<T>> boundaries(T s, UErrorCode &errorCode);
protected:
    Segmenter() {}
    
    ~Segmenter() {}
};

}  // namespace segmenter

U_NAMESPACE_END

#endif // U_HIDE_DRAFT_API

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */

#endif /* U_SHOW_CPLUSPLUS_API */

#endif // __SEGMENTER_H__