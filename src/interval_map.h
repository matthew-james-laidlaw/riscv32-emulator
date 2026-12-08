#pragma once

#include <format>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>

template <typename Key, typename Value>
struct IntervalMapValue
{
  Key stop;
  Value value;
};

template <typename K, typename V>
auto operator==(IntervalMapValue<K, V> const& lhs, IntervalMapValue<K, V> const& rhs) -> bool
{
  return lhs.stop == rhs.stop && lhs.value == rhs.value;
}

template <typename Key, typename Value>
class IntervalMap
{
protected:

  std::map<Key, IntervalMapValue<Key, Value>> mData;

public:

  auto Insert(Key start, Key stop, Value value) -> void
  {
    if (mData.contains(start)) {
      throw std::runtime_error(std::format(
          "invalid range [{}..{}], overlaps with an existing range [{}..{}]",
          start, stop, start, mData.at(start).stop));
    }

    if (stop <= start) {
      throw std::runtime_error(std::format(
        "invalid range [{}..{}], must have a minimum length of 1, and must be increasing",
        start, stop));
    }

    auto lowerBound = mData.lower_bound(start);
    bool hasLowerBound = lowerBound != mData.end();
    if (hasLowerBound) {
      bool overlaps = stop >= lowerBound->first;
      if (overlaps) {
        throw std::runtime_error(std::format(
          "invalid range [{}..{}], overlaps with an existing range [{}..{}]",
          start, stop, lowerBound->first, lowerBound->second.stop));
      }
    }

    mData[start] = { stop, std::move(value) };
  }

  auto Select(Key key) -> std::optional<Value>
  {
    if (mData.contains(key)) {
      return mData.at(key).value;
    }

    auto lowerBound = mData.lower_bound(key);
    auto hasLowerBound = lowerBound != mData.begin();

    if (!hasLowerBound) {
      return std::nullopt;
    }

    --lowerBound;

    if (lowerBound->second.stop < key) {
      return std::nullopt;
    }

    return lowerBound->second.value;
  }

};
