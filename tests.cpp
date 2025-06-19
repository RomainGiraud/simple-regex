#include <gtest/gtest.h>

#include <fmt/format.h>

#include "StateMachine.h"

struct RegexParam
{
  std::string string;
  bool result;

  constexpr RegexParam(const std::string& str, bool res)
    : string(str), result(res) {}

  friend std::ostream& operator<<(std::ostream& os, const RegexParam& param)
  {
    return os << fmt::format("RegexParam{{{}, {}}}", param.string, param.result ? "true" : "false");
  }
};

class SimpleRegex : public testing::TestWithParam<RegexParam>
{
public:
  void SetUp() override
  {
    // abc+

    auto& s1 = sm.AddState("1");
    s1.AddTransition('a', "2");

    auto& s2 = sm.AddState("2");
    s2.AddTransition('b', "3");

    auto& s3 = sm.AddState("3");
    s3.AddTransition('c', "4");

    auto& s4 = sm.AddState("4");
    s4.AddTransition('c', "4");

    sm.SetInitialState("1");
    sm.SetFinalStates({"3","4"});
  }

protected:
  StateMachine sm;
};

TEST_P(SimpleRegex, CheckString)
{
  auto param = GetParam();
  if (param.result)
  {
    EXPECT_TRUE(sm.Run(param.string));
  }
  else
  {
    EXPECT_FALSE(sm.Run(param.string));
  }
}

INSTANTIATE_TEST_SUITE_P(Valid, SimpleRegex,
    testing::ValuesIn(std::vector<RegexParam> {
        {"ab", true},
        {"abc", true},
        {"abcc", true},
        {"abcccccccccc", true},
    }));

INSTANTIATE_TEST_SUITE_P(Invalid, SimpleRegex,
    testing::ValuesIn(std::vector<RegexParam> {
        {"a", false},
        {"b", false},
        {"abcd", false},
        {"", false},
    }));

class OrRegex : public testing::TestWithParam<RegexParam>
{
public:
  void SetUp() override
  {
    // (ab|ac)

    auto& s1 = sm.AddState("1");
    s1.AddTransition("2");
    s1.AddTransition("4");

    auto& s2 = sm.AddState("2");
    s2.AddTransition('a', "3");

    auto& s3 = sm.AddState("3");
    s3.AddTransition('b', "6");

    auto& s4 = sm.AddState("4");
    s4.AddTransition('a', "5");

    auto& s5 = sm.AddState("5");
    s5.AddTransition('c', "6");

    auto& s6 = sm.AddState("6");

    sm.SetInitialState("1");
    sm.SetFinalStates({"6"});
  }

protected:
  StateMachine sm;
};

TEST_P(OrRegex, CheckString)
{
  auto param = GetParam();
  if (param.result)
  {
    EXPECT_TRUE(sm.Run(param.string));
  }
  else
  {
    EXPECT_FALSE(sm.Run(param.string));
  }
}

INSTANTIATE_TEST_SUITE_P(Valid, OrRegex,
    testing::ValuesIn(std::vector<RegexParam> {
        {"ab", true},
        {"ac", true},
    }));

INSTANTIATE_TEST_SUITE_P(Invalid, OrRegex,
    testing::ValuesIn(std::vector<RegexParam> {
        {"d", false},
        {"ad", false},
        {"abb", false},
    }));
