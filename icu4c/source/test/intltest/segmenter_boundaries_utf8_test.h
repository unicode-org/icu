// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: https://www.unicode.org/copyright.html

#ifndef SEGMENTER_BOUNDARIES_UTF8_TEST
#define SEGMENTER_BOUNDARIES_UTF8_TEST

#include "intltest.h"

/**
 * Boundaries test
 */
class BoundariesUtf8Test: public IntlTest {
public:
    BoundariesUtf8Test();
    virtual ~BoundariesUtf8Test();

    void runIndexedTest( int32_t index, UBool exec, const char* &name, char* par = nullptr ) override;

    void testHelloWorld();

    // void testEmptyRules();

    void testMoveConstructor();

    void testMoveAssignment();

    // void testSegmentAt();

    // void testSegments();

    // void testSubstr();

    void testIsBoundary();

private:
    // Test parameters, from the test framework and test invocation.
    const char* fTestParams;

};

#endif