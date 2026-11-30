#include "stream.h"

#include <cassert>
#include <cstddef>

namespace dux {

void OStream::Write(void const* ptr, size_t byte_count) {
  assert(ptr);
  Write(static_cast<uint8_t const*>(ptr), byte_count);
}

void OStream::Write(uint8_t const* ptr, size_t size) {
  assert(ptr);
  while (size) {
    data_.push_back(*ptr);
    ptr++;
    size--;
  }
}

void OStream::Write(bool value) {
  static_assert(sizeof(bool) == 1);
  Write(&value, sizeof(value));
}

void OStream::Write(int8_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(uint8_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(int16_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(uint16_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(int32_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(uint32_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(int64_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(uint64_t value) {
  Write(&value, sizeof(value));
}

void OStream::Write(double value) {
  Write(&value, sizeof(value));
}

void OStream::Write(std::string const& string) {
  uint32_t size = static_cast<uint32_t>(string.size());
  Write(size);
  Write(string.data(), string.length());
}

std::vector<uint8_t> const& OStream::Data() const {
  return data_;
}

IStream::IStream(std::vector<uint8_t> const& data)
    : ptr_(data.data()), size_(data.size()), current_index_(0) {}

IStream::IStream(uint8_t const* ptr, size_t size)
    : ptr_(ptr), size_(size), current_index_(0) {
  assert(ptr);
}

bool IStream::Read(void* ptr, size_t byte_count) {
  assert(ptr);
  if (current_index_ + byte_count > size_) {
    memset(ptr, 0, byte_count);
    return false;
  }
  memcpy(ptr, ptr_ + current_index_, byte_count);
  current_index_ += byte_count;
  return true;
}

bool IStream::Read(bool& value) {
  static_assert(sizeof(bool) == 1);
  return Read(&value, sizeof(bool));
}

bool IStream::Read(int8_t& value) {
  return Read(&value, sizeof(int8_t));
}

bool IStream::Read(uint8_t& value) {
  return Read(&value, sizeof(uint8_t));
}
bool IStream::Read(int16_t& value) {
  return Read(&value, sizeof(int16_t));
}

bool IStream::Read(uint16_t& value) {
  return Read(&value, sizeof(uint16_t));
}

bool IStream::Read(int32_t& value) {
  return Read(&value, sizeof(int32_t));
}

bool IStream::Read(uint32_t& value) {
  return Read(&value, sizeof(uint32_t));
}

bool IStream::Read(int64_t& value) {
  return Read(&value, sizeof(int64_t));
}

bool IStream::Read(uint64_t& value) {
  return Read(&value, sizeof(uint64_t));
}

bool IStream::Read(double& value) {
  return Read(&value, sizeof(double));
}

bool IStream::Read(std::string& value) {
  // Longer strings are rejected.
  constexpr uint32_t kMaxStringSize = 32000;
  uint32_t size;
  if (!Read(size) || size >= kMaxStringSize) {
    return false;
  }
  if (current_index_ + size > size_) {
    return false;
  }
  // Copied straight from the stream: a 32KB buffer on the stack would be half
  // of the web build's stack.
  value.assign(reinterpret_cast<char const*>(ptr_ + current_index_), size);
  current_index_ += size;
  return true;
}

bool IStream::SkipBytes(size_t byte_count) {
  if (current_index_ + byte_count > size_) {
    return false;
  }
  current_index_ += byte_count;
  return true;
}

bool IStream::IsAtEnd() {
  return current_index_ == size_;
}

}  // namespace dux
