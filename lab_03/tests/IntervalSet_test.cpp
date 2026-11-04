#include "../include/IntervalSet.h"

#include <sstream>
#include <utility>

#include <gtest/gtest.h>

TEST(IntervalSetTest, EmptySet) {
    IntervalSet set;
    EXPECT_EQ(set.size(), 0);
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.contains(Interval(1, 5)));
}

TEST(IntervalSetTest, AddInterval) {
    IntervalSet set;
    EXPECT_TRUE(set.add(Interval(1, 5)));
    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(Interval(1, 5)));
}

TEST(IntervalSetTest, AddDuplicate) {
    IntervalSet set;
    EXPECT_TRUE(set.add(Interval(1, 5)));
    EXPECT_FALSE(set.add(Interval(1, 5)));
    EXPECT_EQ(set.size(), 1);
}

TEST(IntervalSetTest, AddContainedInterval) {
    IntervalSet set;
    set.add(Interval(1, 10));
    EXPECT_FALSE(set.add(Interval(3, 7)));
    EXPECT_EQ(set.size(), 1);
}

TEST(IntervalSetTest, MergeOverlappingIntervals) {
    IntervalSet set;
    set.add(Interval(1, 5));
    set.add(Interval(4, 10));
    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(Interval(1, 10)));
}

TEST(IntervalSetTest, MergeTouchingIntervals) {
    IntervalSet set;
    set.add(Interval(1, 5));
    set.add(Interval(5, 10));
    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(Interval(1, 10)));
}

TEST(IntervalSetTest, InsertInSortedOrder) {
    IntervalSet set;
    set.add(Interval(20, 25));
    set.add(Interval(1, 5));
    set.add(Interval(10, 15));
    std::ostringstream os;
    os << set;
    EXPECT_EQ(os.str(), "{ (1, 5), (10, 15), (20, 25) }");
}

TEST(IntervalSetTest, RemoveExistingInterval) {
    IntervalSet set;
    set.add(Interval(1, 5));
    EXPECT_TRUE(set.remove(Interval(1, 5)));
    EXPECT_TRUE(set.empty());
}

TEST(IntervalSetTest, RemoveMissingInterval) {
    IntervalSet set;
    set.add(Interval(1, 5));
    EXPECT_FALSE(set.remove(Interval(10, 15)));
    EXPECT_EQ(set.size(), 1);
}

TEST(IntervalSetTest, RemoveMiddleInterval) {
    IntervalSet set;
    set.add(Interval(1, 10));
    EXPECT_TRUE(set.remove(Interval(4, 6)));
    EXPECT_EQ(set.size(), 2);
    std::ostringstream os;
    os << set;
    EXPECT_EQ(os.str(), "{ (1, 4), (6, 10) }");
}

TEST(IntervalSetTest, ContainsAndCallOperator) {
    IntervalSet set;
    set.add(Interval(1, 10));
    EXPECT_TRUE(set.contains(Interval(3, 7)));
    EXPECT_TRUE(set(Interval(3, 7)));
    EXPECT_FALSE(set.contains(Interval(8, 12)));
    EXPECT_FALSE(set(Interval(8, 12)));
}

TEST(IntervalSetTest, CopyConstructor) {
    IntervalSet original;
    original.add(Interval(1, 5));
    IntervalSet copy(original);
    copy.add(Interval(10, 15));
    EXPECT_EQ(original.size(), 1);
    EXPECT_EQ(copy.size(), 2);
}

TEST(IntervalSetTest, CopyAssignment) {
    IntervalSet original;
    original.add(Interval(1, 5));
    IntervalSet copy;
    copy = original;
    copy.add(Interval(10, 15));
    EXPECT_EQ(original.size(), 1);
    EXPECT_EQ(copy.size(), 2);
}

TEST(IntervalSetTest, MoveConstructor) {
    IntervalSet original;
    original.add(Interval(1, 5));
    IntervalSet moved(std::move(original));
    EXPECT_EQ(moved.size(), 1);
    EXPECT_TRUE(original.empty());
}

TEST(IntervalSetTest, MoveAssignment) {
    IntervalSet original;
    original.add(Interval(1, 5));
    IntervalSet moved;
    moved = std::move(original);
    EXPECT_EQ(moved.size(), 1);
    EXPECT_TRUE(original.empty());
}

TEST(IntervalSetTest, Union) {
    IntervalSet a;
    a.add(Interval(1, 5));
    IntervalSet b;
    b.add(Interval(4, 10));
    IntervalSet result = a | b;
    EXPECT_EQ(result.size(), 1);
    EXPECT_TRUE(result.contains(Interval(1, 10)));
    EXPECT_EQ(a.size(), 1);
    EXPECT_EQ(b.size(), 1);
}

TEST(IntervalSetTest, Intersection) {
    IntervalSet a;
    a.add(Interval(1, 8));
    IntervalSet b;
    b.add(Interval(5, 12));
    IntervalSet result = a & b;
    EXPECT_EQ(result.size(), 1);
    EXPECT_TRUE(result.contains(Interval(5, 8)));
}

TEST(IntervalSetTest, Difference) {
    IntervalSet a;
    a.add(Interval(1, 10));
    IntervalSet b;
    b.add(Interval(4, 6));
    IntervalSet result = a - b;
    EXPECT_EQ(result.size(), 2);
    std::ostringstream os;
    os << result;
    EXPECT_EQ(os.str(), "{ (1, 4), (6, 10) }");
}

TEST(IntervalSetTest, Equality) {
    IntervalSet a;
    a.add(Interval(1, 5));
    a.add(Interval(10, 15));
    IntervalSet b;
    b.add(Interval(10, 15));
    b.add(Interval(1, 5));
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b.add(Interval(20, 25));
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(IntervalSetTest, OutputFormat) {
    IntervalSet set;
    set.add(Interval(1, 5));
    set.add(Interval(10, 15));
    std::ostringstream os;
    os << set;
    EXPECT_EQ(os.str(), "{ (1, 5), (10, 15) }");
}

TEST(IntervalSetTest, StressTest) {
    IntervalSet set;
    for (int i = 0; i < 1000; i++) {
        EXPECT_TRUE(set.add(Interval(i * 3, i * 3 + 1)));
    }
    EXPECT_EQ(set.size(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_FALSE(set.add(Interval(i * 3, i * 3 + 1)));
    }
    EXPECT_EQ(set.size(), 1000);
}
