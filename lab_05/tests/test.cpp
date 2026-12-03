#include <gtest/gtest.h>
#include <chrono>
#include <memory>
#include <string>
#include <sstream>
#include <utility>
#include <type_traits>
#include <iomanip>
#include "../src/BST.cpp"

using namespace std::chrono;

static sys_seconds time_at(int hour) {
    return sys_days{year{2026}/12/3} + hours{hour};
}

static bool insert(BST &tree, int hour, const std::string &city = "Moscow") {
    auto flight = std::make_shared<Flight>(
        "SU" + std::to_string(hour), city, time_at(hour), 10000
    );
    return tree.add(flight);
}

static std::shared_ptr<Flight> reference(int hour) {
    return std::make_shared<Flight>("", "", time_at(hour), 0);
}

static void fill_tree(BST &tree) {
    insert(tree, 14);
    insert(tree, 10, "Kazan");
    insert(tree, 18);
    insert(tree, 8);
    insert(tree, 12, "Sochi");
    insert(tree, 20);
}

static std::string capture_inorder(const BST &tree) {
    testing::internal::CaptureStdout();
    tree.inorder();
    return testing::internal::GetCapturedStdout();
}

static std::string capture_reverse(const BST &tree) {
    testing::internal::CaptureStdout();
    tree.reverse_inorder();
    return testing::internal::GetCapturedStdout();
}

static std::string expected_record(int hour, const std::string &city) {
    std::ostringstream out;
    auto time = system_clock::to_time_t(time_at(hour));
    out << "SU" << hour << ' ' << city << ' '
        << std::put_time(std::gmtime(&time), "%Y-%m-%d %H:%M:%S")
        << " 10000\n";
    return out.str();
}

TEST(BSTTest, InsertionAndDuplicate) {
    BST tree;
    EXPECT_EQ(tree.size_of_tree(), 0);
    EXPECT_TRUE(insert(tree, 14));
    EXPECT_EQ(tree.size_of_tree(), 1);
    EXPECT_TRUE(insert(tree, 10));
    EXPECT_EQ(tree.size_of_tree(), 2);
    EXPECT_FALSE(insert(tree, 14, "Kazan"));
    EXPECT_EQ(tree.size_of_tree(), 2);
    EXPECT_EQ(capture_inorder(tree),
              expected_record(10, "Moscow") +
              expected_record(14, "Moscow"));
}

TEST(BSTTest, SearchExistingRecord) {
    BST tree;
    insert(tree, 14, "Moscow");
    auto ref = reference(14);
    auto result = tree.search(ref).lock();
    ASSERT_TRUE(result);
    EXPECT_EQ(result->num(), "SU14");
    EXPECT_EQ(result->town(), "Moscow");
    EXPECT_EQ(result->time(), time_at(14));
    EXPECT_DOUBLE_EQ(result->cost(), 10000);
    EXPECT_NE(result.get(), ref.get());
}

TEST(BSTTest, SearchMissingAndRemovedRecord) {
    BST tree;
    auto ref = reference(14);
    EXPECT_TRUE(tree.search(ref).expired());
    ASSERT_TRUE(insert(tree, 14));
    auto found = tree.search(ref);
    EXPECT_FALSE(found.expired());
    ASSERT_TRUE(tree.remove(ref));
    EXPECT_TRUE(tree.search(ref).expired());
    EXPECT_TRUE(found.expired());
    EXPECT_EQ(tree.size_of_tree(), 0);
}

TEST(BSTTest, Height) {
    BST tree;
    EXPECT_EQ(tree.height(), 0);
    insert(tree, 14);
    EXPECT_EQ(tree.height(), 1);
    insert(tree, 10);
    EXPECT_EQ(tree.height(), 2);
    insert(tree, 8);
    EXPECT_EQ(tree.height(), 3);
    insert(tree, 18);
    EXPECT_EQ(tree.height(), 3);
}

TEST(BSTTest, TraversalOrder) {
    BST tree;
    fill_tree(tree);
    EXPECT_EQ(capture_inorder(tree),
              expected_record(8, "Moscow") +
              expected_record(10, "Kazan") +
              expected_record(12, "Sochi") +
              expected_record(14, "Moscow") +
              expected_record(18, "Moscow") +
              expected_record(20, "Moscow"));
    EXPECT_EQ(capture_reverse(tree),
              expected_record(20, "Moscow") +
              expected_record(18, "Moscow") +
              expected_record(14, "Moscow") +
              expected_record(12, "Sochi") +
              expected_record(10, "Kazan") +
              expected_record(8, "Moscow"));
}

TEST(BSTTest, RemoveLeaf) {
    BST tree;
    fill_tree(tree);
    auto ref = reference(8);
    ASSERT_TRUE(tree.remove(ref));
    EXPECT_EQ(tree.size_of_tree(), 5);
    EXPECT_TRUE(tree.search(ref).expired());
    EXPECT_EQ(capture_inorder(tree),
              expected_record(10, "Kazan") +
              expected_record(12, "Sochi") +
              expected_record(14, "Moscow") +
              expected_record(18, "Moscow") +
              expected_record(20, "Moscow"));
}

TEST(BSTTest, RemoveNodeWithOneChild) {
    BST tree;
    fill_tree(tree);
    auto ref = reference(18);
    ASSERT_TRUE(tree.remove(ref));
    EXPECT_EQ(tree.size_of_tree(), 5);
    EXPECT_TRUE(tree.search(ref).expired());
    EXPECT_EQ(capture_inorder(tree),
              expected_record(8, "Moscow") +
              expected_record(10, "Kazan") +
              expected_record(12, "Sochi") +
              expected_record(14, "Moscow") +
              expected_record(20, "Moscow"));
}

TEST(BSTTest, RemoveNodeWithTwoChildren) {
    BST tree;
    fill_tree(tree);
    auto ref = reference(14);
    auto successor_ref = reference(18);
    auto removed = tree.search(ref);
    auto successor = tree.search(successor_ref);
    ASSERT_TRUE(tree.remove(ref));
    EXPECT_EQ(tree.size_of_tree(), 5);
    EXPECT_TRUE(removed.expired());
    EXPECT_FALSE(successor.expired());
    EXPECT_TRUE(tree.search(ref).expired());
    EXPECT_EQ(capture_inorder(tree),
              expected_record(8, "Moscow") +
              expected_record(10, "Kazan") +
              expected_record(12, "Sochi") +
              expected_record(18, "Moscow") +
              expected_record(20, "Moscow"));
}

TEST(BSTTest, RemoveMissingRecord) {
    BST tree;
    fill_tree(tree);
    auto before = capture_inorder(tree);
    auto ref = reference(23);
    EXPECT_FALSE(tree.remove(ref));
    EXPECT_EQ(tree.size_of_tree(), 6);
    EXPECT_EQ(capture_inorder(tree), before);
}

TEST(BSTTest, SelectionByCriterion) {
    BST tree;
    fill_tree(tree);
    std::string city = "Moscow";
    FlightCriterion criterion(city, time_at(8), time_at(18));
    Container result = tree.select(criterion);
    ASSERT_EQ(result.get_size(), 2);
    auto first = result[0].lock();
    auto second = result[1].lock();
    ASSERT_TRUE(first);
    ASSERT_TRUE(second);
    EXPECT_EQ(first->time(), time_at(8));
    EXPECT_EQ(second->time(), time_at(14));
    EXPECT_EQ(first->town(), city);
    EXPECT_EQ(second->town(), city);
    EXPECT_EQ(first->num(), "SU8");
    EXPECT_EQ(second->num(), "SU14");
    std::string missing_city = "London";
    FlightCriterion missing(missing_city, time_at(0), time_at(23));
    EXPECT_TRUE(tree.select(missing).empty());
    BST empty_tree;
    EXPECT_TRUE(empty_tree.select(criterion).empty());
}

TEST(BSTTest, DifferentCriteriaAndConstTraversal) {
    BST tree;
    fill_tree(tree);
    const BST &const_tree = tree;
    auto before = capture_inorder(tree);
    auto size_before = tree.size_of_tree();
    auto height_before = tree.height();
    std::string city = "Moscow";
    FlightCriterion criterion(city, time_at(9), time_at(19));
    AllCriterion all;
    Container filtered = const_tree.select(criterion);
    Container everything = const_tree.select(all);
    EXPECT_EQ(filtered.get_size(), 2);
    ASSERT_EQ(everything.get_size(), 6);
    EXPECT_EQ(everything.get_capacity(), 10);
    for (std::size_t i = 1; i < everything.get_size(); ++i) {
        auto previous = everything[i - 1].lock();
        auto current = everything[i].lock();
        ASSERT_TRUE(previous);
        ASSERT_TRUE(current);
        EXPECT_LT(previous->time(), current->time());
    }
    EXPECT_EQ(tree.size_of_tree(), size_before);
    EXPECT_EQ(tree.height(), height_before);
    EXPECT_EQ(capture_inorder(tree), before);
}

TEST(ContainerTest, CopyAndExpiredReferences) {
    BST tree;
    fill_tree(tree);
    std::string city = "Moscow";
    FlightCriterion criterion(city, time_at(9), time_at(19));
    Container original = tree.select(criterion);
    Container copy(original);
    Container assigned;
    assigned = original;
    ASSERT_EQ(original.get_size(), 2);
    ASSERT_EQ(copy.get_size(), 2);
    ASSERT_EQ(assigned.get_size(), 2);
    copy.push_back(copy[1]);
    EXPECT_EQ(copy.get_size(), 3);
    EXPECT_EQ(original.get_size(), 2);
    EXPECT_EQ(assigned.get_size(), 2);
    auto ref = reference(14);
    ASSERT_TRUE(tree.remove(ref));
    EXPECT_EQ(original.get_size(), 2);
    EXPECT_EQ(copy.get_size(), 3);
    EXPECT_EQ(assigned.get_size(), 2);
    EXPECT_TRUE(original[0].expired());
    EXPECT_TRUE(copy[0].expired());
    EXPECT_TRUE(assigned[0].expired());
    EXPECT_FALSE(original[0].lock());
    EXPECT_FALSE(copy[0].lock());
    EXPECT_FALSE(assigned[0].lock());
    EXPECT_FALSE(original[1].expired());
    EXPECT_FALSE(copy[1].expired());
    EXPECT_FALSE(assigned[1].expired());
    EXPECT_THROW(original[2], std::out_of_range);
}

TEST(ContainerTest, MoveOperations) {
    BST tree;
    fill_tree(tree);
    AllCriterion all;
    Container original = tree.select(all);
    auto capacity = original.get_capacity();
    Container moved(std::move(original));
    EXPECT_TRUE(original.empty());
    EXPECT_EQ(original.get_size(), 0);
    EXPECT_EQ(original.get_capacity(), 0);
    ASSERT_EQ(moved.get_size(), 6);
    EXPECT_EQ(moved.get_capacity(), capacity);
    Container assigned;
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.get_capacity(), 0);
    ASSERT_EQ(assigned.get_size(), 6);
    int expected_hours[] = {8, 10, 12, 14, 18, 20};
    for (std::size_t i = 0; i < assigned.get_size(); ++i) {
        auto flight = assigned[i].lock();
        ASSERT_TRUE(flight);
        EXPECT_EQ(flight->time(), time_at(expected_hours[i]));
    }
    original.push_back(assigned[0]);
    EXPECT_EQ(original.get_size(), 1);
    EXPECT_FALSE(original[0].expired());
}

TEST(BSTTest, LifetimeAndMoveOperations) {
    static_assert(!std::is_copy_constructible_v<BST>);
    static_assert(!std::is_copy_assignable_v<BST>);
    ASSERT_EQ(Flight::count_al(), 0);
    {
        BST tree;
        fill_tree(tree);
        EXPECT_EQ(Flight::count_al(), 6);
        BST moved(std::move(tree));
        EXPECT_EQ(tree.size_of_tree(), 0);
        EXPECT_EQ(tree.height(), 0);
        EXPECT_EQ(moved.size_of_tree(), 6);
        BST assigned;
        insert(assigned, 23);
        EXPECT_EQ(Flight::count_al(), 7);
        assigned = std::move(moved);
        EXPECT_EQ(moved.size_of_tree(), 0);
        EXPECT_EQ(moved.height(), 0);
        EXPECT_EQ(assigned.size_of_tree(), 6);
        EXPECT_EQ(Flight::count_al(), 6);
        auto ref = reference(14);
        auto before = Flight::count_al();
        ASSERT_TRUE(assigned.remove(ref));
        EXPECT_EQ(Flight::count_al(), before - 1);
        ref.reset();
        EXPECT_EQ(Flight::count_al(), 5);
    }
    EXPECT_EQ(Flight::count_al(), 0);
}