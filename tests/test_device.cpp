#include <doctest.h>

#include <device.h>

#include <algorithm>

class TestableDevice : public Device
{
public:

  using Device::Device;

  auto GetBytes() -> std::vector<uint8_t>&
  {
    return mBytes;
  }

};

TEST_CASE("DeviceTests.DeviceIsZeroInitialized")
{
  auto memory = TestableDevice(128);
  CHECK_EQ(memory.Size(), 128u);
  auto zeroed = std::ranges::all_of(memory.GetBytes(), [](auto n) { return n == 0; });
  CHECK(zeroed);
}

TEST_CASE("DeviceTests.SingleByteRead")
{
  auto memory = TestableDevice(128);
  memory.GetBytes()[0] = 0x12;
  CHECK_EQ(memory.Read<uint8_t>(0), 0x12);
}

TEST_CASE("DeviceTests.SinglByteWrite")
{
  auto memory = TestableDevice(128);
  memory.Write<uint8_t>(0, 0x12);
  CHECK_EQ(memory.GetBytes()[0], 0x12);
}

TEST_CASE("DeviceTests.MultiByteRead")
{
  auto memory = TestableDevice(128);
  auto& bytes = memory.GetBytes();
  bytes[0] = 0x78;
  bytes[1] = 0x56;
  bytes[2] = 0x34;
  bytes[3] = 0x12;
  CHECK_EQ(memory.Read<uint64_t>(0), 0x12345678u);
}

TEST_CASE("DeviceTests.MultiByteWrite")
{
  auto memory = TestableDevice(128);
  memory.Write<uint64_t>(0, 0x12345678);
  auto& bytes = memory.GetBytes();
  CHECK_EQ(bytes[0], 0x78);
  CHECK_EQ(bytes[1], 0x56);
  CHECK_EQ(bytes[2], 0x34);
  CHECK_EQ(bytes[3], 0x12);
}

TEST_CASE("DeviceTests.OutOfBoundsAccess")
{
  auto memory = TestableDevice(128);

  CHECK_THROWS(memory.Read<uint8_t>(128));
  CHECK_THROWS(memory.Read<uint16_t>(127));
  CHECK_THROWS(memory.Read<uint32_t>(125));
  CHECK_THROWS(memory.Read<uint64_t>(121));

  CHECK_THROWS(memory.Write<uint8_t>(128, 0));
  CHECK_THROWS(memory.Write<uint16_t>(127, 0));
  CHECK_THROWS(memory.Write<uint32_t>(125, 0));
  CHECK_THROWS(memory.Write<uint64_t>(121, 0));
}
