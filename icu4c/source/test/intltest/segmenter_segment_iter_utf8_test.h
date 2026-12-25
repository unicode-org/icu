// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#ifndef SEGMENTER_SEGMENT_ITER_UTF8_TEST
#define SEGMENTER_SEGMENT_ITER_UTF8_TEST

#include "intltest.h"
#include "unicode/segmenter_segment_iter.h"

/**
 * Segments test
 */
class SegmentIterUtf8Test: public IntlTest {
public:
    SegmentIterUtf8Test();
    virtual ~SegmentIterUtf8Test();

    void runIndexedTest( int32_t index, UBool exec, const char* &name, char* par = nullptr ) override;

    void testSegments();
    void testMultipleSegmentObjectsFromSegmenter();
    void testRuleStatus();
    void testSegmentsFromMiddleOfSegment();
    void testSegmentsFromOnBoundary();
    void testSegmentsBeforeMiddleOfSegment();
    void testSegmentsBeforeOnBoundary();
    void testPreIncrementOp();
    void testPreIncrementOpModifiesOriginal();
    void testPostIncrementOp();
    void testPostIncrementOpCopiesOriginal();
    void testPreDecrementOp();
    void testPreDecrementOpModifiesOriginal();
    void testPostDecrementOp();
    void testPostDecrementOpCopiesOriginal();
    void testFind();

private:
    // Test parameters, from the test framework and test invocation.
    const char* fTestParams;

    // template<typename T>
    // void zigzag(icu::segmenter::SegmentIterator<T> & iter, const icu::segmenter::SegmentIterator<T> & begin, const icu::segmenter::SegmentIterator<T> & end) {
    //     zigzag(iter, begin, end, "**+*+--*PPp++*p--+P+pP-*-*");
    // }

    // template<typename T>
    // // TODO: create systematic tests that use this to extend test coverage
    // void zigzag(icu::segmenter::SegmentIterator<T> & iter, const icu::segmenter::SegmentIterator<T> & begin, const icu::segmenter::SegmentIterator<T> & end, const char* path) {
    //     // TODO: fill in. Can use utfiteratortest.cpp zigzag() to start from
    // }


};

#endif