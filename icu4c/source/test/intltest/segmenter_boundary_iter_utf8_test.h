// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#ifndef SEGMENTER_BOUNDARY_ITER_UTF8_TEST
#define SEGMENTER_BOUNDARY_ITER_UTF8_TEST

#include "intltest.h"

/**
 * Segments test
 */
class BoundaryIterUtf8Test: public IntlTest {
public:
    BoundaryIterUtf8Test();
    virtual ~BoundaryIterUtf8Test();

    void runIndexedTest( int32_t index, UBool exec, const char* &name, char* par = nullptr ) override;

    void testBoundaries();
    void testBoundariesAfter();
    void testBoundariesBackFrom();
    void testPreIncrementOp();
    void testPreIncrementOpModifiesOriginal();
    void testPostIncrementOp();
    void testPostIncrementOpCopiesOriginal();
    void testPreDecrementOp();
    void testPreDecrementOpModifiesOriginal();
    void testPostDecrementOp();
    void testPostDecrementOpCopiesOriginal();
    void testUpperBound();
    void testLowerBound();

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