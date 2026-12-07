#include <doctest.h>

#include <bus.h>

class TestableBus : public Bus
{
public:

  using Bus::Bus;

  auto GetDevices() -> std::map<size_t, std::shared_ptr<Device>>&
  {
    return mDevices;
  }

};

//TEST_CASE("BusTests.")
