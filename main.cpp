#include <iostream>
#include <algorithm>
#include <map>
#include <vector>
#include <string>
#include <string_view>
#include <optional>
#include <print>

using namespace std;

class State {
public:
    State(const std::string& name)
        : _name(name)
    {}

    State(const State& state) = delete;

    void AddTransition(char c, std::string_view toState)
    {
      _transitions.emplace(c, toState);
      std::println("state {0} to state {1} with {2}", _name, toState, c);
    }

    std::optional<std::string> TransitionTo(char c)
    {
        if (_transitions.find(c) == _transitions.end())
        {
          //std::println("no transition found for {0}: {1}", c, _transitions);
          return {};
        }
        return _transitions[c];
    }

private:
    std::string _name;
    std::map<char, std::string> _transitions;
};

class StateMachine {
public:
    StateMachine() {}

    State& AddState(const std::string& name)
    {
        if (_states.find(name) == _states.end())
        {
          _states.emplace(name, name);
        }
        return _states.at(name);
    }

    void SetInitialState(std::string_view name)
    {
      _initialState = name;
    }

    void SetFinalStates(std::vector<std::string> finalStates)
    {
      _finalStates = finalStates;
    }

    bool Run(std::string_view str)
    {
      std::string current = _initialState;
      size_t idx = 0;

      while (true)
      {
        if (idx == str.size())
        {
          if (std::find(_finalStates.begin(), _finalStates.end(), current) == _finalStates.end())
          {
            return false;
          }
          return true;
        }

        std::println("current state: {0}, current char: {1}", current, str[idx]);
        auto& s = _states.at(current);
        auto trans = s.TransitionTo(str[idx]);

        if (!trans.has_value())
        {
          std::println("  -> no transition found");
          return false;
        }

        current = trans.value();
        std::println("  -> transition to state: {0}", current);
        ++idx;
      }
    }

private:
    std::map<std::string, State> _states;
    std::string _initialState;
    std::vector<std::string> _finalStates;
};


int main()
{
  StateMachine sm;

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

  auto test = [&sm](const std::string& str) {
    bool ok = sm.Run(str);
    std::println(";; string \"{0}\" is {1}", str, ok ? "valid" : "invalid");
  };
  test("ab");
  test("abc");
  test("abcc");

  return 0;
}
