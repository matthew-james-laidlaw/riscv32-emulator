#include <doctest.h>

#include <interval_map.h>

template <typename Key, typename Value>
class TestableIntervalMap: public IntervalMap<Key, Value>
{
public:

  auto GetData() -> std::map<Key, IntervalMapValue<Key, Value>>&
  {
    return this->mData;
  }

};

using ValueType = IntervalMapValue<size_t, int>;

TEST_CASE("IntervalMapTests.StartsEmpty")
{
  auto map = TestableIntervalMap<size_t, int>();
  CHECK(map.GetData().empty());
}

TEST_CASE("IntervalMapTests.InsertRangeValuePair")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(0, 10, 42);
  auto& data = map.GetData();
  CHECK_EQ(data.size(), 1u);
  CHECK_EQ(data.begin()->first, 0u);
  CHECK_EQ(data.begin()->second, ValueType{10, 42});
}

TEST_CASE("IntervalMapTests.InsertDecreasingRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  CHECK_THROWS(map.Insert(10, 5, 42));
}

TEST_CASE("IntervalMapTests.InsertRangeWithLengthZero")
{
  auto map = TestableIntervalMap<size_t, int>();
  CHECK_THROWS(map.Insert(10, 10, 42));
}

TEST_CASE("IntervalMapTests.InsertOverlappingRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(0, 10, 42);
  CHECK_THROWS(map.Insert(5, 15, 84));
}

TEST_CASE("IntervalMapTests.SelectKeyAtBeginningOfRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(10, 20, 42);
  auto selected = map.Select(10);
  CHECK_NE(selected, std::nullopt);
  CHECK_EQ(*selected, 42);
}

TEST_CASE("IntervalMapTests.SelectKeyAtEndOfRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(10, 20, 42);
  auto selected = map.Select(19);
  CHECK_NE(selected, std::nullopt);
  CHECK_EQ(*selected, 42);
}

TEST_CASE("IntervalMapTests.SelectKeyInMiddleOfRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(10, 20, 42);
  auto selected = map.Select(15);
  CHECK_NE(selected, std::nullopt);
  CHECK_EQ(*selected, 42);
}

TEST_CASE("IntervalMapTests.SelectKeyBeforeRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(10, 20, 42);
  auto selected = map.Select(9);
  CHECK_EQ(selected, std::nullopt);
}

TEST_CASE("IntervalMapTests.SelectKeyAfterRange")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(10, 20, 42);
  auto selected = map.Select(21);
  CHECK_EQ(selected, std::nullopt);
}

TEST_CASE("IntervalMapTests.SelectKeyInBetweenRanges")
{
  auto map = TestableIntervalMap<size_t, int>();
  map.Insert(10, 20, 42);
  map.Insert(22, 30, 42);
  auto selected = map.Select(21);
  CHECK_EQ(selected, std::nullopt);
}
