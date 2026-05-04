#pragma once

#include <cstddef>
#include <utility>

#include "ds/linear/deque.hpp"

namespace ds
{

  template <typename T, typename Container = ds::deque<T>>
  class queue
  {
  public:
    using value_type = T;
    using container_type = Container;
    using size_type = std::size_t;
    using reference = value_type &;
    using const_reference = const value_type &;
    // 默认构造函数
    queue() = default;
    // 拷贝构造函数
    queue(const queue &other) : container_(other.container_) {}
    // 移动构造函数
    queue(queue &&other) noexcept : container_(std::move(other.container_)) {}
    // 判空
    bool empty() const noexcept
    {
      return container_.empty();
    }
    // 大小
    size_type size() const noexcept
    {
      return container_.size();
    }
    value_type &front()
    {
      return container_.front();
    }
    const value_type &front() const
    {
      return container_.front();
    }
    value_type &back()
    {
      return container_.back();
    }
    const value_type &back() const
    {
      return container_.back();
    }
    void push(const value_type &value)
    {
      container_.push_back(value);
    }
    void push(value_type &&value)
    {
      container_.push_back(std::move(value));
    }
    template <typename... Args>
    value_type &emplace(Args &&...args)
    {
      return container_.emplace_back(std::forward<Args>(args)...);
    }

    void pop()
    {
      container_.pop_front();
    }
    const container_type &container() const noexcept { return container_; }

  private:
    container_type container_{};
  };

} // namespace ds
