#pragma once

#include <cstddef>
#include <utility>

#include "ds/linear/deque.hpp"

namespace ds {

template <typename T, typename Container = ds::deque<T>>
class stack {
 public:
  using value_type = T;
  using container_type = Container;
  using size_type = std::size_t;

  stack() = default;
  explicit stack(const container_type& cont) : c_(cont) {}
  explicit stack(container_type&& cont) : c_(std::move(cont)) {}

  bool empty() const noexcept { return c_.empty(); }
  size_type size() const noexcept { return c_.size(); }

  value_type& top() { return c_.back(); }
  const value_type& top() const { return c_.back(); }

  void push(const value_type& value) { c_.push_back(value); }
  void push(value_type&& value) { c_.push_back(std::move(value)); }

  template <typename... Args>
  value_type& emplace(Args&&... args) {
    return c_.emplace_back(std::forward<Args>(args)...);
  }

  void pop() { c_.pop_back(); }

  const container_type& container() const noexcept { return c_; }

 private:
  container_type c_{};
};

}  // namespace ds
