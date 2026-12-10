#include <doctest.h>

#include <interval_map.h>

template <typename KeyType, typename ValueType>
class TestableIntervalMap : public IntervalMap<KeyType, ValueType>
{
public:

	using typename IntervalMap<KeyType, ValueType>::MapType;
  using IntervalMap<KeyType, ValueType>::IntervalMap;

	auto GetIntervals() const -> MapType const&
	{
		return this->mIntervals;
	}

};

TEST_CASE("IntervalMapTests.InsertTrivial")
{
	// |-----------------|
	// 	     ^^^^^^^
	// 	     x-----x

	auto map = TestableIntervalMap<size_t, int>();

	map.Insert({ 10, 20 }, 1);
	REQUIRE_EQ(map.GetIntervals().size(), 1u);

	auto it = map.GetIntervals().begin();
	CHECK_EQ(it->second.value, 1);

	auto interval = it->second.interval;
	CHECK_EQ(interval.Begin(), 10u);
	CHECK_EQ(interval.End(), 20u);
}

TEST_CASE("IntervalMapTests.InsertLeft")
{
	// |-----o=====o-----|
	//   ^^^
	//   x-x

	auto map = TestableIntervalMap<size_t, int>();

	map.Insert({ 10, 20 }, 1);
	map.Insert({ 5, 7 }, 2);

	REQUIRE_EQ(map.GetIntervals().size(), 2u);

	auto firstIt = map.GetIntervals().begin();
	CHECK_EQ(firstIt->second.value, 2);

	auto firstInterval = firstIt->second.interval;
	CHECK_EQ(firstInterval.Begin(), 5u);
	CHECK_EQ(firstInterval.End(), 7u);

	auto secondIt = std::next(firstIt);
	REQUIRE(secondIt != map.GetIntervals().end());
	CHECK_EQ(secondIt->second.value, 1);

	auto secondInterval = secondIt->second.interval;
	CHECK_EQ(secondInterval.Begin(), 10u);
	CHECK_EQ(secondInterval.End(), 20u);
}

TEST_CASE("IntervalMapTests.InsertRight")
{
	// |-----o=====o-----|
	// 			     ^^^
	// 			     x-x

	auto map = TestableIntervalMap<size_t, int>();

	map.Insert({ 10, 20 }, 1);
	map.Insert({ 23, 25 }, 2);

	REQUIRE_EQ(map.GetIntervals().size(), 2u);

	auto firstIt = map.GetIntervals().begin();
	CHECK_EQ(firstIt->second.value, 1);

	auto firstInterval = firstIt->second.interval;
	CHECK_EQ(firstInterval.Begin(), 10u);
	CHECK_EQ(firstInterval.End(), 20u);

	auto secondIt = std::next(firstIt);
	REQUIRE(secondIt != map.GetIntervals().end());
	CHECK_EQ(secondIt->second.value, 2);

	auto secondInterval = secondIt->second.interval;
	CHECK_EQ(secondInterval.Begin(), 23u);
	CHECK_EQ(secondInterval.End(), 25u);
}

TEST_CASE("IntervalMapTests.InsertInner")
{
	// |--o===o---o===o--|
	// 		     ^^^
	// 		     x-x

	auto map = TestableIntervalMap<size_t, int>();

	map.Insert({ 10, 20 }, 1);
	map.Insert({ 30, 40 }, 2);
	map.Insert({ 23, 27 }, 3);

	REQUIRE_EQ(map.GetIntervals().size(), 3u);

	auto firstIt = map.GetIntervals().begin();
	CHECK_EQ(firstIt->second.value, 1);

	auto firstInterval = firstIt->second.interval;
	CHECK_EQ(firstInterval.Begin(), 10u);
	CHECK_EQ(firstInterval.End(), 20u);

	auto secondIt = std::next(firstIt);
	REQUIRE(secondIt != map.GetIntervals().end());
	CHECK_EQ(secondIt->second.value, 3);

	auto secondInterval = secondIt->second.interval;
	CHECK_EQ(secondInterval.Begin(), 23u);
	CHECK_EQ(secondInterval.End(), 27u);

	auto thirdIt = std::next(secondIt);
	REQUIRE(thirdIt != map.GetIntervals().end());
	CHECK_EQ(thirdIt->second.value, 2);

	auto thirdInterval = thirdIt->second.interval;
	CHECK_EQ(thirdInterval.Begin(), 30u);
	CHECK_EQ(thirdInterval.End(), 40u);
}

TEST_CASE("IntervalMapTests.OverlapRight")
{
	// |-----o=====o-----|
	//    ^^^^^^^
	//    x-----x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);

	auto overlap = Interval<size_t>(5, 15);
	CHECK_THROWS(map.Insert(overlap, 0));
}

TEST_CASE("IntervalMapTests.OverlapLeft")
{
	// |-----o=====o-----|
	// 		      ^^^^^^^
	// 		      x-----x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);

	auto overlap = Interval<size_t>(15, 25);
	CHECK_THROWS(map.Insert(overlap, 0));
}

TEST_CASE("IntervalMapTests.OverlapOuter")
{
	// |-----o=====o-----|
	// 	    ^^^^^^^^^
	// 	    x-------x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);

	auto overlap = Interval<size_t>(5, 25);
	CHECK_THROWS(map.Insert(overlap, 0));
}

TEST_CASE("IntervalMapTests.OverlapInner")
{
	// |-----o=====o-----|
	// 	      ^^^^^
	// 	      x---x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);

	auto overlap = Interval<size_t>(11, 19);
	CHECK_THROWS(map.Insert(overlap, 0));
}

TEST_CASE("IntervalMapTests.OverlapSpanning")
{
	// |---o===o---o===o---|
	// 	     ^^^^^^^^^
	// 	     x-------x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);
	map.Insert({ 30, 40 }, 0);

	auto overlap = Interval<size_t>(15, 35);
	CHECK_THROWS(map.Insert(overlap, 0));
}

TEST_CASE("IntervalMapTests.InclusiveOnLeftBound")
{
	// |-------o===o---|
	// 	   ^^^^^
	// 	   x---x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);

	auto adjacent = Interval<size_t>(5, 10);
	CHECK_NOTHROW(map.Insert(adjacent, 0));
}

TEST_CASE("IntervalMapTests.InclusiveOnRightBound")
{
	// |---o===o--------|
	// 	       ^^^^^
	// 	       x---x

	auto map = IntervalMap<size_t, int>();
	map.Insert({ 10, 20 }, 0);

	auto adjacent = Interval<size_t>(20, 25);
	CHECK_NOTHROW(map.Insert(adjacent, 0));
}

TEST_CASE("IntervalMapTests.InvalidIntervalBounds")
{
	CHECK_THROWS(Interval<size_t>(10, 10));
	CHECK_THROWS(Interval<size_t>(10, 5));
}
