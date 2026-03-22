#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace ds {

template <typename T, typename Allocator = std::allocator<T>>
class deque {
 public:
  using value_type = T;
  using allocator_type = Allocator;
  using size_type = std::size_t;
  using reference = value_type&;
  using const_reference = const value_type&;

  deque() noexcept(std::is_nothrow_default_constructible_v<allocator_type>) = default;

  explicit deque(const allocator_type& alloc) noexcept : alloc_(alloc) {}

  deque(const deque& other)
      : alloc_(std::allocator_traits<allocator_type>::select_on_container_copy_construction(other.alloc_)) {
    copy_from(other);
  }

  deque(deque&& other) noexcept
      : alloc_(std::move(other.alloc_)),
        data_(other.data_),
        capacity_(other.capacity_),
        size_(other.size_),
        head_(other.head_) {
    other.data_ = nullptr;
    other.capacity_ = 0;
    other.size_ = 0;
    other.head_ = 0;
  }

  deque& operator=(const deque& other) {
    if (this == &other) {
      return *this;
    }
    deque tmp(other);
    swap(tmp);
    return *this;
  }

  deque& operator=(deque&& other) noexcept {
    if (this == &other) {
      return *this;
    }
    destroy_and_deallocate();
    alloc_ = std::move(other.alloc_);
    data_ = other.data_;
    capacity_ = other.capacity_;
    size_ = other.size_;
    head_ = other.head_;

    other.data_ = nullptr;
    other.capacity_ = 0;
    other.size_ = 0;
    other.head_ = 0;
    return *this;
  }

  ~deque() { destroy_and_deallocate(); }

  void swap(deque& other) noexcept {
    using std::swap;
    if constexpr (std::allocator_traits<allocator_type>::propagate_on_container_swap::value) {
      swap(alloc_, other.alloc_);
    }
    swap(data_, other.data_);
    swap(capacity_, other.capacity_);
    swap(size_, other.size_);
    swap(head_, other.head_);
  }

  bool empty() const noexcept { return size_ == 0; }
  size_type size() const noexcept { return size_; }

  reference front() { return data_[head_]; }
  const_reference front() const { return data_[head_]; }

  reference back() { return data_[physical_index(size_ - 1)]; }
  const_reference back() const { return data_[physical_index(size_ - 1)]; }

  reference operator[](size_type pos) { return data_[physical_index(pos)]; }
  const_reference operator[](size_type pos) const { return data_[physical_index(pos)]; }

  reference at(size_type pos) {
    if (pos >= size_) {
      throw std::out_of_range("ds::deque::at out of range");
    }
    return (*this)[pos];
  }

  const_reference at(size_type pos) const {
    if (pos >= size_) {
      throw std::out_of_range("ds::deque::at out of range");
    }
    return (*this)[pos];
  }

  void clear() noexcept {
    for (size_type i = 0; i < size_; ++i) {
      std::allocator_traits<allocator_type>::destroy(alloc_, data_ + physical_index(i));
    }
    size_ = 0;
    head_ = 0;
  }

  void push_back(const T& value) {
    ensure_capacity_for_one_more();
    const size_type tail = physical_index(size_);
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + tail, value);
    ++size_;
  }

  void push_back(T&& value) {
    ensure_capacity_for_one_more();
    const size_type tail = physical_index(size_);
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + tail, std::move(value));
    ++size_;
  }

  template <typename... Args>
  reference emplace_back(Args&&... args) {
    ensure_capacity_for_one_more();
    const size_type tail = physical_index(size_);
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + tail, std::forward<Args>(args)...);
    ++size_;
    return back();
  }

  void push_front(const T& value) {
    ensure_capacity_for_one_more();
    head_ = (head_ + capacity_ - 1) % capacity_;
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + head_, value);
    ++size_;
  }

  void push_front(T&& value) {
    ensure_capacity_for_one_more();
    head_ = (head_ + capacity_ - 1) % capacity_;
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + head_, std::move(value));
    ++size_;
  }

  template <typename... Args>
  reference emplace_front(Args&&... args) {
    ensure_capacity_for_one_more();
    head_ = (head_ + capacity_ - 1) % capacity_;
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + head_, std::forward<Args>(args)...);
    ++size_;
    return front();
  }

  void pop_back() {
    if (size_ == 0) {
      return;
    }
    const size_type tail = physical_index(size_ - 1);
    std::allocator_traits<allocator_type>::destroy(alloc_, data_ + tail);
    --size_;
    if (size_ == 0) {
      head_ = 0;
    }
  }

  void pop_front() {
    if (size_ == 0) {
      return;
    }
    std::allocator_traits<allocator_type>::destroy(alloc_, data_ + head_);
    --size_;
    if (size_ == 0) {
      head_ = 0;
      return;
    }
    head_ = (head_ + 1) % capacity_;
  }

 private:
  allocator_type alloc_{};
  using pointer = typename std::allocator_traits<allocator_type>::pointer;
  pointer data_ = nullptr;
  size_type capacity_ = 0;
  size_type size_ = 0;
  size_type head_ = 0;

  size_type physical_index(size_type logical_pos) const noexcept { return (head_ + logical_pos) % capacity_; }

  void ensure_capacity_for_one_more() {
    if (size_ < capacity_) {
      return;
    }
    const size_type new_capacity = capacity_ == 0 ? 4 : capacity_ * 2;
    reallocate(new_capacity);
  }

  void reallocate(size_type new_capacity) {
    pointer new_data = std::allocator_traits<allocator_type>::allocate(alloc_, new_capacity);
    size_type built = 0;
    try {
      for (; built < size_; ++built) {
        std::allocator_traits<allocator_type>::construct(
            alloc_, new_data + built, std::move_if_noexcept(data_[physical_index(built)]));
      }
    } catch (...) {
      for (size_type i = 0; i < built; ++i) {
        std::allocator_traits<allocator_type>::destroy(alloc_, new_data + i);
      }
      std::allocator_traits<allocator_type>::deallocate(alloc_, new_data, new_capacity);
      throw;
    }

    destroy_and_deallocate();
    data_ = new_data;
    capacity_ = new_capacity;
    size_ = built;
    head_ = 0;
  }

  void copy_from(const deque& other) {
    if (other.size_ == 0) {
      return;
    }
    data_ = std::allocator_traits<allocator_type>::allocate(alloc_, other.capacity_);
    capacity_ = other.capacity_;
    size_type built = 0;
    try {
      for (; built < other.size_; ++built) {
        std::allocator_traits<allocator_type>::construct(alloc_, data_ + built, other[built]);
      }
    } catch (...) {
      for (size_type i = 0; i < built; ++i) {
        std::allocator_traits<allocator_type>::destroy(alloc_, data_ + i);
      }
      std::allocator_traits<allocator_type>::deallocate(alloc_, data_, capacity_);
      data_ = nullptr;
      capacity_ = 0;
      throw;
    }
    size_ = other.size_;
    head_ = 0;
  }

  void destroy_and_deallocate() noexcept {
    if (data_ == nullptr) {
      size_ = 0;
      capacity_ = 0;
      head_ = 0;
      return;
    }
    clear();
    std::allocator_traits<allocator_type>::deallocate(alloc_, data_, capacity_);
    data_ = nullptr;
    capacity_ = 0;
    head_ = 0;
  }
};

}  // namespace ds
