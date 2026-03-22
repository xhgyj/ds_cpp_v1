#pragma once

#include <cstddef>
#include <utility>

#include "ds/linear/deque.hpp"

namespace ds {

template <typename T, typename Container = ds::deque<T>>
class queue {
 public:
  using value_type = T;
  using container_type = Container;
  using size_type = std::size_t;

  queue() = default;
  explicit queue(const container_type& cont) : c_(cont) {}
  explicit queue(container_type&& cont) : c_(std::move(cont)) {}

  bool empty() const noexcept { return c_.empty(); }
  size_type size() const noexcept { return c_.size(); }

  value_type& front() { return c_.front(); }
  const value_type& front() const { return c_.front(); }

  value_type& back() { return c_.back(); }
  const value_type& back() const { return c_.back(); }

  void push(const value_type& value) { c_.push_back(value); }
  void push(value_type&& value) { c_.push_back(std::move(value)); }

  template <typename... Args>
  value_type& emplace(Args&&... args) {
    return c_.emplace_back(std::forward<Args>(args)...);
  }

  void pop() { c_.pop_front(); }

  const container_type& container() const noexcept { return c_; }

 private:
  container_type c_{};
};

}  // namespace ds
