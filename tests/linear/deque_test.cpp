#include <gtest/gtest.h>

#include <deque>
#include <random>

#include "ds/linear/deque.hpp"

namespace {

void expect_equal(const ds::deque<int>& lhs, const std::deque<int>& rhs) {
  ASSERT_EQ(lhs.size(), rhs.size());
  for (std::size_t i = 0; i < rhs.size(); ++i) {
    EXPECT_EQ(lhs[i], rhs[i]);
  }
}

}  // namespace

TEST(DequeTest, PushFrontBackAndAccess) {
  ds::deque<int> d;
  d.push_back(2);
  d.push_front(1);
  d.push_back(3);

  ASSERT_EQ(d.size(), 3u);
  EXPECT_EQ(d.front(), 1);
  EXPECT_EQ(d.back(), 3);
  EXPECT_EQ(d[1], 2);
  EXPECT_EQ(d.at(2), 3);
  EXPECT_THROW(d.at(3), std::out_of_range);
}

TEST(DequeTest, PopFrontBack) {
  ds::deque<int> d;
  for (int i = 0; i < 10; ++i) {
    d.push_back(i);
  }

  for (int i = 0; i < 5; ++i) {
    d.pop_front();
  }
  for (int i = 0; i < 3; ++i) {
    d.pop_back();
  }

  ASSERT_EQ(d.size(), 2u);
  EXPECT_EQ(d.front(), 5);
  EXPECT_EQ(d.back(), 6);
}

TEST(DequeTest, CopyAndMoveSemantics) {
  ds::deque<int> d;
  for (int i = 0; i < 32; ++i) {
    d.push_back(i);
  }
  for (int i = 0; i < 7; ++i) {
    d.pop_front();
  }

  ds::deque<int> copied(d);
  EXPECT_EQ(copied.size(), d.size());
  for (std::size_t i = 0; i < d.size(); ++i) {
    EXPECT_EQ(copied[i], d[i]);
  }

  ds::deque<int> moved(std::move(d));
  EXPECT_EQ(moved.size(), copied.size());
  EXPECT_TRUE(d.empty());
}

TEST(DequeTest, RandomizedCrossCheckWithStdDeque) {
  ds::deque<int> my;
  std::deque<int> stl;
  std::mt19937 rng(20260319);
  std::uniform_int_distribution<int> op_dist(0, 5);
  std::uniform_int_distribution<int> value_dist(-500, 500);

  for (int step = 0; step < 3000; ++step) {
    const int op = op_dist(rng);
    switch (op) {
      case 0: {
        const int value = value_dist(rng);
        my.push_back(value);
        stl.push_back(value);
        break;
      }
      case 1: {
        const int value = value_dist(rng);
        my.push_front(value);
        stl.push_front(value);
        break;
      }
      case 2: {
        if (!stl.empty()) {
          my.pop_back();
          stl.pop_back();
        }
        break;
      }
      case 3: {
        if (!stl.empty()) {
          my.pop_front();
          stl.pop_front();
        }
        break;
      }
      case 4: {
        if (!stl.empty()) {
          const std::size_t idx = static_cast<std::size_t>(rng() % stl.size());
          const int value = value_dist(rng);
          my[idx] = value;
          stl[idx] = value;
        }
        break;
      }
      case 5:
      default:
        if (!stl.empty()) {
          EXPECT_EQ(my.front(), stl.front());
          EXPECT_EQ(my.back(), stl.back());
        }
        break;
    }
    expect_equal(my, stl);
  }
}
