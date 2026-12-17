// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#include "unicode/utypes.h"
#if !UCONFIG_NO_BREAK_ITERATION

#include "segmenter_boundaries_test.h"

#include "unicode/segmenter.h"
#include "unicode/segmenter_localized.h"
#include "unicode/segmenter_rulebased.h"

//---------------------------------------------
//
// runIndexedTest
//
//---------------------------------------------

void BoundariesTest::runIndexedTest( int32_t index, UBool exec, const char* &name, char* params )
{
    if (exec) logln("TestSuite BoundariesTest: ");
    fTestParams = params;

    TESTCASE_AUTO_BEGIN;

    TESTCASE_AUTO(testHelloWorld);
    TESTCASE_AUTO(testMoveConstructor);
    TESTCASE_AUTO(testMoveAssignment);

    TESTCASE_AUTO_END;
}

//--------------------------------------------------------------------------------------
//
//    BoundariesTest    constructor and destructor
//
//--------------------------------------------------------------------------------------

BoundariesTest::BoundariesTest() {
}

BoundariesTest::~BoundariesTest() {
}

//---------------------------------------------
//
//     Tests
//
//---------------------------------------------

void BoundariesTest::testHelloWorld() {
    IcuTestErrorCode errorCode(*this, "testHelloWorld");

    icu::segmenter::RuleBasedSegmenterBuilder<std::u16string_view> builder;
    builder.setRules(u"[A-Za-züä]+;");
    auto segmenter = builder.build(errorCode);

    errorCode.errIfFailureAndReset();

    auto boundaries = segmenter.boundaries(u"Kühlschränke kühlen Getränke", errorCode);

    errorCode.errIfFailureAndReset();

    assertTrue("Index 0 is boundary", boundaries->isBoundary(0));
}


void BoundariesTest::testMoveConstructor() {
    IcuTestErrorCode errorCode(*this, "testMoveConstructor");

    icu::segmenter::RuleBasedSegmenterBuilder<std::u16string_view> builder;
    builder.setRules(u"[A-Za-züä]+;");
    auto segmenter1 = builder.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto boundaries1 = segmenter1.boundaries(u"Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries1->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries1->isBoundary(1));
    assertFalse("Index 2  is not a boundary", boundaries1->isBoundary(2));
    assertTrue( "Index 12 is a boundary",     boundaries1->isBoundary(12));

    auto segmenter2(std::move(segmenter1));

    auto boundaries2 = segmenter2.boundaries(u"Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries2->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries2->isBoundary(1));
    assertFalse("Index 2  is not a boundary", boundaries2->isBoundary(2));
    assertTrue( "Index 12 is a boundary",     boundaries2->isBoundary(12));
}

void BoundariesTest::testMoveAssignment() {
    IcuTestErrorCode errorCode(*this, "testMoveAssignment");

    icu::segmenter::RuleBasedSegmenterBuilder<std::u16string_view> builder1;
    builder1.setRules(u"[A-Za-züä]+;");
    auto segmenter1 = builder1.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto boundaries1 = segmenter1.boundaries(u"Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries1->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries1->isBoundary(1));
    assertFalse("Index 2  is not a boundary", boundaries1->isBoundary(2));
    assertTrue( "Index 12 is a boundary",     boundaries1->isBoundary(12));

    icu::segmenter::RuleBasedSegmenterBuilder<std::u16string_view> builder2;
    builder2.setRules(u"[a-z]+;");
    auto segmenter2 = builder2.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto boundaries2 = segmenter2.boundaries(u"Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue("Index 0  is a boundary", boundaries2->isBoundary(0));
    assertTrue("Index 1  is a boundary", boundaries2->isBoundary(1));
    assertTrue("Index 2  is a boundary", boundaries2->isBoundary(2));
    assertTrue("Index 12 is a boundary", boundaries2->isBoundary(12));

    segmenter2 = std::move(segmenter1);
    boundaries2 = segmenter2.boundaries(u"Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    assertTrue( "Index 0  is a boundary",     boundaries2->isBoundary(0));
    assertFalse("Index 1  is not a boundary", boundaries2->isBoundary(1));
    assertFalse("Index 2  is not a boundary", boundaries2->isBoundary(2));
    assertTrue( "Index 12 is a boundary",     boundaries2->isBoundary(12));
}

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */