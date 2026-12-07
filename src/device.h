#pragma once

#include <climits>
#include <format>
#include <stdexcept>
#include <vector>

template <typename T>
concept FixedWidthInteger = std::same_as<T, uint8_t>
                         || std::same_as<T, uint16_t>
                         || std::same_as<T, uint32_t>
                         || std::same_as<T, uint64_t>;

/* An addressible memory device. */
class Device
{
protected:

  std::vector<uint8_t> mBytes;

public:

  Device(size_t numBytes)
    : mBytes(numBytes, 0)
  {}

  /* Read a fixed width integer value from the given address. Read bytes in
   * little-endian byte order. */
  template <FixedWidthInteger T>
  auto Read(size_t address) -> T
  {
    AssertInBounds(address, sizeof(T));
    if constexpr (std::same_as<T, uint8_t>) {
      return mBytes[address];
    } else {
      T value = 0;
      for (size_t i = 0; i < sizeof(T); ++i) {
        value |= static_cast<T>(mBytes[address + i]) << (i * CHAR_BIT);
      }
      return value;
    }
  }

  /* Write a fixed width integer value to the given address. Write bytes in
   * little-endian byte order. */
  template <FixedWidthInteger T>
  auto Write(size_t address, T value) -> void
  {
    AssertInBounds(address, sizeof(T));
    if constexpr (std::same_as<T, uint8_t>) {
      mBytes[address] = value;
    } else {
      for (size_t i = 0; i < sizeof(T); ++i) {
        uint8_t byte = static_cast<uint8_t>((value >> (i * CHAR_BIT)) & 0xFF);
        mBytes[address + i] = byte;
      }
    }
  }

  auto Size() const -> size_t
  {
    return mBytes.size();
  }

  ~Device() = default;
  Device(Device const&) = delete;
  Device(Device&&) = delete;
  Device& operator=(Device const&) = delete;
  Device& operator=(Device&&) = delete;

private:

  /* Throw if any part of the provided range falls outside of addressable
   * bounds. */
  auto AssertInBounds(size_t address, size_t size) -> void
  {
    if (address + size > mBytes.size()) {
      throw std::runtime_error(std::format("out of bounds access of {} bytes at address 0x{:02X}", address, size));
    }
  }

};
