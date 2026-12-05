#pragma once

#include <cassert>
#include <print>

template <typename Callable>
auto ExpectThrows(Callable&& call) -> void
{
  try {
    call();
    assert(false && "expected to throw but did not");
  } catch (...) {}
}

template <typename Callable>
auto Test(const char* name, Callable&& call) -> bool
{
  auto result = call();
  const char* result_message = result ? "PASS" : "FAIL";
  std::println("[{}] {}", result_message, name);
  return result;
}

template <typename... Tests>
auto Suite(const char* name, Tests... tests) -> void
{
    std::println("----------");
    std::println("{}", name);
    std::println("----------");

    auto pass = true;

    ([&] {
        auto result = Test(tests);
        if (!result) {
            pass = false;
        }
    }(), ...);

    std::println("----------");
    std::println("Result: {}", pass ? "PASS" : "FAIL");
}

