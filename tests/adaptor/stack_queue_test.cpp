#include <gtest/gtest.h>

#include "ds/adaptor/queue.hpp"
#include "ds/adaptor/stack.hpp"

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
