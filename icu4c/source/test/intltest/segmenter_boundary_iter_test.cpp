// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#include "unicode/utypes.h"
#if !UCONFIG_NO_BREAK_ITERATION

#include "segmenter_boundary_iter_test.h"

#include "unicode/segmenter.h"
#include "unicode/segmenter_localized.h"
#include "unicode/segmenter_boundary_iter.h"

#include <set>



#include <iostream>



//---------------------------------------------
//
// runIndexedTest
//
//---------------------------------------------

void BoundaryIterTest::runIndexedTest( int32_t index, UBool exec, const char* &name, char* params )
{
    if (exec) logln("TestSuite BoundaryIterTest: ");
    fTestParams = params;

    TESTCASE_AUTO_BEGIN;

    TESTCASE_AUTO(testBoundaries);
    TESTCASE_AUTO(testBoundariesAfter);
    TESTCASE_AUTO(testBoundariesBackFrom);
    TESTCASE_AUTO(testPreIncrementOp);
    TESTCASE_AUTO(testPreIncrementOpModifiesOriginal);
    TESTCASE_AUTO(testPostIncrementOp);
    TESTCASE_AUTO(testPostIncrementOpCopiesOriginal);
    TESTCASE_AUTO(testPreDecrementOp);
    TESTCASE_AUTO(testPreDecrementOpModifiesOriginal);
    TESTCASE_AUTO(testPostDecrementOp);
    TESTCASE_AUTO(testPostDecrementOpCopiesOriginal);
    TESTCASE_AUTO(testUpperBound);
    TESTCASE_AUTO(testLowerBound);

    TESTCASE_AUTO_END;
}

//--------------------------------------------------------------------------------------
//
//    BoundaryIterTest    constructor and destructor
//
//--------------------------------------------------------------------------------------

BoundaryIterTest::BoundaryIterTest() {
}

BoundaryIterTest::~BoundaryIterTest() {
}

//---------------------------------------------
//
//     Tests
//
//---------------------------------------------

void BoundaryIterTest::testBoundaries() {
    IcuTestErrorCode errorCode(*this, "testBoundaries");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    errorCode.errIfFailureAndReset();

    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Boundaries for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);

    errorCode.errIfFailureAndReset();

    std::vector<int32_t> act;
    for (auto boundaryIter = boundaries1->begin(); boundaryIter != boundaries1->end(); ++boundaryIter) {
        act.push_back(*boundaryIter);
    }
    std::vector<int32_t> exp = {0, 3, 4, 9, 10, 15, 16, 19, 20, 26, 27, 31, 32, 35, 36, 40, 41, 44, 45};

    assertTrue("Boundary positions are same", exp == act);
}

void BoundaryIterTest::testBoundariesAfter() {
    IcuTestErrorCode errorCode(*this, "testBoundariesAfter");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    errorCode.errIfFailureAndReset();

    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";
    const int32_t TAKE_LIMIT = 5;

    // Create new Boundaries for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);

    errorCode.errIfFailureAndReset();

    struct TestCase {
        std::string desc;
        int32_t startIdx;
        std::vector<int32_t> exp;
    } cases[] = {
        // description, start index, expected boundaries
        {"first " + std::to_string(TAKE_LIMIT) + " before beginning",                  -2,                                       {0, 3, 4, 9, 10}},
        {"first " + std::to_string(TAKE_LIMIT) + " in the middle of the third segment", 5,                                       {9, 10, 15, 16, 19}},
        {"first " + std::to_string(TAKE_LIMIT) + " on the limit of the third segment",  9,                                       {10, 15, 16, 19, 20}},
        {"first " + std::to_string(TAKE_LIMIT) + " at the end",                        static_cast<int32_t>(source1.size()),     {}},
        {"first " + std::to_string(TAKE_LIMIT) + " after the end",                     static_cast<int32_t>(source1.size() + 1), {}},
    };

    for (const auto& cas : cases) {
        std::vector<int32_t> act;
        int32_t count = 0;
        for (auto boundaryIter = boundaries1->upper_bound(cas.startIdx); boundaryIter != boundaries1->end() && count < TAKE_LIMIT; ++boundaryIter) {
            act.push_back(*boundaryIter);
            ++count;
        }

        assertTrue(cas.desc.c_str(), cas.exp == act);
    }
}

void BoundaryIterTest::testBoundariesBackFrom() {
    IcuTestErrorCode errorCode(*this, "testBoundariesBackFrom");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    errorCode.errIfFailureAndReset();

    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";
    const int32_t TAKE_LIMIT = 5;

    // Create new Boundaries for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);

    errorCode.errIfFailureAndReset();

    struct TestCase {
        std::string desc;
        int32_t startIdx;
        std::vector<int32_t> exp;
    } cases[] = {
        // description, start index, expected boundaries
        {"first " + std::to_string(TAKE_LIMIT) + " before beginning",                          -2,                                       {}},
        {"first " + std::to_string(TAKE_LIMIT) + " at the beginning",                           0,                                       {0}},
        {"first " + std::to_string(TAKE_LIMIT) + " from the start of the 2nd to last segment", 41,                                       {41, 40, 36, 35, 32}},
        {"first " + std::to_string(TAKE_LIMIT) + " in the middle of the 2nd to last segment",  42,                                       {41, 40, 36, 35, 32}},
        {"first " + std::to_string(TAKE_LIMIT) + " at the end",                                static_cast<int32_t>(source1.size()),     {45, 44, 41, 40, 36}},
        {"first " + std::to_string(TAKE_LIMIT) + " after the end",                             static_cast<int32_t>(source1.size() + 1), {45, 44, 41, 40, 36}},
    };

    for (const auto& cas : cases) {
        std::vector<int32_t> act;
        int32_t count = 0;
        for (auto boundaryIter = boundaries1->boundariesBackFrom(cas.startIdx); boundaryIter != boundaries1->end() && count < TAKE_LIMIT; --boundaryIter) {
            act.push_back(*boundaryIter);
            ++count;
        }

        assertTrue(cas.desc.c_str(), cas.exp == act);
    }
}

void BoundaryIterTest::testPreIncrementOp() {
    IcuTestErrorCode errorCode(*this, "testPreIncrementOp");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->begin();

    auto expInitial = 0;
    assertEquals("boundaryIter[0]", expInitial, (*boundaryIter));
    ++boundaryIter;  // pre-increment
    auto boundary = *boundaryIter;
    auto expBoundary = 3;
    assertEquals("boundaryIter[1]", expBoundary, boundary);
    ++boundaryIter;
    assertEquals("boundaryIter[2]", 4, (*boundaryIter));
}

void BoundaryIterTest::testPreIncrementOpModifiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPreIncrementOpModifiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->begin();

    auto expInitial = 0;
    assertEquals("boundaryIter[0]", expInitial, (*boundaryIter));
    auto incrementedboundaryIterCopy = ++boundaryIter;  // pre-increment
    auto nextSegment = *boundaryIter;
    auto expNextSubstr = 3;
    assertEquals("boundaryIter[1]", expNextSubstr, nextSegment);
    assertEquals("incrementedboundaryIterCopy[1]", expNextSubstr, (*incrementedboundaryIterCopy));
}

void BoundaryIterTest::testPostIncrementOp() {
    IcuTestErrorCode errorCode(*this, "testPostIncrementOp");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->begin();

    assertEquals("boundaryIter[0]", 0, (*boundaryIter));
    boundaryIter++;  // post-increment
    auto boundary = *boundaryIter;
    auto expBoundary = 3;
    assertEquals("boundaryIter[1]", expBoundary, boundary);
    boundaryIter++;
    assertEquals("boundaryIter[2]", 4, (*boundaryIter));
}

void BoundaryIterTest::testPostIncrementOpCopiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPostIncrementOpCopiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->begin();

    auto expInitial = 0;
    assertEquals("boundaryIter[0]", expInitial, (*boundaryIter));
    auto initialboundaryIterCopy = boundaryIter++;  // post-increment
    auto nextSegment = *boundaryIter;
    auto expNextSubstr = 3;
    assertEquals("boundaryIter[1]", expNextSubstr, nextSegment);
    assertEquals("initialboundaryIterCopy[0]", expInitial, (*initialboundaryIterCopy));
}

void BoundaryIterTest::testPreDecrementOp() {
    IcuTestErrorCode errorCode(*this, "testPreDecrementOp");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->upper_bound(3);

    auto expInitial = 4;
    assertEquals("boundaryIter[2]", expInitial, (*boundaryIter));
    --boundaryIter;  // pre-decrement
    auto boundary = *boundaryIter;
    auto expBoundary = 3;
    assertEquals("boundaryIter[1]", expBoundary, boundary);
    --boundaryIter;
    assertEquals("boundaryIter[0]", 0, (*boundaryIter));
}

void BoundaryIterTest::testPreDecrementOpModifiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPreDecrementOpModifiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->upper_bound(3);

    auto expInitial = 4;
    assertEquals("boundaryIter[2]", expInitial, (*boundaryIter));
    auto decrementedboundaryIterCopy = --boundaryIter;  // pre-decrement
    auto prevSegment = *boundaryIter;
    auto expPrevSubstr = 3;
    assertEquals("boundaryIter[1]", expPrevSubstr, prevSegment);
    assertEquals("decrementedboundaryIterCopy[1]", expPrevSubstr, (*decrementedboundaryIterCopy));
}

void BoundaryIterTest::testPostDecrementOp() {
    IcuTestErrorCode errorCode(*this, "testPostDecrementOp");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->upper_bound(3);

    assertEquals("boundaryIter[2]", 4, (*boundaryIter));
    boundaryIter--;  // post-decrement
    auto boundary = *boundaryIter;
    auto expBoundary = 3;
    assertEquals("boundaryIter[1]", expBoundary, boundary);
    boundaryIter--;
    assertEquals("boundaryIter[0]", 0, (*boundaryIter));
}

void BoundaryIterTest::testPostDecrementOpCopiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPostDecrementOpCopiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    auto boundaryIter = boundaries1->upper_bound(3);

    auto expInitial = 4;
    assertEquals("boundaryIter[2]", expInitial, (*boundaryIter));
    auto initialboundaryIterCopy = boundaryIter--;  // post-decrement
    auto prevSegment = *boundaryIter;
    auto expPrevSubstr = 3;
    assertEquals("boundaryIter[1]", expPrevSubstr, prevSegment);
    assertEquals("initialboundaryIterCopy[2]", expInitial, (*initialboundaryIterCopy));
}

void BoundaryIterTest::testUpperBound() {
    IcuTestErrorCode errorCode(*this, "testUpperBound");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);

    std::set<int32_t> exp = {0, 3, 4, 9, 10, 15, 16, 19, 20, 26, 27, 31, 32, 35, 36, 40, 41, 44, 45};

    int32_t start = (*exp.begin()) - 1;
    int32_t end = (*exp.rbegin()) - 1;  // don't want to compare *(Iterator::end())

    for (int32_t i = start; i <= end; i++) {
        std::string msg = "test Boundaries::upper_bound(" + std::to_string(i) + ")";
        assertEquals(msg.c_str(), *exp.upper_bound(i), *boundaries1->upper_bound(i));
    }
}

void BoundaryIterTest::testLowerBound() {
    IcuTestErrorCode errorCode(*this, "testLowerBound");

    icu::segmenter::LocalizedSegmenter<std::u16string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::u16string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::u16string_view source1 = u"The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);

    std::set<int32_t> exp = {0, 3, 4, 9, 10, 15, 16, 19, 20, 26, 27, 31, 32, 35, 36, 40, 41, 44, 45};

    int32_t start = (*exp.begin());
    int32_t end = (*exp.rbegin());

    for (int32_t i = start; i <= end; i++) {
        std::string msg = "test Boundaries::lower_bound(" + std::to_string(i) + ")";
        assertEquals(msg.c_str(), *exp.lower_bound(i), *boundaries1->lower_bound(i));
    }
}

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */