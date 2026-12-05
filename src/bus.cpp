#include <format>
#include <map>
#include <memory>
#include <stdexcept>

class Device
{
public:

  auto Size() const -> size_t
  {
    return 0;
  }

};

class Bus
{
private:

  std::map<size_t, std::shared_ptr<Device>> mDevices;

public:

  auto Attach(std::shared_ptr<Device> device, size_t start) -> void
  {
    auto upperBound = mDevices.upper_bound(start);
    bool hasUpperBound = upperBound != mDevices.begin();
    if (hasUpperBound) {
      bool overlaps = start + device->Size() >= upperBound->first;
      if (overlaps) {
        throw std::runtime_error(std::format("attempting to attach device of size {} bytes at 0x{:08X} which overlaps with the already attached device at 0x{:08X}",
                                             device->Size(), start, upperBound->first));
      }
    }

    bool overruns = std::numeric_limits<size_t>::max() - device->Size() < start;
    if (overruns) {
      throw std::runtime_error(std::format("attempting to attach device of size {} bytes at 0x{:08X} which overruns the addressible space of this machine [0x0..0x{:08X}]",
                                           device->Size(), start, std::numeric_limits<size_t>::max()));
    }

    mDevices[start] = device;
  }

  template <typename T>
  auto Read(size_t virtualAddress) -> T
  {
    auto [baseAddress, device] = GetMappedDevice(virtualAddress);
    return device.Read<T>(virtualAddress - baseAddress);
  }

  template <typename T>
  auto Write(size_t virtualAddress, T value) -> void
  {
    auto [baseAddress, device] = GetMappedDevice(virtualAddress);
    device.Write<T>(virtualAddress - baseAddress, value);
  }

private:

  /* Return the device (and its base address) who's physical address space is mapped at the provided virtual address, if one exists. */
  auto GetMappedDevice(size_t virtualAddress) -> std::pair<size_t, std::shared_ptr<Device>>
  {
    auto lowerBound = mDevices.lower_bound(virtualAddress);
    auto hasLowerBound = lowerBound != mDevices.begin();
    if (!hasLowerBound) {
      throw std::runtime_error(std::format("attempting to access virtual address 0x{:08X} which has no mapped devices", virtualAddress));
    }
    if (lowerBound->first + lowerBound->second->Size() < virtualAddress) {
      throw std::runtime_error(std::format("attempting to access virtual address 0x{:08X} which has no mapped devices", virtualAddress));
    }
    return { lowerBound->first, lowerBound->second };
  }

};

auto main() -> int
{
  return 0;
}

