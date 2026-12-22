#include "tlist.h"
#include <gtest/gtest.h>
#include <sstream>
#include <string>

TEST(TList, empty_on_creation)
{
  TList<int> list;
  EXPECT_TRUE(list.IsEmpty());
}

TEST(TList, first_push_front_sets_tail)
{
  TList<int> list;
  list.PushFront(5);
  EXPECT_EQ(5, list.Back());
}

TEST(TList, first_push_back_sets_head)
{
  TList<int> list;
  list.PushBack(5);
  EXPECT_EQ(5, list.Front());
}

TEST(TList, insert_at_beginning_middle_and_end)
{
  TList<int> list;
  list.Insert(0, 2);
  list.Insert(0, 1);
  list.Insert(2, 4);
  list.Insert(2, 3);

  std::ostringstream out;
  out << list;
  EXPECT_EQ("1 2 3 4", out.str());
}

TEST(TList, erase_middle_preserves_successor)
{
  TList<int> list;
  for (int i = 0; i < 4; ++i)
    list.PushBack(i);

  list.Erase(1);
  EXPECT_EQ(2, list[1]);
}

TEST(TList, can_append_after_removing_last)
{
  TList<int> list;
  list.PushBack(1);
  list.PushBack(2);
  list.PopBack();
  list.PushBack(3);

  std::ostringstream out;
  out << list;
  EXPECT_EQ("1 3", out.str());
}

TEST(TList, can_reuse_after_removing_only_node)
{
  TList<int> list;
  list.PushBack(1);
  list.PopFront();
  list.PushBack(2);
  EXPECT_EQ(2, list.Front());
}

TEST(TList, pop_back_can_empty_list)
{
  TList<int> list;
  list.PushFront(1);
  list.PopBack();
  EXPECT_TRUE(list.IsEmpty());
}

TEST(TList, tracks_size_after_removals)
{
  TList<int> list;
  for (int i = 0; i < 5; ++i)
    list.PushFront(i);
  list.PopFront();
  list.PopBack();
  list.Erase(1);
  EXPECT_EQ(2, list.GetSize());
}

TEST(TList, find_returns_first_matching_index)
{
  TList<std::string> list;
  list.PushBack("one");
  list.PushBack("two");
  list.PushBack("two");
  EXPECT_EQ(1, list.Find("two"));
}

TEST(TList, missing_value_returns_minus_one)
{
  TList<int> list;
  list.PushBack(10);
  EXPECT_EQ(-1, list.Find(20));
}

TEST(TList, copy_has_independent_elements)
{
  TList<int> list;
  list.PushBack(42);
  TList<int> copy(list);
  copy[0] = 15;
  EXPECT_EQ(42, list[0]);
}

TEST(TList, assignment_replaces_contents)
{
  TList<int> target;
  target.PushBack(3);
  {
    TList<int> source;
    source.PushBack(7);
    target = source;
  }
  EXPECT_EQ(7, target.Back());
}

TEST(TList, self_assignment_preserves_data)
{
  TList<int> list;
  list.PushBack(3);
  list = list;
  EXPECT_EQ(3, list.Front());
}

TEST(TList, can_store_nested_lists)
{
  TList<int> inner;
  inner.PushBack(5);
  TList<TList<int>> outer;
  outer.PushBack(inner);
  inner.Clear();

  const auto& view = outer;
  EXPECT_EQ(5, view[0][0]);
}

TEST(TList, clear_is_repeatable)
{
  TList<int> list;
  for (int i = 0; i < 10000; ++i)
    list.PushBack(i);
  list.Clear();
  list.Clear();
  list.PushFront(1);
  EXPECT_EQ(1, list.GetSize());
}

TEST(TList, rejects_negative_index)
{
  TList<int> list;
  EXPECT_THROW(list[-1], std::out_of_range);
}

TEST(TList, rejects_index_equal_to_size)
{
  TList<int> list;
  EXPECT_THROW(list[0], std::out_of_range);
}

TEST(TList, rejects_insert_past_end)
{
  TList<int> list;
  EXPECT_THROW(list.Insert(1, 2), std::out_of_range);
}

TEST(TList, rejects_negative_insert)
{
  TList<int> list;
  EXPECT_THROW(list.Insert(-1, 2), std::out_of_range);
}

TEST(TList, rejects_erase_past_end)
{
  TList<int> list;
  EXPECT_THROW(list.Erase(0), std::out_of_range);
}

TEST(TList, rejects_empty_pop_front)
{
  TList<int> list;
  EXPECT_THROW(list.PopFront(), std::out_of_range);
}

TEST(TList, rejects_empty_pop_back)
{
  TList<int> list;
  EXPECT_THROW(list.PopBack(), std::out_of_range);
}

TEST(TList, rejects_empty_front)
{
  TList<int> list;
  EXPECT_THROW(list.Front(), std::out_of_range);
}

TEST(TList, rejects_empty_back)
{
  TList<int> list;
  EXPECT_THROW(list.Back(), std::out_of_range);
}

TEST(TList, walks_backwards_after_insert_and_erase)
{
  TList<int> list;
  list.PushBack(2);
  list.PushFront(1);
  list.PushBack(4);
  list.Insert(2, 3);
  list.Erase(1);

  EXPECT_EQ(3, list[1]);
  for (int expected : {4, 3, 1})
  {
    ASSERT_EQ(expected, list.Back());
    list.PopBack();
  }
  EXPECT_TRUE(list.IsEmpty());
}

TEST(TList, popping_from_both_ends_leaves_reusable_list)
{
  TList<int> list;
  list.PushFront(1);
  list.PushBack(2);
  list.PopFront();
  list.PopBack();
  list.PushBack(3);
  list.PushFront(4);

  EXPECT_EQ(4, list.Front());
  EXPECT_EQ(3, list.Back());
}

TEST(TList, copied_list_has_independent_backward_links)
{
  TList<int> list;
  for (int i = 0; i < 6; ++i)
    list.PushBack(i);
  TList<int> copy(list);
  list.Clear();

  for (int i = 5; i >= 0; --i)
  {
    ASSERT_EQ(i, copy.Back());
    copy.PopBack();
  }
}

TEST(TList, insert_after_middle_preserves_both_links)
{
  TList<int> list;
  list.PushBack(1);
  list.PushBack(2);
  list.PushBack(4);
  auto previous = list.begin();
  ++previous;
  auto next = std::next(previous);

  auto inserted = list.Insert(previous, 3);

  EXPECT_EQ(3, *inserted);
  EXPECT_EQ(previous, std::prev(inserted));
  EXPECT_EQ(next, std::next(inserted));
  EXPECT_EQ(inserted, std::next(previous));
  EXPECT_EQ(inserted, std::prev(next));
}

TEST(TList, successive_insertions_after_tail_return_new_tail)
{
  TList<int> list;
  list.PushBack(1);
  auto it = list.begin();
  for (int i = 2; i <= 1000; ++i)
    it = list.Insert(it, i);

  EXPECT_EQ(1000, list.GetSize());
  EXPECT_EQ(1000, list.Back());
  EXPECT_EQ(it, std::prev(list.end()));
  EXPECT_EQ(list.end(), std::next(it));
}

TEST(TList, index_and_iterator_overloads_agree)
{
  TList<std::string> list;
  list.Insert(0, "a");
  list.Insert(1, "d");
  auto it = list.Insert(list.begin(), "b");
  list.Insert(2, "c");

  EXPECT_EQ(1u, it->size());
  std::string result;
  for (const auto& value : list)
    result += value;
  EXPECT_EQ("abcd", result);
}

TEST(TList, rejects_insertion_after_end)
{
  TList<int> list;
  EXPECT_THROW(list.Insert(list.end(), 1), std::out_of_range);
}

TEST(TList, rejects_insertion_with_foreign_iterator)
{
  TList<int> list, other;
  other.PushBack(1);
  EXPECT_THROW(list.Insert(other.begin(), 2), std::invalid_argument);
}

TEST(TList, iterator_in_receiving_list_uses_new_neighbour_after_merge)
{
  TList<int> list, other;
  list.PushBack(1);
  list.PushBack(4);
  other.PushBack(3);
  auto previous = list.begin();
  list.Merge(other);
  list.Insert(previous, 2);

  auto it = list.end();
  for (int expected = 4; expected > 0; --expected)
    EXPECT_EQ(expected, *--it);
}
