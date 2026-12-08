//VANESSA SALDANA CHAVEZ
//REDID: 133201299
//CS 210 - SECTION 1
//TEST FILE FOR PROGRAM 3 - 12/2/2026

#include <cassert>
#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "HashMap.h"
#include "TreeMap.h"

static void testEmptyMaps() {
    // Case 1: Empty HashMap
    HashMap<int> hm;
    assert(hm.size() == 0);
    assert(hm.empty());
    assert(!hm.get("missing").has_value());
    assert(!hm.contains("missing"));
    assert(hm.longestChain() == 0);
    assert(hm.bucketCount() >= 1);
    assert(hm.loadFactor() == 0.0);

    // Case 2: Empty TreeMap
    TreeMap<int, std::string> tm;
    assert(tm.size() == 0);
    assert(tm.empty());
    assert(!tm.get(42).has_value());
    assert(!tm.contains(42));
    assert(!tm.floorKey(42).has_value());
}

static void testReplaceValue() {
    //Case 1:HashMap value replacement (size must not increase)
    HashMap<int> hm;
    hm.put("alpha", 10);
    hm.put("beta", 20);
    assert(hm.size() == 2);
    assert(hm.get("alpha").value() == 10);

    hm.put("alpha", 99);
    assert(hm.size() == 2);
    assert(hm.get("alpha").value() == 99);
    assert(hm.get("beta").value() == 20);

    // Case 2: TreeMap value replacement (size must not increase)
    TreeMap<int, std::string> tm;
    tm.put(1, "one");
    tm.put(2, "two");
    assert(tm.size() == 2);
    assert(tm.get(1).value() == "one");

    tm.put(1, "ONE");
    assert(tm.size() == 2);
    assert(tm.get(1).value() == "ONE");
    assert(tm.get(2).value() == "two");
}

static void testRemoveMissingKey() {
    // Case 1: HashMap: remove on empty map, remove non-existent key, and double-remove
    HashMap<int> hm;
    assert(!hm.remove("ghost"));
    assert(hm.size() == 0);

    hm.put("key1", 100);
    hm.put("key2", 200);
    assert(!hm.remove("ghost"));
    assert(hm.size() == 2);

    assert(hm.remove("key1"));
    assert(hm.size() == 1);
    assert(!hm.get("key1").has_value());
    // Removing a second time returns false
    assert(!hm.remove("key1"));
    assert(hm.size() == 1);

    //Case 2: TreeMap: remove on empty map, remove non-existent key, and double-remove
    TreeMap<int, int> tm;
    assert(!tm.remove(10));
    assert(tm.size() == 0);

    tm.put(5, 50);
    tm.put(15, 150);
    assert(!tm.remove(10));
    assert(tm.size() == 2);

    assert(tm.remove(5));
    assert(tm.size() == 1);
    assert(!tm.get(5).has_value());
    // Removing a second time returns false
    assert(!tm.remove(5));
    assert(tm.size() == 1);
}

static void testHashMapManyResizes() {
    // Starts with tiny bucket (2) to force numerous resizes.
    HashMap<int> hm(2);
    const std::size_t initialBuckets = hm.bucketCount();
    const int count = 5000;

    for (int i = 0; i < count; ++i) {
        hm.put("key_" + std::to_string(i), i * 10);
    }

    assert(hm.size() == static_cast<std::size_t>(count));
    assert(hm.bucketCount() > initialBuckets * 16);
    assert(hm.loadFactor() <= 0.75);

    // Verify all keys survived every resize
    for (int i = 0; i < count; ++i) {
        std::optional<int> val = hm.get("key_" + std::to_string(i));
        assert(val.has_value());
        assert(val.value() == i * 10);
    }

    // Remove half the keys and verify remaining keys
    for (int i = 0; i < count; i += 2) {
        assert(hm.remove("key_" + std::to_string(i)));
    }
    assert(hm.size() == static_cast<std::size_t>(count / 2));

    for (int i = 0; i < count; ++i) {
        std::optional<int> val = hm.get("key_" + std::to_string(i));
        if (i % 2 == 0) {
            assert(!val.has_value());
        } else {
            assert(val.has_value() && val.value() == i * 10);
        }
    }
}

static void testTreeMapFloorKey() {
    TreeMap<int, std::string> tm;
    tm.put(10, "ten");
    tm.put(20, "twenty");
    tm.put(30, "thirty");
    tm.put(40, "forty");

    // Below the smallest key (10) -> must return std::nullopt
    assert(!tm.floorKey(9).has_value());
    assert(!tm.floorKey(-100).has_value());

    // Exact match on smallest, middle, and largest keys
    assert(tm.floorKey(10).value() == 10);
    assert(tm.floorKey(20).value() == 20);
    assert(tm.floorKey(40).value() == 40);

    // Between existing keys -> returns greatest key <= target
    assert(tm.floorKey(15).value() == 10);
    assert(tm.floorKey(29).value() == 20);
    assert(tm.floorKey(39).value() == 30);

    // Above the largest key (40) -> must return largest key (40)
    assert(tm.floorKey(41).value() == 40);
    assert(tm.floorKey(10000).value() == 40);
}

static void testTreeMapSortedInsertion() {
    TreeMap<int, int> tm;
    const int n = 4096; // 2^12

    // Insert strictly ascending keys (worst-case input for an unbalanced BST)
    for (int i = 0; i < n; ++i) {
        tm.put(i, i + 1);
    }

    assert(tm.size() == static_cast<std::size_t>(n));

    // Verify self-balancing height bound: h <= 2 * log2(n) + 1 (25 for n = 4096)
    const int maxAllowedHeight = static_cast<int>(2.0 * std::log2(n) + 1.0);
    assert(tm.height() <= maxAllowedHeight);

    // Verify every key is retrievable
    for (int i = 0; i < n; ++i) {
        std::optional<int> val = tm.get(i);
        assert(val.has_value() && val.value() == i + 1);
    }

    // Get rid of half the elements and verify balance and remaining keys
    for (int i = 0; i < n; i += 2) {
        assert(tm.remove(i));
    }
    assert(tm.size() == static_cast<std::size_t>(n / 2));
    assert(tm.height() <= maxAllowedHeight);

    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            assert(!tm.get(i).has_value());
        } else {
            assert(tm.get(i).value() == i + 1);
        }
    }
}

int main() {
    testEmptyMaps();
    testReplaceValue();
    testRemoveMissingKey();
    testHashMapManyResizes();
    testTreeMapFloorKey();
    testTreeMapSortedInsertion();

    std::cout << "All tests passed!\n";
    return 0;
}