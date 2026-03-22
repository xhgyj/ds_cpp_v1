#pragma once

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace ds {

template <typename T, typename Allocator = std::allocator<T>>
class vector {
 public:
  using value_type = T;
  using allocator_type = Allocator;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using reference = value_type&;
  using const_reference = const value_type&;
  using pointer = typename std::allocator_traits<allocator_type>::pointer;
  using const_pointer = typename std::allocator_traits<allocator_type>::const_pointer;
  using iterator = pointer;
  using const_iterator = const_pointer;

  vector() noexcept(std::is_nothrow_default_constructible_v<allocator_type>) = default;

  explicit vector(const allocator_type& alloc) noexcept : alloc_(alloc) {}

  explicit vector(size_type count, const T& value = T(), const allocator_type& alloc = allocator_type())
      : alloc_(alloc) {
    allocate_and_fill(count, value);
  }

  vector(std::initializer_list<T> init, const allocator_type& alloc = allocator_type()) : alloc_(alloc) {
    allocate_and_copy(init.begin(), init.size());
  }

  vector(const vector& other)
      : alloc_(std::allocator_traits<allocator_type>::select_on_container_copy_construction(other.alloc_)) {
    allocate_and_copy(other.data_, other.size_);
  }

  vector(vector&& other) noexcept
      : alloc_(std::move(other.alloc_)), data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  vector& operator=(const vector& other) {
    if (this == &other) {
      return *this;
    }
    vector tmp(other);
    swap(tmp);
    return *this;
  }

  vector& operator=(vector&& other) noexcept {
    if (this == &other) {
      return *this;
    }
    destroy_and_deallocate();
    alloc_ = std::move(other.alloc_);
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    return *this;
  }

  ~vector() { destroy_and_deallocate(); }

  void swap(vector& other) noexcept {
    using std::swap;
    if constexpr (std::allocator_traits<allocator_type>::propagate_on_container_swap::value) {
      swap(alloc_, other.alloc_);
    }
    swap(data_, other.data_);
    swap(size_, other.size_);
    swap(capacity_, other.capacity_);
  }

  reference operator[](size_type pos) noexcept { return data_[pos]; }
  const_reference operator[](size_type pos) const noexcept { return data_[pos]; }

  reference at(size_type pos) {
    if (pos >= size_) {
      throw std::out_of_range("ds::vector::at out of range");
    }
    return data_[pos];
  }

  const_reference at(size_type pos) const {
    if (pos >= size_) {
      throw std::out_of_range("ds::vector::at out of range");
    }
    return data_[pos];
  }

  reference front() { return data_[0]; }
  const_reference front() const { return data_[0]; }

  reference back() { return data_[size_ - 1]; }
  const_reference back() const { return data_[size_ - 1]; }

  pointer data() noexcept { return data_; }
  const_pointer data() const noexcept { return data_; }

  iterator begin() noexcept { return data_; }
  const_iterator begin() const noexcept { return data_; }
  const_iterator cbegin() const noexcept { return data_; }

  iterator end() noexcept { return data_ + size_; }
  const_iterator end() const noexcept { return data_ + size_; }
  const_iterator cend() const noexcept { return data_ + size_; }

  bool empty() const noexcept { return size_ == 0; }
  size_type size() const noexcept { return size_; }
  size_type capacity() const noexcept { return capacity_; }

  void clear() noexcept {
    destroy_range(data_, size_);
    size_ = 0;
  }

  void reserve(size_type new_cap) {
    if (new_cap <= capacity_) {
      return;
    }
    reallocate(new_cap);
  }

  void resize(size_type count) {
    if (count < size_) {
      destroy_range(data_ + count, size_ - count);
      size_ = count;
      return;
    }
    if (count > size_) {
      reserve(count);
      for (; size_ < count; ++size_) {
        std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_);
      }
    }
  }

  void resize(size_type count, const value_type& value) {
    if (count < size_) {
      destroy_range(data_ + count, size_ - count);
      size_ = count;
      return;
    }
    if (count > size_) {
      reserve(count);
      for (; size_ < count; ++size_) {
        std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_, value);
      }
    }
  }

  void push_back(const T& value) {
    ensure_capacity_for_one_more();
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_, value);
    ++size_;
  }

  void push_back(T&& value) {
    ensure_capacity_for_one_more();
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_, std::move(value));
    ++size_;
  }

  template <typename... Args>
  reference emplace_back(Args&&... args) {
    ensure_capacity_for_one_more();
    std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_, std::forward<Args>(args)...);
    ++size_;
    return back();
  }

  void pop_back() {
    if (size_ == 0) {
      return;
    }
    --size_;
    std::allocator_traits<allocator_type>::destroy(alloc_, data_ + size_);
  }

  iterator insert(const_iterator pos, const T& value) {
    return emplace(pos, value);
  }

  template <typename... Args>
  iterator emplace(const_iterator pos, Args&&... args) {
    size_type idx = static_cast<size_type>(pos - cbegin());
    if (idx > size_) {
      throw std::out_of_range("ds::vector::emplace invalid position");
    }

    if (size_ == capacity_) {
      size_type new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
      if (new_capacity <= size_) {
        new_capacity = size_ + 1;
      }

      pointer new_data = std::allocator_traits<allocator_type>::allocate(alloc_, new_capacity);
      size_type built = 0;
      try {
        for (size_type i = 0; i < idx; ++i, ++built) {
          std::allocator_traits<allocator_type>::construct(alloc_, new_data + i, std::move_if_noexcept(data_[i]));
        }
        std::allocator_traits<allocator_type>::construct(alloc_, new_data + idx, std::forward<Args>(args)...);
        ++built;
        for (size_type i = idx; i < size_; ++i, ++built) {
          std::allocator_traits<allocator_type>::construct(
              alloc_, new_data + i + 1, std::move_if_noexcept(data_[i]));
        }
      } catch (...) {
        destroy_range(new_data, built);
        std::allocator_traits<allocator_type>::deallocate(alloc_, new_data, new_capacity);
        throw;
      }

      destroy_and_deallocate();
      data_ = new_data;
      capacity_ = new_capacity;
      size_ = built;
      return begin() + idx;
    }

    if (idx == size_) {
      std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_, std::forward<Args>(args)...);
      ++size_;
      return begin() + idx;
    }

    std::allocator_traits<allocator_type>::construct(alloc_, data_ + size_, std::move(data_[size_ - 1]));
    for (size_type i = size_ - 1; i > idx; --i) {
      data_[i] = std::move(data_[i - 1]);
    }
    data_[idx] = value_type(std::forward<Args>(args)...);
    ++size_;
    return begin() + idx;
  }

  iterator erase(const_iterator pos) {
    size_type idx = static_cast<size_type>(pos - cbegin());
    if (idx >= size_) {
      return end();
    }
    for (size_type i = idx; i + 1 < size_; ++i) {
      data_[i] = std::move(data_[i + 1]);
    }
    pop_back();
    return begin() + idx;
  }

 private:
  allocator_type alloc_{};
  pointer data_ = nullptr;
  size_type size_ = 0;
  size_type capacity_ = 0;

  void ensure_capacity_for_one_more() {
    if (size_ < capacity_) {
      return;
    }
    const size_type new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    reallocate(new_capacity);
  }

  void allocate_and_fill(size_type count, const T& value) {
    if (count == 0) {
      return;
    }
    data_ = std::allocator_traits<allocator_type>::allocate(alloc_, count);
    capacity_ = count;
    size_type built = 0;
    try {
      for (; built < count; ++built) {
        std::allocator_traits<allocator_type>::construct(alloc_, data_ + built, value);
      }
      size_ = count;
    } catch (...) {
      destroy_range(data_, built);
      std::allocator_traits<allocator_type>::deallocate(alloc_, data_, capacity_);
      data_ = nullptr;
      size_ = 0;
      capacity_ = 0;
      throw;
    }
  }

  void allocate_and_copy(const T* src, size_type count) {
    if (count == 0) {
      return;
    }
    data_ = std::allocator_traits<allocator_type>::allocate(alloc_, count);
    capacity_ = count;
    size_type built = 0;
    try {
      for (; built < count; ++built) {
        std::allocator_traits<allocator_type>::construct(alloc_, data_ + built, src[built]);
      }
      size_ = count;
    } catch (...) {
      destroy_range(data_, built);
      std::allocator_traits<allocator_type>::deallocate(alloc_, data_, capacity_);
      data_ = nullptr;
      size_ = 0;
      capacity_ = 0;
      throw;
    }
  }

  void reallocate(size_type new_capacity) {
    pointer new_data = std::allocator_traits<allocator_type>::allocate(alloc_, new_capacity);
    size_type built = 0;
    try {
      for (; built < size_; ++built) {
        std::allocator_traits<allocator_type>::construct(alloc_, new_data + built, std::move_if_noexcept(data_[built]));
      }
    } catch (...) {
      destroy_range(new_data, built);
      std::allocator_traits<allocator_type>::deallocate(alloc_, new_data, new_capacity);
      throw;
    }

    destroy_range(data_, size_);
    if (data_ != nullptr) {
      std::allocator_traits<allocator_type>::deallocate(alloc_, data_, capacity_);
    }

    data_ = new_data;
    capacity_ = new_capacity;
  }

  void destroy_and_deallocate() noexcept {
    destroy_range(data_, size_);
    if (data_ != nullptr) {
      std::allocator_traits<allocator_type>::deallocate(alloc_, data_, capacity_);
      data_ = nullptr;
    }
    size_ = 0;
    capacity_ = 0;
  }

  void destroy_range(pointer ptr, size_type count) noexcept {
    for (size_type i = count; i > 0; --i) {
      std::allocator_traits<allocator_type>::destroy(alloc_, ptr + (i - 1));
    }
  }
};

}  // namespace ds
