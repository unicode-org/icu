// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#include "unicode/utypes.h"
#if !UCONFIG_NO_BREAK_ITERATION

#include "segmenter_segment_iter_utf8_test.h"

#include "unicode/segmenter.h"
#include "unicode/segmenter_localized.h"
#include "unicode/segmenter_segment_iter.h"

#include <string_view>

//---------------------------------------------
//
// runIndexedTest
//
//---------------------------------------------

void SegmentIterUtf8Test::runIndexedTest( int32_t index, UBool exec, const char* &name, char* params )
{
    if (exec) logln("TestSuite SegmentIterUtf8Test: ");
    fTestParams = params;

    TESTCASE_AUTO_BEGIN;

    TESTCASE_AUTO(testSegments);
    TESTCASE_AUTO(testMultipleSegmentObjectsFromSegmenter);
    TESTCASE_AUTO(testRuleStatus);
    TESTCASE_AUTO(testSegmentsFromMiddleOfSegment);
    TESTCASE_AUTO(testSegmentsFromOnBoundary);
    TESTCASE_AUTO(testSegmentsBeforeMiddleOfSegment);
    TESTCASE_AUTO(testSegmentsBeforeOnBoundary);
    TESTCASE_AUTO(testPreIncrementOp);
    TESTCASE_AUTO(testPreIncrementOpModifiesOriginal);
    TESTCASE_AUTO(testPostIncrementOp);
    TESTCASE_AUTO(testPostIncrementOpCopiesOriginal);
    TESTCASE_AUTO(testPreDecrementOp);
    TESTCASE_AUTO(testPreDecrementOpModifiesOriginal);
    TESTCASE_AUTO(testPostDecrementOp);
    TESTCASE_AUTO(testPostDecrementOpCopiesOriginal);
    TESTCASE_AUTO(testFind);

    TESTCASE_AUTO_END;
}

//--------------------------------------------------------------------------------------
//
//    SegmentIterUtf8Test    constructor and destructor
//
//--------------------------------------------------------------------------------------

SegmentIterUtf8Test::SegmentIterUtf8Test() {
}

SegmentIterUtf8Test::~SegmentIterUtf8Test() {
}

//---------------------------------------------
//
//     Tests
//
//---------------------------------------------

void SegmentIterUtf8Test::testSegments() {
    IcuTestErrorCode errorCode(*this, "testSegments");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);

    std::vector<icu::segmenter::Segment<std::string_view>> segmentVec;
    for (auto segmentIter = segments1->begin(); segmentIter != segments1->end(); ++segmentIter) {
        segmentVec.push_back(*segmentIter);
    }
    assertEquals("first segment start", 0, segmentVec[0].getStart());
    assertEquals("first segment limit", 3, segmentVec[0].getLimit());
    assertEquals("second segment start", 3, segmentVec[1].getStart());
    assertEquals("second segment limit", 4, segmentVec[1].getLimit());
}

void SegmentIterUtf8Test::testMultipleSegmentObjectsFromSegmenter() {
    IcuTestErrorCode errorCode(*this, "testMultipleSegmentObjectsFromSegmenter");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";
    std::string_view source2 = "Sphinx of black quartz, judge my vow.";
    std::string_view source3 = "How vexingly quick daft zebras jump!";

    std::vector<std::string_view> exp1{
        "The",
        " ",
        "quick",
        " ",
        "brown",
        " ",
        "fox",
        " ",
        "jumped",
        " ",
        "over",
        " ",
        "the",
        " ",
        "lazy",
        " ",
        "dog",
        "."};
    std::vector<std::string_view> exp2{
        "Sphinx",
        " ",
        "of",
        " ",
        "black",
        " ",
        "quartz",
        ",",
        " ",
        "judge",
        " ",
        "my",
        " ",
        "vow",
        "."};
    std::vector<std::string_view> exp3{
        "How",
        " ",
        "vexingly",
        " ",
        "quick",
        " ",
        "daft",
        " ",
        "zebras",
        " ",
        "jump",
        "!"};

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    std::vector<std::string_view> segmentStrVec1;
    for (auto segmentIter = segments1->begin(); segmentIter != segments1->end(); ++segmentIter) {
        // TODO: replace with operator->
        segmentStrVec1.push_back((*segmentIter).getSubstr());
    }   
    assertTrue("segment strings from SegmentIterator 1", segmentStrVec1 == exp1);

    // Create new Segments for source2
    auto segments2 = enWordSegmenter.segment(source2, errorCode);
    std::vector<std::string_view> segmentStrVec2;
    for (auto segmentIter = segments2->begin(); segmentIter != segments2->end(); ++segmentIter) {
        // TODO: replace with operator->
        segmentStrVec2.push_back((*segmentIter).getSubstr());
    }   
    assertTrue("segment strings from SegmentIterator 2", segmentStrVec2 == exp2);

    // Check that Segments for source1 is unaffected
    segmentStrVec1.clear();
    for (auto segmentIter = segments1->begin(); segmentIter != segments1->end(); ++segmentIter) {
        // TODO: replace with operator->
        segmentStrVec1.push_back((*segmentIter).getSubstr());
    }   
    assertTrue("segment strings from SegmentIterator 1 unaffected after 2", segmentStrVec1 == exp1);

    // Create new Segments for source3
    auto segments3 = enWordSegmenter.segment(source3, errorCode);
    std::vector<std::string_view> segmentStrVec3;
    for (auto segmentIter = segments3->begin(); segmentIter != segments3->end(); ++segmentIter) {
        // TODO: replace with operator->
        segmentStrVec3.push_back((*segmentIter).getSubstr());
    }
    assertTrue("segment strings from SegmentIterator 3", segmentStrVec3 == exp3);

    // Check that Segments for source1 is unaffected
    segmentStrVec1.clear();
    for (auto segmentIter = segments1->begin(); segmentIter != segments1->end(); ++segmentIter) {
        // TODO: replace with operator->
        segmentStrVec1.push_back((*segmentIter).getSubstr());
    }   
    assertTrue("segment strings from SegmentIterator unaffected after 3", segmentStrVec1 == exp1);

    // Check that Segments for source2 is unaffected
    segmentStrVec2.clear();
    for (auto segmentIter = segments2->begin(); segmentIter != segments2->end(); ++segmentIter) {
        // TODO: replace with operator->
        segmentStrVec2.push_back((*segmentIter).getSubstr());
    }   
    assertTrue("segment strings from SegmentIterator 2 unaffected after 3", segmentStrVec2 == exp2);
}

void SegmentIterUtf8Test::testRuleStatus() {
    IcuTestErrorCode errorCode(*this, "testRuleStatus");

    icu::segmenter::LocalizedSegmenter<std::string_view> frWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getFrench())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    std::string_view source = "Portez ce vieux whisky au juge blond qui fume.";
    auto segments = frWordSegmenter.segment(source, errorCode);

    // TODO: add overload to assertEquals to support string_view comparison

    assertEquals(
        "segmentAt(0)",
        std::string(segments->segmentAt(0, errorCode).getSource()).c_str(),
        "Portez");
    assertTrue(
            "segmentAt(0) is a word",
            segments->segmentAt(0, errorCode).getRuleStatus() > UBRK_WORD_NONE_LIMIT);
    assertEquals(
        "segmentAt(1)",
        std::string(segments->segmentAt(1, errorCode).getSource()).c_str(),
        "Portez");
    assertTrue(
            "segmentAt(1) is a word",
            segments->segmentAt(1, errorCode).getRuleStatus() > UBRK_WORD_NONE_LIMIT);
    assertEquals(
        "segmentAt(6)",
        std::string(segments->segmentAt(6, errorCode).getSource()).c_str(),
        " ");
    assertTrue(
            "segmentAt(6) is not a word",
            segments->segmentAt(6, errorCode).getRuleStatus() < UBRK_WORD_NONE_LIMIT);
    assertEquals(
        "segmentAt(16)",
        std::string(segments->segmentAt(16, errorCode).getSource()).c_str(),
        "whisky");
    assertTrue(
            "segmentAt(16) is a word",
            segments->segmentAt(16, errorCode).getRuleStatus() > UBRK_WORD_NONE_LIMIT);
    assertEquals(
        "segmentAt(21)",
        std::string(segments->segmentAt(21, errorCode).getSource()).c_str(),
        "whisky");
    assertTrue(
            "segmentAt(21) is a word",
            segments->segmentAt(21, errorCode).getRuleStatus() > UBRK_WORD_NONE_LIMIT);

    // words

    std::vector<std::string_view> words;
    for (auto segmentIter = segments->begin(); segmentIter != segments->end(); ++segmentIter) {
        // filter (keep) words where ruleStatus > UBRK_WORD_NONE_LIMIT
        // TODO: replace with operator->
        if ((*segmentIter).getRuleStatus() > UBRK_WORD_NONE_LIMIT) {
            words.push_back((*segmentIter).getSubstr());
        }
    }

    std::vector<std::string_view> expWords{"Portez", "ce", "vieux", "whisky", "au", "juge", "blond", "qui", "fume"};
    assertTrue( "segmented word strings", words == expWords);

    // non words

    std::vector<std::string_view> nonWords;
    for (auto segmentIter = segments->begin(); segmentIter != segments->end(); ++segmentIter) {
        // filter (keep) words where ruleStatus <= UBRK_WORD_NONE_LIMIT
        // TODO: replace with operator->
        if ((*segmentIter).getRuleStatus() <= UBRK_WORD_NONE_LIMIT) {
            nonWords.push_back((*segmentIter).getSubstr());
        }
    }

    std::vector<std::string_view> expNonWords{" ", " ", " ", " ", " ", " ", " ", " ", "."};
    assertTrue( "segmented non-word strings", nonWords == expNonWords);

    // words backward

    std::vector<std::string_view> wordsBackward;
    for (auto segmentIter = segments->end(); segmentIter != segments->begin(); ) {
        --segmentIter;
        // filter (keep) words where ruleStatus > UBRK_WORD_NONE_LIMIT
        // TODO: replace with operator->
        if ((*segmentIter).getRuleStatus() > UBRK_WORD_NONE_LIMIT) {
            wordsBackward.push_back((*segmentIter).getSubstr());
        }
    }

    std::vector<std::string_view> expWordsBackward{"fume", "qui", "blond", "juge", "au", "whisky", "vieux", "ce",
                                "Portez"};
    assertTrue( "segmented word strings backwards", wordsBackward == expWordsBackward);
}

void SegmentIterUtf8Test::testSegmentsFromMiddleOfSegment() {
    IcuTestErrorCode errorCode(*this, "testSegmentsFromMiddleOfSegment");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);

    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";
    int32_t startIdx = 1;

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    std::vector<icu::segmenter::Segment<std::string_view>> segmentVec1;
    for (auto segmentIter = segments1->segmentsFrom(startIdx); segmentIter != segments1->end(); ++segmentIter) {
        segmentVec1.push_back(*segmentIter);
    }

    assertEquals("first segment start", 0, segmentVec1[0].getStart());
    assertEquals("first segment limit", 3, segmentVec1[0].getLimit());
    assertEquals("second segment start", 3, segmentVec1[1].getStart());
    assertEquals("second segment limit", 4, segmentVec1[1].getLimit());
}

void SegmentIterUtf8Test::testSegmentsFromOnBoundary() {
    IcuTestErrorCode errorCode(*this, "testSegmentsFromOnBoundary");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";
    int32_t startIdx = 3;

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    std::vector<icu::segmenter::Segment<std::string_view>> segmentVec1;
    for (auto segmentIter = segments1->segmentsFrom(startIdx); segmentIter != segments1->end(); ++segmentIter) {
        segmentVec1.push_back(*segmentIter);
    }

    assertEquals("first segment start", 3, segmentVec1[0].getStart());
    assertEquals("first segment limit", 4, segmentVec1[0].getLimit());
    assertEquals("second segment start", 4, segmentVec1[1].getStart());
    assertEquals("second segment limit", 9, segmentVec1[1].getLimit());
}

void SegmentIterUtf8Test::testSegmentsBeforeMiddleOfSegment() {
    IcuTestErrorCode errorCode(*this, "testSegmentsBeforeMiddleOfSegment");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";
    int32_t startIdx = 8;

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    std::vector<icu::segmenter::Segment<std::string_view>> segmentVec1;
    for (auto segmentIter = segments1->segmentsFrom(startIdx); segmentIter != segments1->begin(); ) {
        --segmentIter;
        segmentVec1.push_back(*segmentIter);
    }

    assertEquals("first segment start", 4, segmentVec1[0].getStart());
    assertEquals("first segment limit", 9, segmentVec1[0].getLimit());
    assertEquals("second segment start", 3, segmentVec1[1].getStart());
    assertEquals("second segment limit", 4, segmentVec1[1].getLimit());
}

void SegmentIterUtf8Test::testSegmentsBeforeOnBoundary() {
    IcuTestErrorCode errorCode(*this, "testSegmentsBeforeOnBoundary");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";
    int32_t startIdx = 9;

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    std::vector<icu::segmenter::Segment<std::string_view>> segmentVec1;
    for (auto segmentIter = segments1->segmentsFrom(startIdx); segmentIter != segments1->begin(); ) {
        --segmentIter;
        segmentVec1.push_back(*segmentIter);
    }

    assertEquals("first segment start", 4, segmentVec1[0].getStart());
    assertEquals("first segment limit", 9, segmentVec1[0].getLimit());
    assertEquals("second segment start", 3, segmentVec1[1].getStart());
    assertEquals("second segment limit", 4, segmentVec1[1].getLimit());
}

void SegmentIterUtf8Test::testPreIncrementOp() {
    IcuTestErrorCode errorCode(*this, "testPreIncrementOp");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->begin();

    auto expInitialSubstr = "The";
    assertEquals(
        "segmentIter[0] * substr",
        expInitialSubstr,
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[0] -> substr", "The", segmentIter->getSubstr());
    ++segmentIter;  // pre-increment
    auto segment = *segmentIter;
    auto expSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expSubstr,
        std::string(segment.getSubstr()).c_str());
    ++segmentIter;
    assertEquals(
        "segmentIter[2] * substr",
        "quick",
        std::string((*segmentIter).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPreIncrementOpModifiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPreIncrementOpModifiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->begin();

    auto expInitialSubstr = "The";
    assertEquals(
        "segmentIter[0] * substr",
        expInitialSubstr,
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[0] -> substr", "The", segmentIter->getSubstr());
    auto incrementedSegmentIterCopy = ++segmentIter;  // pre-increment
    auto nextSegment = *segmentIter;
    auto expNextSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expNextSubstr,
        std::string(nextSegment.getSubstr()).c_str());
    assertEquals(
        "incrementedSegmentIterCopy[1] * substr",
        expNextSubstr,
        std::string((*incrementedSegmentIterCopy).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPostIncrementOp() {
    IcuTestErrorCode errorCode(*this, "testPostIncrementOp");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->begin();

    assertEquals(
        "segmentIter[0] * substr",
        "The",
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[0] -> substr", "The", segmentIter->getSubstr());
    segmentIter++;  // post-increment
    auto segment = *segmentIter;
    auto expSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expSubstr,
        std::string(segment.getSubstr()).c_str());
    segmentIter++;
    assertEquals(
        "segmentIter[2] * substr",
        "quick",
        std::string((*segmentIter).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPostIncrementOpCopiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPostIncrementOpCopiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->begin();

    auto expInitialSubstr = "The";
    assertEquals(
        "segmentIter[0] * substr",
        expInitialSubstr,
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[0] -> substr", "The", segmentIter->getSubstr());
    auto initialSegmentIterCopy = segmentIter++;  // post-increment
    auto nextSegment = *segmentIter;
    auto expNextSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expNextSubstr,
        std::string(nextSegment.getSubstr()).c_str());
    assertEquals(
        "initialSegmentIterCopy[0] * substr",
        expInitialSubstr,
        std::string((*initialSegmentIterCopy).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPreDecrementOp() {
    IcuTestErrorCode errorCode(*this, "testPreDecrementOp");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->segmentsFrom(4);

    auto expInitialSubstr = "quick";
    assertEquals(
        "segmentIter[2] * substr",
        expInitialSubstr,
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[2] -> substr", expInitialSubstr, segmentIter->getSubstr());
    --segmentIter;  // pre-decrement
    auto segment = *segmentIter;
    auto expSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expSubstr,
        std::string(segment.getSubstr()).c_str());
    --segmentIter;
    assertEquals(
        "segmentIter[0] * substr",
        "The",
        std::string((*segmentIter).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPreDecrementOpModifiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPreDecrementOpModifiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->segmentsFrom(4);

    auto expInitialSubstr = "quick";
    assertEquals(
        "segmentIter[2] * substr",
        expInitialSubstr,
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[2] -> substr", expInitialSubstr, segmentIter->getSubstr());
    auto decrementedSegmentIterCopy = --segmentIter;  // pre-decrement
    auto prevSegment = *segmentIter;
    auto expPrevSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expPrevSubstr,
        std::string(prevSegment.getSubstr()).c_str());
    assertEquals(
        "decrementedSegmentIterCopy[1] * substr",
        expPrevSubstr,
        std::string((*decrementedSegmentIterCopy).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPostDecrementOp() {
    IcuTestErrorCode errorCode(*this, "testPostDecrementOp");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->segmentsFrom(4);

    assertEquals(
        "segmentIter[2] * substr",
        "quick",
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[2] -> substr", expInitialSubstr, segmentIter->getSubstr());
    segmentIter--;  // post-decrement
    auto segment = *segmentIter;
    auto expSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expSubstr,
        std::string(segment.getSubstr()).c_str());
    segmentIter--;
    assertEquals(
        "segmentIter[0] * substr",
        "The",
        std::string((*segmentIter).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testPostDecrementOpCopiesOriginal() {
    IcuTestErrorCode errorCode(*this, "testPostDecrementOpCopiesOriginal");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);
    auto segmentIter = segments1->segmentsFrom(4);

    auto expInitialSubstr = "quick";
    assertEquals(
        "segmentIter[2] * substr",
        expInitialSubstr,
        std::string((*segmentIter).getSubstr()).c_str());
    // TODO: replace with operator->
    // assertEquals("segmentIter[2] -> substr", expInitialSubstr, segmentIter->getSubstr());
    auto initialSegmentIterCopy = segmentIter--;  // post-decrement
    auto prevSegment = *segmentIter;
    auto expPrevSubstr = " ";
    assertEquals(
        "segmentIter[1] * substr",
        expPrevSubstr,
        std::string(prevSegment.getSubstr()).c_str());
    assertEquals(
        "initialSegmentIterCopy[2] * substr",
        expInitialSubstr,
        std::string((*initialSegmentIterCopy).getSubstr()).c_str());
}

void SegmentIterUtf8Test::testFind() {
    IcuTestErrorCode errorCode(*this, "testFind");

    icu::segmenter::LocalizedSegmenter<std::string_view> enWordSegmenter =
        icu::segmenter::LocalizedSegmenterBuilder<std::string_view>()
            .setLocale(Locale::getEnglish())
            .setSegmentationType(icu::segmenter::SegmentationType::WORD)
            .build(errorCode);
    
    std::string_view source1 = "The quick brown fox jumped over the lazy dog.";

    // Create new Segments for source1
    auto segments1 = enWordSegmenter.segment(source1, errorCode);

    assertTrue("Segments::find(-1)", *segments1->end() == *segments1->find(-1));
    assertTrue("Segments::find(size+1)", *segments1->end() == *segments1->find(source1.size() + 1));
}

#endif /* #if !UCONFIG_NO_BREAK_ITERATION */