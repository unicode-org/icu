// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#ifndef SEGMENTER_SEGMENTS_UTF8_TEST
#define SEGMENTER_SEGMENTS_UTF8_TEST

#include "intltest.h"

/**
 * Segments test
 */
class SegmentsUtf8Test: public IntlTest {
public:
    SegmentsUtf8Test();
    virtual ~SegmentsUtf8Test();

    void runIndexedTest( int32_t index, UBool exec, const char* &name, char* par = nullptr ) override;

    void testHelloWorld();

    void testEmptyRules();

    void testMoveConstructor();

    void testMoveAssignment();

    void testSegmentAt();

    void testSegments();

    void testSubstr();

private:
    // Test parameters, from the test framework and test invocation.
    const char* fTestParams;

};

#endif