#include <cassert>
#include <map>
#include <print>
#include <stdexcept>

/** @brief A range of values.
 *  @details An interval is inclusive of it's lower bound and exclusive of it's
 *           upper bound. It must also be an increasing range with non-zero
 *           length, otherwise an exception will be thrown on construction.
 *  @tparam RangeType The data type of the interval bounds, must be ordered.
 */
template <typename RangeType>
class Interval
{
private:

	RangeType mBegin;
	RangeType mEnd;

public:

	Interval() = default;

	Interval(RangeType const& begin, RangeType const& end)
		: mBegin(begin), mEnd(end)
	{
		IsValidIntervalThrows(begin, end);
	}

	auto Begin() const -> RangeType const&
	{
		return mBegin;
	}

	auto End() const -> RangeType const&
	{
		return mEnd;
	}

private:

	auto IsValidIntervalThrows(RangeType const& begin, RangeType const& end) -> void
	{
		if (begin >= end) {
			throw std::runtime_error("invalid interval bounds");
		}
	}

};

template <typename KeyType, typename ValueType>
struct MappedInterval
{
	Interval<KeyType> interval;
	ValueType value;
};

/** @brief A generic container that maps a range of keys to each value, rather
 *         than one key per value.
 *  @tparam KeyType The data type of the interval bounds, must be ordered.
 *  @tparam ValueType The data type of the value to store for each interval.
 */
template <typename KeyType, typename ValueType>
class IntervalMap
{
protected:

	using IntervalType = Interval<KeyType>;
	using MappedType = MappedInterval<KeyType, ValueType>;
	using MapType = std::map<KeyType, MappedType>;

	MapType mIntervals;

public:

	auto Insert(IntervalType const& interval, ValueType const& value) -> void
	{
		CheckOverlap(interval);
		mIntervals[interval.Begin()] = MappedType{ interval, value };
	}

	auto Exists(IntervalType const& interval) -> bool
	{
		throw std::runtime_error("not implemented");
	}

	auto Lookup(IntervalType const& interval) -> ValueType
	{
		throw std::runtime_error("not implemented");
	}

	auto Update(IntervalType const& interval, ValueType const& value) -> void
	{
		throw std::runtime_error("not implemented");
	}

	auto Delete(IntervalType const& interval) -> void
	{
		throw std::runtime_error("not implemented");
	}

private:

	auto CheckOverlap(IntervalType const& interval) -> void
	{
		auto nextNearest = mIntervals.lower_bound(interval.Begin());

    bool hasNext = nextNearest != mIntervals.end();
		if (hasNext) {
      bool overlapsRight = interval.End() > nextNearest->second.interval.Begin();
      if (overlapsRight) {
		    throw std::runtime_error("overlapping interval");
      }
		}

		auto prevNearest = mIntervals.end();
		if (!mIntervals.empty()) {
      if (hasNext) {
        prevNearest = std::prev(nextNearest);
      } else {
        --prevNearest;
      }
		}

    bool hasPrev = prevNearest != mIntervals.begin();
		if (hasPrev) {
      bool overlapsLeft = interval.Begin() < prevNearest->second.interval.End();
      if (overlapsLeft) {
			  throw std::runtime_error("overlapping interval");
      }
		}
	}

};
