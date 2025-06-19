#include "StateMachine.h"

#include <fmt/base.h>

using namespace std;

int main()
{
  StateMachine sm;

  auto& s1 = sm.AddState("1");
  s1.AddTransition('a', std::string("2"));

  auto& s2 = sm.AddState("2");
  s2.AddTransition(Transition('b', "3"));

  auto& s3 = sm.AddState("3");
  s3.AddTransition('c', "4");

  auto& s4 = sm.AddState("4");
  s4.AddTransition('c', "4");

  sm.SetInitialState("1");
  sm.SetFinalStates({"3","4"});

  auto test = [&sm](const std::string& str) {
    bool ok = sm.Run(str);
    fmt::println(";; string \"{}\" is {}", str, ok ? "valid" : "invalid");
  };
  test("ab");
  test("abc");
  test("abccc");

  return 0;
}
