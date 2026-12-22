#include "merge_sorted.h"
#include "tlist.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(MergeSorted, both_empty)
{
  EXPECT_EQ(nullptr, MergeSorted<int>(nullptr, nullptr));
}

TEST(MergeSorted, empty_first_returns_second_head)
{
  TNode<int> node{2};
  EXPECT_EQ(&node, MergeSorted<int>(nullptr, &node));
}

TEST(MergeSorted, empty_second_returns_first_head)
{
  TNode<int> node{1};
  EXPECT_EQ(&node, MergeSorted<int>(&node, nullptr));
}

TEST(MergeSorted, interleaves_original_nodes_and_terminates_with_null)
{
  TNode<int> a3{6}, a2{4, &a3}, a1{2, &a2};
  TNode<int> b3{5}, b2{3, &b3}, b1{1, &b2};
  TNode<int>* expected[] = {&b1, &a1, &b2, &a2, &b3, &a3};

  TNode<int>* node = MergeSorted(&a1, &b1);
  for (auto original : expected)
  {
    ASSERT_EQ(original, node);
    node = node->next;
  }
  EXPECT_EQ(nullptr, node);
}

TEST(MergeSorted, equal_values_keep_their_original_order)
{
  TNode<int> a2{5}, a1{5, &a2}, b{5};
  TNode<int>* first = MergeSorted(&a1, &b);

  ASSERT_EQ(&a1, first);
  ASSERT_EQ(&a2, first->next);
  EXPECT_EQ(&b, a2.next);
}

TEST(MergeSorted, attaches_long_suffix)
{
  TList<int> first, second;
  first.PushBack(-4);
  for (int i = -3; i < 3; ++i)
    second.PushBack(i);

  first.Merge(second);
  std::ostringstream out;
  out << first;
  EXPECT_EQ("-4 -3 -2 -1 0 1 2", out.str());
}

TEST(MergeSorted, second_list_can_be_reused)
{
  TList<int> first, second;
  first.PushBack(4);
  second.PushBack(1);
  first.Merge(second);
  second.PushBack(42);
  EXPECT_EQ(42, second.Front());
}

TEST(MergeSorted, keeps_tail_when_first_ends_with_largest_value)
{
  TList<int> first, second;
  first.PushBack(7);
  second.PushBack(2);
  first.Merge(second);
  first.PushBack(9);
  EXPECT_EQ(9, first[2]);
}

TEST(MergeSorted, updates_tail_when_second_ends_with_largest_value)
{
  TList<int> first, second;
  first.PushBack(1);
  second.PushBack(3);
  first.Merge(second);
  EXPECT_EQ(3, first.Back());
}

TEST(MergeSorted, transfers_ownership_to_empty_list)
{
  TList<int> first;
  {
    TList<int> second;
    second.PushBack(4);
    second.PushBack(6);
    first.Merge(second);
  }
  EXPECT_EQ(2, first.GetSize());
  EXPECT_EQ(6, first.Back());
}

TEST(MergeSorted, merging_with_itself_does_nothing)
{
  TList<int> list;
  list.PushBack(7);
  list.Merge(list);
  EXPECT_EQ(1, list.GetSize());
}

TEST(MergeSorted, links_original_nodes_in_both_directions)
{
  TNode<int> a2{4}, a1{2, &a2};
  TNode<int> b3{6}, b2{4, &b3}, b1{1, &b2};
  a2.prev = &a1;
  b2.prev = &b1;
  b3.prev = &b2;
  TNode<int>* expected[] = {&b1, &a1, &a2, &b2, &b3};

  auto node = MergeSorted(&a1, &b1);
  for (auto original : expected)
  {
    ASSERT_EQ(original, node);
    node = node->next;
  }
  EXPECT_EQ(nullptr, node);

  node = &b3;
  for (int i = 4; i >= 0; --i)
  {
    ASSERT_EQ(expected[i], node);
    node = node->prev;
  }
  EXPECT_EQ(nullptr, node);
}

TEST(MergeSorted, can_pop_back_across_both_original_lists)
{
  TList<int> first, second;
  for (int i = 1; i <= 8; ++i)
    (i % 2 ? second : first).PushBack(i);

  first.Merge(second);
  for (int i = 8; i >= 1; --i)
  {
    ASSERT_EQ(i, first.Back());
    first.PopBack();
  }
  EXPECT_TRUE(first.IsEmpty());
}
