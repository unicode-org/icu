// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#include "unicode/utypes.h"
#if !UCONFIG_NO_BREAK_ITERATION

#include "segmenter_boundaries_utf8_test.h"

#include "unicode/segmenter.h"
#include "unicode/segmenter_localized.h"
#include "unicode/segmenter_rulebased.h"
#include "unicode/segmenter_segment_iter.h"

//---------------------------------------------
//
// runIndexedTest
//
//---------------------------------------------

void BoundariesUtf8Test::runIndexedTest( int32_t index, UBool exec, const char* &name, char* params )
{
    if (exec) logln("TestSuite BoundariesUtf8Test: ");
    fTestParams = params;

    TESTCASE_AUTO_BEGIN;

    TESTCASE_AUTO(testHelloWorld);
    TESTCASE_AUTO(testMoveConstructor);
    TESTCASE_AUTO(testMoveAssignment);
    TESTCASE_AUTO(testIsBoundary);

    TESTCASE_AUTO_END;
}

//--------------------------------------------------------------------------------------
//
//    BoundariesUtf8Test    constructor and destructor
//
//--------------------------------------------------------------------------------------

BoundariesUtf8Test::BoundariesUtf8Test() {
}

BoundariesUtf8Test::~BoundariesUtf8Test() {
}

//---------------------------------------------
//
//     Tests
//
//---------------------------------------------

void BoundariesUtf8Test::testHelloWorld() {
    IcuTestErrorCode errorCode(*this, "testHelloWorld");

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder;
    builder.setRules("[A-Za-züä]+;");
    auto segmenter = builder.build(errorCode);

    errorCode.errIfFailureAndReset();

    auto boundaries = segmenter.boundaries("Kühlschränke kühlen Getränke", errorCode);

    errorCode.errIfFailureAndReset();

    assertTrue("Index 0 is boundary", boundaries->isBoundary(0));
}


void BoundariesUtf8Test::testMoveConstructor() {
    IcuTestErrorCode errorCode(*this, "testMoveConstructor");

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder;
    builder.setRules("[A-Za-züä]+;");
    auto segmenter1 = builder.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto boundaries1 = segmenter1.boundaries("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries1->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries1->isBoundary(1));
    assertFalse("Index 3  is not a boundary", boundaries1->isBoundary(3));
    assertTrue( "Index 14 is a boundary",     boundaries1->isBoundary(14));

    auto segmenter2(std::move(segmenter1));

    auto boundaries2 = segmenter2.boundaries("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries2->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries2->isBoundary(1));
    assertFalse("Index 3  is not a boundary", boundaries2->isBoundary(3));
    assertTrue( "Index 14 is a boundary",     boundaries2->isBoundary(14));
}

void BoundariesUtf8Test::testMoveAssignment() {
    IcuTestErrorCode errorCode(*this, "testMoveAssignment");

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder1;
    builder1.setRules("[A-Za-züä]+;");
    auto segmenter1 = builder1.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto boundaries1 = segmenter1.boundaries("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries1->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries1->isBoundary(1));
    assertFalse("Index 3  is not a boundary", boundaries1->isBoundary(3));
    assertTrue( "Index 14 is a boundary",     boundaries1->isBoundary(14));

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder2;
    builder2.setRules("[a-z]+;");
    auto segmenter2 = builder2.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto boundaries2 = segmenter2.boundaries("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue("Index 0  is a boundary", boundaries2->isBoundary(0));
    assertTrue("Index 1  is a boundary", boundaries2->isBoundary(1));
    assertTrue("Index 3  is a boundary", boundaries2->isBoundary(3));
    assertTrue("Index 14 is a boundary", boundaries2->isBoundary(14));

    segmenter2 = std::move(segmenter1);
    boundaries2 = segmenter2.boundaries("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries2->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries2->isBoundary(1));
    assertFalse("Index 3  is not a boundary", boundaries2->isBoundary(3));
    assertTrue( "Index 14 is a boundary",     boundaries2->isBoundary(14));
}

void BoundariesUtf8Test::testIsBoundary() {
    IcuTestErrorCode errorCode(*this, "testIsBoundary");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    errorCode.errIfFailureAndReset();

    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    errorCode.errIfFailureAndReset();

    // Create new Boundaries for source1
    auto boundaries1 = enWordSegmenter.boundaries(source1, errorCode);
    errorCode.errIfFailureAndReset();

    // Make space for n+1 possible boundary positions for an input of length n
    size_t bitsetSize = static_cast<size_t>(source1.length() + 1);
    std::vector<bool> actBoundaries;
    actBoundaries.resize(bitsetSize, false);
    for (auto segmentIter = segments1->begin(); segmentIter != segments1->end(); ++segmentIter) {
        auto segment = *segmentIter;
        actBoundaries[segment.getStart()] = true;
        actBoundaries[segment.getLimit()] = true;
    }

    for (int32_t i = 0; i < static_cast<int32_t>(source1.length()) + 1; i++) {
        if (actBoundaries[i]) {
            UnicodeString desc("Detected ");
            desc.append(i);
            desc.append(" as boundary");
            assertTrue(desc, boundaries1->isBoundary(i));
        }
        else {
            UnicodeString desc("Detected ");
            desc.append(i);
            desc.append(" as not a boundary");
            assertFalse(desc, boundaries1->isBoundary(i));
        }
    }
}

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */