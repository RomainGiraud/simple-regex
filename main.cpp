#include "StateMachine.h"

#include <fmt/base.h>

using namespace std;

int main()
{
  StateMachine sm = StateMachine::FromRegex("abc");
  sm.Print();

  auto test = [&sm](const std::string& str) {
    bool ok = sm.Run(str);
    fmt::println(";; string \"{}\" is {}", str, ok ? "valid" : "invalid");
  };
  test("ab");
  test("abc");
  test("abccc");

  return 0;
}
