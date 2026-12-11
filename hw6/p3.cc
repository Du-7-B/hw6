#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <algorithm>
#include <ostream>
#include <cstddef>
#include <stdexcept>
#include <iterator>
#include <memory>
#include <type_traits>
#include <utility>

template <typename T>
class Dynarray {
  static_assert(!std::is_reference_v<T>, "Dynarray cannot store references");
  static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>,
                "Dynarray cannot store const or volatile elements");
public:
  using size_type = std::size_t;
  using value_type = T;
  using pointer = value_type *;
  using reference = value_type &;
  using const_pointer = const value_type *;
  using const_reference = const value_type &;
  using iterator = pointer;
  using const_iterator = const_pointer;
  using difference_type = std::ptrdiff_t;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
  size_type len;
  pointer ptr;

  void clr() {
    if (ptr != nullptr) {
      std::destroy_n(ptr, len);
      std::allocator<value_type>{}.deallocate(ptr, len);
      ptr = nullptr;
      len = 0;
    }
  }

public:
  Dynarray() : len(0), ptr(nullptr) {}

  explicit Dynarray(size_type num)
      : len(num), ptr(len ? std::allocator<value_type>{}.allocate(len) : nullptr) {
    try {
      if (len != 0)
        std::uninitialized_value_construct_n(ptr, len);
    } catch (...) {
      std::allocator<value_type>{}.deallocate(ptr, len);
      throw;
    }
  }

  Dynarray(size_type num, const_reference val) : Dynarray(num) {
    for (size_type idx = 0; idx < len; ++idx)
      ptr[idx] = val;
  }

  template <typename It,
            typename = std::enable_if_t<std::is_base_of_v<
                std::forward_iterator_tag,
                typename std::iterator_traits<It>::iterator_category>>>
  Dynarray(It beg, It end) : Dynarray(std::distance(beg, end)) {
    for (size_type idx = 0; idx < len; ++idx, ++beg)
      ptr[idx] = *beg;
  }

  Dynarray(const Dynarray &arr)
      : len(arr.len),
        ptr(len ? std::allocator<value_type>{}.allocate(len) : nullptr) {
    try {
      if (len != 0)
        std::uninitialized_copy(arr.begin(), arr.end(), ptr);
    } catch (...) {
      std::allocator<value_type>{}.deallocate(ptr, len);
      throw;
    }
  }

  Dynarray(Dynarray &&arr) noexcept : len(arr.len), ptr(arr.ptr) {
    arr.len = 0;
    arr.ptr = nullptr;
  }

  Dynarray &operator=(const Dynarray &arr) {
    if (this != &arr) {
      Dynarray tmp(arr);
      std::swap(ptr, tmp.ptr);
      std::swap(len, tmp.len);
    }
    return *this;
  }

  Dynarray &operator=(Dynarray &&arr) noexcept {
    if (this != &arr) {
      clr();
      ptr = arr.ptr;
      len = arr.len;
      arr.ptr = nullptr;
      arr.len = 0;
    }
    return *this;
  }

  ~Dynarray() {
    clr();
  }

  size_type size() const {
    return len;
  }

  bool empty() const {
    return len == 0;
  }

  reference at(size_type idx) {
    if (idx >= len)
      throw std::out_of_range{"Dynarray index out of range!"};
    return ptr[idx];
  }

  const_reference at(size_type idx) const {
    if (idx >= len)
      throw std::out_of_range{"Dynarray index out of range!"};
    return ptr[idx];
  }

  reference operator[](size_type idx) {
    return ptr[idx];
  }

  const_reference operator[](size_type idx) const {
    return ptr[idx];
  }

  iterator begin() {
    return ptr;
  }

  const_iterator begin() const {
    return ptr;
  }

  const_iterator cbegin() const {
    return ptr;
  }

  iterator end() {
    return len ? ptr + len : ptr;
  }

  const_iterator end() const {
    return len ? ptr + len : ptr;
  }

  const_iterator cend() const {
    return end();
  }

  reverse_iterator rbegin() {
    return reverse_iterator(end());
  }

  const_reverse_iterator rbegin() const {
    return const_reverse_iterator(end());
  }

  const_reverse_iterator crbegin() const {
    return const_reverse_iterator(end());
  }

  reverse_iterator rend() {
    return reverse_iterator(begin());
  }

  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin());
  }

  const_reverse_iterator crend() const {
    return const_reverse_iterator(begin());
  }

  bool operator<(const Dynarray &arr) const {
    return std::lexicographical_compare(begin(), end(), arr.begin(), arr.end());
  }

  bool operator==(const Dynarray &arr) const {
    return std::equal(begin(), end(), arr.begin(), arr.end());
  }

  bool operator!=(const Dynarray &arr) const {
    return !(*this == arr);
  }

  bool operator>(const Dynarray &arr) const {
    return arr < *this;
  }

  bool operator<=(const Dynarray &arr) const {
    return !(arr < *this);
  }

  bool operator>=(const Dynarray &arr) const {
    return !(*this < arr);
  }

  friend std::ostream &operator<<(std::ostream &out, const Dynarray &arr) {
    out << '[';
    for (size_type idx = 0; idx < arr.len; ++idx) {
      if (idx != 0)
        out << ", ";
      out << arr.ptr[idx];
    }
    return out << ']';
  }
};

template <typename It>
Dynarray(It, It) -> Dynarray<typename std::iterator_traits<It>::value_type>;

#endif
