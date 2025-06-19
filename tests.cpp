#include <gtest/gtest.h>

#include "StateMachine.h"

class SimpleRegex : public testing::TestWithParam<std::string>
{
public:
  void SetUp() override
  {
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

TEST_P(SimpleRegex, ValidString)
{
  EXPECT_TRUE(sm.Run(GetParam()));
}

INSTANTIATE_TEST_SUITE_P(MyInstantiation, SimpleRegex,
    testing::Values("ab", "abc", "abcc", "abcccccccccc"));
