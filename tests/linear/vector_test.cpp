#include <gtest/gtest.h>

#include <random>
#include <vector>

#include "ds/linear/vector.hpp"

namespace {

void expect_equal(const ds::vector<int>& lhs, const std::vector<int>& rhs) {
  ASSERT_EQ(lhs.size(), rhs.size());
  for (std::size_t i = 0; i < rhs.size(); ++i) {
    EXPECT_EQ(lhs[i], rhs[i]);
  }
}

}  // namespace

TEST(VectorTest, PushBackAndReserve) {
  ds::vector<int> v;
  EXPECT_TRUE(v.empty());

  v.reserve(32);
  EXPECT_GE(v.capacity(), 32u);

  for (int i = 0; i < 100; ++i) {
    v.push_back(i);
  }

  EXPECT_EQ(v.size(), 100u);
  EXPECT_EQ(v.front(), 0);
  EXPECT_EQ(v.back(), 99);
}

TEST(VectorTest, AtResizeAndPopBack) {
  ds::vector<int> v(3, 7);
  EXPECT_EQ(v.size(), 3u);
  EXPECT_EQ(v.at(1), 7);
  EXPECT_THROW(v.at(3), std::out_of_range);

  v.resize(5, 9);
  EXPECT_EQ(v.size(), 5u);
  EXPECT_EQ(v[3], 9);
  EXPECT_EQ(v[4], 9);

  v.pop_back();
  EXPECT_EQ(v.size(), 4u);
}

TEST(VectorTest, CopyAndMoveSemantics) {
  ds::vector<int> v;
  for (int i = 0; i < 10; ++i) {
    v.push_back(i * 2);
  }

  ds::vector<int> copied(v);
  EXPECT_EQ(copied.size(), v.size());
  for (std::size_t i = 0; i < v.size(); ++i) {
    EXPECT_EQ(copied[i], v[i]);
  }

  ds::vector<int> moved(std::move(v));
  EXPECT_EQ(moved.size(), 10u);
  EXPECT_TRUE(v.empty());
}

TEST(VectorTest, InsertAndErase) {
  ds::vector<int> v{1, 2, 4, 5};
  auto it = v.insert(v.begin() + 2, 3);
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(v.size(), 5u);

  it = v.erase(v.begin());
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(v.size(), 4u);
  EXPECT_EQ(v[0], 2);
  EXPECT_EQ(v[1], 3);
  EXPECT_EQ(v[2], 4);
  EXPECT_EQ(v[3], 5);
}

TEST(VectorTest, RandomizedCrossCheckWithStdVector) {
  ds::vector<int> my;
  std::vector<int> stl;

  std::mt19937 rng(20260319);
  std::uniform_int_distribution<int> op_dist(0, 4);
  std::uniform_int_distribution<int> value_dist(-1000, 1000);

  for (int step = 0; step < 2000; ++step) {
    int op = op_dist(rng);
    switch (op) {
      case 0: {
        const int value = value_dist(rng);
        my.push_back(value);
        stl.push_back(value);
        break;
      }
      case 1: {
        if (!stl.empty()) {
          my.pop_back();
          stl.pop_back();
        }
        break;
      }
      case 2: {
        const int value = value_dist(rng);
        const std::size_t pos = stl.empty() ? 0u : static_cast<std::size_t>(rng() % (stl.size() + 1));
        my.insert(my.begin() + static_cast<std::ptrdiff_t>(pos), value);
        stl.insert(stl.begin() + static_cast<std::ptrdiff_t>(pos), value);
        break;
      }
      case 3: {
        if (!stl.empty()) {
          const std::size_t pos = static_cast<std::size_t>(rng() % stl.size());
          my.erase(my.begin() + static_cast<std::ptrdiff_t>(pos));
          stl.erase(stl.begin() + static_cast<std::ptrdiff_t>(pos));
        }
        break;
      }
      case 4: {
        if (!stl.empty()) {
          const std::size_t pos = static_cast<std::size_t>(rng() % stl.size());
          const int value = value_dist(rng);
          my[pos] = value;
          stl[pos] = value;
        }
        break;
      }
      default:
        break;
    }

    expect_equal(my, stl);
  }
}
