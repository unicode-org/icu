// © 2016 and later: Unicode, Inc. and others.
// License & terms of use: http://www.unicode.org/copyright.html
/*
 *******************************************************************************
 * Copyright (C) 2013-2014, International Business Machines
 * Corporation and others.  All Rights Reserved.
 *******************************************************************************
 * SharedObject.java, ported from sharedobject.h/.cpp
 *
 * C++ version created on: 2013dec19
 * created by: Markus W. Scherer
 */

package com.ibm.icu.impl.coll;

import com.ibm.icu.util.ICUCloneNotSupportedException;
import java.lang.ref.PhantomReference;
import java.lang.ref.ReferenceQueue;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * Base class for shared, reference-counted, auto-deleted objects. Java subclasses are mutable and
 * must implement clone().
 *
 * <p>In C++, the SharedObject base class is used for both memory and ownership management. In Java,
 * memory management (deletion after last reference is gone) is up to the garbage collector, but the
 * reference counter is still used to see whether the referent is the sole owner.
 *
 * <p>Usage:
 *
 * <pre>
 * class S extends SharedObject {
 *     public clone() { ... }
 * }
 *
 * // Either use the nest class Reference (which costs an extra allocation),
 * // or duplicate its code in the class that uses S
 * // (which duplicates code and is more error-prone).
 * class U {
 *     // For read-only access, use s.readOnly().
 *     // For writable access, use S ownedS = s.copyOnWrite();
 *     private SharedObject.Reference&lt;S&gt; s;
 *     // Returns a writable version of s.
 *     // If there is exactly one owner, then s itself is returned.
 *     // If there are multiple owners, then s is replaced with a clone,
 *     // and that is returned.
 *     private S getOwnedS() {
 *         return s.copyOnWrite();
 *     }
 *     public U clone() {
 *         ...
 *         c.s = s.clone();
 *         ...
 *     }
 * }
 * </pre>
 */
public class SharedObject implements Cloneable {
    /** Similar to a smart pointer, basically a port of the static methods of C++ SharedObject. */
    public static final class Reference<T extends SharedObject> implements Cloneable {
        private T ref;
        // PhantomReference of this object. SharedObject class tracks which Reference object
        // still have active reference by this PhantomReference.
        private java.lang.ref.Reference<Reference<? extends SharedObject>> pref;

        public Reference(T r) {
            ref = r;
            if (r != null) {
                pref = r.addRef(this);
            }
        }

        @SuppressWarnings("unchecked")
        @Override
        public Reference<T> clone() {
            Reference<T> c;
            try {
                c = (Reference<T>) super.clone();
            } catch (CloneNotSupportedException e) {
                // Should never happen.
                throw new ICUCloneNotSupportedException(e);
            }
            if (ref != null) {
                ref.addRef(c);
            }
            return c;
        }

        public T readOnly() {
            return ref;
        }

        /**
         * Returns a writable version of the reference. If there is exactly one owner, then the
         * reference itself is returned. If there are multiple owners, then the reference is
         * replaced with a clone, and that is returned.
         */
        public T copyOnWrite() {
            T r = ref;
            if (r.getRefCount() <= 1) {
                return r;
            }
            @SuppressWarnings("unchecked")
            T r2 = (T) r.clone();
            r.removeRef(pref);
            ref = r2;
            pref = r2.addRef(this);
            return r2;
        }
    }

    /** Initializes refCount to 0. */
    public SharedObject() {}

    /** Initializes refCount to 0. */
    @Override
    public SharedObject clone() {
        SharedObject c;
        try {
            c = (SharedObject) super.clone();
        } catch (CloneNotSupportedException e) {
            // Should never happen.
            throw new ICUCloneNotSupportedException(e);
        }
        c.queue = new ReferenceQueue<>();
        c.prefList = Collections.synchronizedList(new ArrayList<>());
        return c;
    }

    /** Increments the number of references to this object. Thread-safe. */
    public final java.lang.ref.Reference<Reference<? extends SharedObject>> addRef(
            Reference<? extends SharedObject> referrer) {
        processRefQueue();
        PhantomReference<Reference<? extends SharedObject>> pref =
                new PhantomReference<>(referrer, queue);
        prefList.add(pref);
        return pref;
    }

    /**
     * Decrements the number of references to this object, and auto-deletes "this" if the number
     * becomes 0. Thread-safe.
     */
    public final void removeRef(java.lang.ref.Reference<Reference<? extends SharedObject>> pref) {
        processRefQueue();
        prefList.remove(pref);
    }

    /** Returns the reference counter. Uses a memory barrier. */
    public final int getRefCount() {
        processRefQueue();
        return prefList.size();
    }

    /* Check PhantomReference of SharedObject.Reference queued as GC ready */
    private void processRefQueue() {
        java.lang.ref.Reference<? extends Reference<? extends SharedObject>> pref;
        List<java.lang.ref.Reference<? extends Reference<? extends SharedObject>>> removeList =
                new ArrayList<>();
        while ((pref = queue.poll()) != null) {
            removeList.add(pref);
        }
        if (!removeList.isEmpty()) {
            prefList.removeAll(removeList);
        }
    }

    // ReferenceQueue queuing PhantomReference created for SharedObject.Ref object.
    // When a SharedObject.Ref object is ready for garbage collection, the linked
    // PhantomReference object is added to this queue.
    private ReferenceQueue<Reference<? extends SharedObject>> queue = new ReferenceQueue<>();

    // A list of Reference (PhantomReference) objects linked to SharedObject.Ref objects.
    // When a new SharedObject.Ref object is created, or an existing SharedObject.Ref
    // is modified to refer this SharedObject, a PhantomReference linked to the SharedObject
    // is added to this list.
    private List<java.lang.ref.Reference<? extends Reference<? extends SharedObject>>> prefList =
            Collections.synchronizedList(new ArrayList<>());
}
