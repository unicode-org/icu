// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#include "unicode/utypes.h"
#if !UCONFIG_NO_BREAK_ITERATION

#include "segmenter_segments_utf8_test.h"

#include "unicode/segmenter.h"
#include "unicode/segmenter_localized.h"
#include "unicode/segmenter_rulebased.h"
#include "unicode/segmenter_segment_iter.h"

//---------------------------------------------
//
// runIndexedTest
//
//---------------------------------------------

void SegmentsUtf8Test::runIndexedTest( int32_t index, UBool exec, const char* &name, char* params )
{
    if (exec) logln("TestSuite SegmentsUtf8Test: ");
    fTestParams = params;

    TESTCASE_AUTO_BEGIN;

    TESTCASE_AUTO(testMoveConstructor);
    TESTCASE_AUTO(testMoveAssignment);
    TESTCASE_AUTO(testEmptyRules);
    TESTCASE_AUTO(testSegmentAt);
    TESTCASE_AUTO(testSegments);
    TESTCASE_AUTO(testSubstr);

    TESTCASE_AUTO_END;
}

//--------------------------------------------------------------------------------------
//
//    SegmentsUtf8Test    constructor and destructor
//
//--------------------------------------------------------------------------------------

SegmentsUtf8Test::SegmentsUtf8Test() {
}

SegmentsUtf8Test::~SegmentsUtf8Test() {
}

//---------------------------------------------
//
//     Tests
//
//---------------------------------------------

void SegmentsUtf8Test::testEmptyRules() {
    IcuTestErrorCode errorCode(*this, "testEmptyRules");

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder;
    icu::segmenter::RuleBasedSegmenter<std::string_view> rbSegmenter = builder.build(errorCode);

    assertEquals("RuleBasedSegmenter needs non-empty rules", U_BRK_RULE_SYNTAX, errorCode.reset());
}

void SegmentsUtf8Test::testMoveConstructor() {
    IcuTestErrorCode errorCode(*this, "testMoveConstructor");

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder;
    builder.setRules("[A-Za-züä]+;");
    auto segmenter1 = builder.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto segments1 = segmenter1.segment("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    auto segment1a = segments1->segmentAt(1, errorCode);
    errorCode.errIfFailureAndReset();
    auto segment1b = segments1->segmentAt(16, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("From segments1, segment at index 1, start index value", 0, segment1a.getStart());
    assertEquals("From segments1, segment at index 1, limit index value", 14, segment1a.getLimit());
    assertEquals("From segments1, segment at index 14, start index value", 15, segment1b.getStart());
    assertEquals("From segments1, segment at index 14, limit index value", 22, segment1b.getLimit());

    auto segmenter2(std::move(segmenter1));

    auto segments2 = segmenter2.segment("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    auto segment2a = segments2->segmentAt(1, errorCode);
    errorCode.errIfFailureAndReset();
    auto segment2b = segments2->segmentAt(16, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("From segments2, segment at index 1, start index value", 0, segment2a.getStart());
    assertEquals("From segments2, segment at index 1, limit index value", 14, segment2a.getLimit());
    assertEquals("From segments2, segment at index 14, start index value", 15, segment2b.getStart());
    assertEquals("From segments2, segment at index 14, limit index value", 22, segment2b.getLimit());
}

void SegmentsUtf8Test::testMoveAssignment() {
    IcuTestErrorCode errorCode(*this, "testMoveAssignment");

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder1;
    builder1.setRules("[A-Za-züä]+;");
    auto segmenter1 = builder1.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto segments1 = segmenter1.segment("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    auto segment1a = segments1->segmentAt(1, errorCode);
    errorCode.errIfFailureAndReset();
    auto segment1b = segments1->segmentAt(16, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("From segments1, segment at index 1, start index value", 0, segment1a.getStart());
    assertEquals("From segments1, segment at index 1, limit index value", 14, segment1a.getLimit());
    assertEquals("From segments1, segment at index 16, start index value", 15, segment1b.getStart());
    assertEquals("From segments1, segment at index 16, limit index value", 22, segment1b.getLimit());

    icu::segmenter::RuleBasedSegmenterBuilder<std::string_view> builder2;
    builder2.setRules("[a-z]+;");
    auto segmenter2 = builder2.build(errorCode);
    errorCode.errIfFailureAndReset();
    auto segments2 = segmenter2.segment("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    auto segment2a = segments2->segmentAt(1, errorCode);
    errorCode.errIfFailureAndReset();
    auto segment2b = segments2->segmentAt(16, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("From segments2, segment at index 1, start index value", 1, segment2a.getStart());
    assertEquals("From segments2, segment at index 1, limit index value", 3, segment2a.getLimit());
    assertEquals("From segments2, segment at index 16, start index value", 16, segment2b.getStart());
    assertEquals("From segments2, segment at index 16, limit index value", 18, segment2b.getLimit());

    segmenter2 = std::move(segmenter1);
    segments2 = segmenter2.segment("Kühlschränke kühlen Getränke", errorCode);
    errorCode.errIfFailureAndReset();
    auto segment2a2 = segments2->segmentAt(1, errorCode);
    errorCode.errIfFailureAndReset();
    auto segment2b2 = segments2->segmentAt(16, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("From segments2 after move, segment at index 1, start index value", 0, segment2a2.getStart());
    assertEquals("From segments2 after move, segment at index 1, limit index value", 14, segment2a2.getLimit());
    assertEquals("From segments2 after move, segment at index 16, start index value", 15, segment2b2.getStart());
    assertEquals("From segments2 after move, segment at index 16, limit index value", 22, segment2b2.getLimit());
}

// TODO: create tests for move {constructor, assignment} for LocalizedSegmenter, too

void SegmentsUtf8Test::testSegmentAt() {
    IcuTestErrorCode errorCode(*this, "testSegmentAt");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);

    icu::segmenter::Segment<std::string_view> firstSegment = segments1->segmentAt(0, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("first segment start", 0, firstSegment.getStart());
    assertEquals("first segment limit", 3, firstSegment.getLimit());

    icu::segmenter::Segment<std::string_view> secondSegment = segments1->segmentAt(3, errorCode);
    errorCode.errIfFailureAndReset();
    assertEquals("second segment start", 3, secondSegment.getStart());
    assertEquals("second segment limit", 4, secondSegment.getLimit());   
}

void SegmentsUtf8Test::testSegments() {
    IcuTestErrorCode errorCode(*this, "testSegments");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->begin();

    icu::segmenter::Segment<std::string_view> firstSegment = *segmentIter;
    assertEquals("first segment start", 0, firstSegment.getStart());
    assertEquals("first segment limit", 3, firstSegment.getLimit());

    ++segmentIter;

    icu::segmenter::Segment<std::string_view> secondSegment = *segmentIter;
    assertEquals("second segment start", 3, secondSegment.getStart());
    assertEquals("second segment limit", 4, secondSegment.getLimit());   
}

void SegmentsUtf8Test::testSubstr() {
    IcuTestErrorCode errorCode(*this, "testSubstr");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->begin();

    icu::segmenter::Segment<std::string_view> firstSegment = *segmentIter;
    // TODO: add overload to assertEquals to support string_view comparison
    assertEquals("first segment substr", "The", std::string(firstSegment.getSubstr()).c_str());

    ++segmentIter;

    icu::segmenter::Segment<std::string_view> secondSegment = *segmentIter;
    // TODO: add overload to assertEquals to support string_view comparison
    assertEquals("second segment substr", " ", std::string(secondSegment.getSubstr()).c_str());
}

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */