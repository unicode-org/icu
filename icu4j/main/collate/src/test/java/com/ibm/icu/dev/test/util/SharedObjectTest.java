// © 2026 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html
package com.ibm.icu.dev.test.util;

import com.ibm.icu.dev.test.TestFmwk;
import com.ibm.icu.impl.coll.SharedObject;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.junit.runners.JUnit4;

@RunWith(JUnit4.class)
public class SharedObjectTest extends TestFmwk {
    static class MySharedObject extends SharedObject {
        private int value;

        MySharedObject(int value) {
            this.value = value;
        }

        void setValue(int value) {
            this.value = value;
        }

        int getValue() {
            return value;
        }
    }

    @Test
    public void testClone() {
        MySharedObject so = new MySharedObject(0);
        SharedObject.Reference<MySharedObject> ref1 = new SharedObject.Reference<>(so);
        SharedObject.Reference<MySharedObject> ref2 = ref1.clone();
        assertEquals(
                "Cloned reference should refer the same SharedObject",
                ref1.readOnly(),
                ref2.readOnly());
    }

    @Test
    public void testCopyOnWriteSingleReferrer() {
        MySharedObject so = new MySharedObject(0);
        SharedObject.Reference<MySharedObject> ref = new SharedObject.Reference<>(so);
        assertEquals("Reference count should be 1", 1, so.getRefCount());
        assertEquals("Referent object's value should be 0", 0, ref.readOnly().getValue());
        // copyOnWrite() reuses the original object if there is only one referrer.
        MySharedObject copy = ref.copyOnWrite();
        copy.setValue(1);
        assertEquals("Reference count should be still 1", 1, so.getRefCount());
        assertEquals("Original object value should be changed to 1", 1, so.getValue());
    }

    @Test
    public void testCopyOnWriteMultipleReferrer() {
        MySharedObject so = new MySharedObject(0);
        // First referrer
        SharedObject.Reference<MySharedObject> ref1 = new SharedObject.Reference<>(so);
        assertEquals("Referent object's value should be 0 (ref1)", 0, ref1.readOnly().getValue());
        // Second referrer
        SharedObject.Reference<MySharedObject> ref2 = new SharedObject.Reference<>(so);
        assertEquals("Referent object's value should be 0 (ref2)", 0, ref2.readOnly().getValue());

        assertEquals("Reference count should be 2", 2, so.getRefCount());

        // copyOnWrite() creates a new shared object if there are multiple referrers
        MySharedObject copy = ref1.copyOnWrite();
        copy.setValue(1);

        assertEquals(
                "Reference count of original object should be changed to 1", 1, so.getRefCount());
        assertEquals("Reference count of copy should be 1", 1, copy.getRefCount());

        assertEquals("Shared object's value should be updated to 1", 1, copy.getValue());
        assertEquals(
                "Shared object referenced by ref1 should be updated to 1",
                1,
                ref1.readOnly().getValue());
        assertEquals("Original object value should be stil 0", 0, so.getValue());
    }

    @Test
    public void testReferenceWithGC() {
        MySharedObject so = new MySharedObject(0);
        // Create 2 referrers
        SharedObject.Reference<MySharedObject> ref1 = new SharedObject.Reference<>(so);
        SharedObject.Reference<MySharedObject> ref2 = new SharedObject.Reference<>(so);
        // At this point, there are 2 referrers
        assertEquals("Reference count should be 2", 2, so.getRefCount());
        assertEquals("Reference count should be 2 (ref1)", 2, ref1.readOnly().getRefCount());
        assertEquals("Reference count should be 2 (ref2)", 2, ref2.readOnly().getRefCount());

        // Dereference ref2, so it is GC ready
        ref2 = null;
        // Force GC
        System.gc();

        // Reference count should be down to 1
        assertTrue("Reference count should be down to 1", checkRefCountWithRetries(so, 1, 500, 20));
        assertEquals("ref1 should be still referencing so", so, ref1.readOnly());

        // Dereference ref1
        ref1 = null;
        // Force GC
        System.gc();

        // Reference count should be down to 0
        assertTrue("Reference count should be down to 0", checkRefCountWithRetries(so, 0, 500, 20));
    }

    private boolean checkRefCountWithRetries(
            SharedObject so, int targetCount, long intervalMs, int maxRetry) {
        for (int i = 0; i < maxRetry; i++) {
            try {
                Thread.sleep(intervalMs);
            } catch (InterruptedException e) {
                logWarn("Interrupted while waiting for reference count is changed");
                return false;
            }
            int refCount = so.getRefCount();
            if (refCount == targetCount) {
                return true;
            } else {
                logWarn("Reference count is still " + refCount);
            }
        }
        return false;
    }
}
