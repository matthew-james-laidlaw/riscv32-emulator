#include <doctest.h>

#include <memory.h>

#include <algorithm>

class TestableMemory : public Memory
{
public:

  using Memory::Memory;

  auto GetBytes() -> std::vector<uint8_t>&
  {
    return mBytes;
  }

};

TEST_CASE("MemoryTests.MemoryIsZeroInitialized")
{
  auto memory = TestableMemory(128);
  auto& bytes = memory.GetBytes();
  CHECK_EQ(bytes.size(), 128u);
  auto zeroed = std::ranges::all_of(bytes, [](auto n) { return n == 0; });
  CHECK(zeroed);
}

TEST_CASE("MemoryTests.SingleByteRead")
{
  auto memory = TestableMemory(128);
  memory.GetBytes()[0] = 0x12;
  CHECK_EQ(memory.Read<uint8_t>(0), 0x12);
}

TEST_CASE("MemoryTests.SinglByteWrite")
{
  auto memory = TestableMemory(128);
  memory.Write<uint8_t>(0, 0x12);
  CHECK_EQ(memory.GetBytes()[0], 0x12);
}

TEST_CASE("MemoryTests.MultiByteRead")
{
  auto memory = TestableMemory(128);
  auto& bytes = memory.GetBytes();
  bytes[0] = 0x78;
  bytes[1] = 0x56;
  bytes[2] = 0x34;
  bytes[3] = 0x12;
  CHECK_EQ(memory.Read<uint64_t>(0), 0x12345678u);
}

TEST_CASE("MemoryTests.MultiByteWrite")
{
  auto memory = TestableMemory(128);
  memory.Write<uint64_t>(0, 0x12345678);
  auto& bytes = memory.GetBytes();
  CHECK_EQ(bytes[0], 0x78);
  CHECK_EQ(bytes[1], 0x56);
  CHECK_EQ(bytes[2], 0x34);
  CHECK_EQ(bytes[3], 0x12);
}

TEST_CASE("MemoryTests.OutOfBoundsAccess")
{
  auto memory = TestableMemory(128);

  CHECK_THROWS(memory.Read<uint8_t>(128));
  CHECK_THROWS(memory.Read<uint16_t>(127));
  CHECK_THROWS(memory.Read<uint32_t>(125));
  CHECK_THROWS(memory.Read<uint64_t>(121));

  CHECK_THROWS(memory.Write<uint8_t>(128, 0));
  CHECK_THROWS(memory.Write<uint16_t>(127, 0));
  CHECK_THROWS(memory.Write<uint32_t>(125, 0));
  CHECK_THROWS(memory.Write<uint64_t>(121, 0));
}

