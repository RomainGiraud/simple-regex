#include "StateMachine.h"

#include <fmt/base.h>

using namespace std;

int main()
{
  // StateMachine sm = StateMachine::FromRegex("ab");
  StateMachine sm = StateMachine::FromRegex("| abc abd");
  sm.Print();

  auto test = [&sm](const std::string& str) {
    bool ok = sm.Run(str);
    fmt::println(";; string \"{}\" is {}", str, ok ? "valid" : "invalid");
  };
  test("a");
  test("ab");
  test("abc");
  test("abd");
  test("abccc");

  return 0;
}
