#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "ds/adaptor/queue.hpp"
#include "ds/adaptor/stack.hpp"

namespace {

struct Payload {
  int id;
  std::string name;
};

}  // namespace

TEST(StackTest, LifoBehavior) {
  ds::stack<int> st;
  EXPECT_TRUE(st.empty());

  st.push(1);
  st.push(2);
  st.emplace(3);

  ASSERT_EQ(st.size(), 3u);
  EXPECT_EQ(st.top(), 3);
  st.pop();
  EXPECT_EQ(st.top(), 2);
  st.pop();
  EXPECT_EQ(st.top(), 1);
  st.pop();
  EXPECT_TRUE(st.empty());
}

TEST(StackTest, ConstTopAccess) {
  ds::stack<int> st;
  st.push(7);
  st.push(9);

  const ds::stack<int>& cst = st;
  EXPECT_EQ(cst.top(), 9);
  EXPECT_EQ(cst.size(), 2u);
}

TEST(StackTest, CopyAndMoveConstructor) {
  ds::stack<int> original;
  original.push(1);
  original.push(2);
  original.push(3);

  ds::stack<int> copied(original);
  EXPECT_EQ(copied.size(), 3u);
  EXPECT_EQ(copied.top(), 3);
  copied.pop();
  EXPECT_EQ(copied.top(), 2);

  ds::stack<int> moved(std::move(original));
  EXPECT_EQ(moved.size(), 3u);
  EXPECT_EQ(moved.top(), 3);
}

TEST(StackTest, PopOnEmptyIsSafe) {
  ds::stack<int> st;
  st.pop();
  EXPECT_TRUE(st.empty());
  EXPECT_EQ(st.size(), 0u);
}

TEST(StackTest, EmplaceConstructsInPlace) {
  ds::stack<Payload> st;
  Payload p{1, "alpha"};
  st.push(p);
  st.push(Payload{2, "beta"});
  st.emplace(3, "gamma");

  ASSERT_EQ(st.size(), 3u);
  EXPECT_EQ(st.top().id, 3);
  EXPECT_EQ(st.top().name, "gamma");
}

TEST(QueueTest, FifoBehavior) {
  ds::queue<int> q;
  EXPECT_TRUE(q.empty());

  q.push(10);
  q.push(20);
  q.emplace(30);

  ASSERT_EQ(q.size(), 3u);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 30);

  q.pop();
  EXPECT_EQ(q.front(), 20);
  q.pop();
  EXPECT_EQ(q.front(), 30);
  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueTest, ConstFrontBackAccess) {
  ds::queue<int> q;
  q.push(10);
  q.push(20);

  const ds::queue<int>& cq = q;
  EXPECT_EQ(cq.front(), 10);
  EXPECT_EQ(cq.back(), 20);
  EXPECT_EQ(cq.size(), 2u);
}

TEST(QueueTest, CopyAndMoveConstructor) {
  ds::queue<int> original;
  original.push(10);
  original.push(20);
  original.push(30);

  ds::queue<int> copied(original);
  ASSERT_EQ(copied.size(), 3u);
  EXPECT_EQ(copied.front(), 10);
  EXPECT_EQ(copied.back(), 30);
  copied.pop();
  EXPECT_EQ(copied.front(), 20);

  ds::queue<int> moved(std::move(original));
  ASSERT_EQ(moved.size(), 3u);
  EXPECT_EQ(moved.front(), 10);
  EXPECT_EQ(moved.back(), 30);
}

TEST(QueueTest, PopOnEmptyIsSafe) {
  ds::queue<int> q;
  q.pop();
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, EmplaceConstructsInPlace) {
  ds::queue<Payload> q;
  Payload p{1, "alpha"};
  q.push(p);
  q.push(Payload{2, "beta"});
  q.emplace(3, "gamma");

  ASSERT_EQ(q.size(), 3u);
  EXPECT_EQ(q.front().id, 1);
  EXPECT_EQ(q.back().id, 3);
  EXPECT_EQ(q.back().name, "gamma");
}

TEST(QueueTest, LargeInterleavedOperationsPreserveOrder) {
  ds::queue<int> q;

  for (int i = 0; i < 1000; ++i) {
    q.push(i);
  }
  for (int i = 0; i < 500; ++i) {
    ASSERT_FALSE(q.empty());
    EXPECT_EQ(q.front(), i);
    q.pop();
  }
  for (int i = 1000; i < 1500; ++i) {
    q.push(i);
  }
  for (int expected = 500; expected < 1500; ++expected) {
    ASSERT_FALSE(q.empty());
    EXPECT_EQ(q.front(), expected);
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}
