#include "StateMachine.h"

#include <algorithm>

#include <fmt/base.h>

State::State(const std::string& name)
  : _name(name)
{}

void State::AddTransition(char c, std::string_view toState)
{
  _transitions.emplace(c, toState);
  fmt::println("state {} to state {} with {}", _name, toState, c);
}

std::optional<std::string> State::TransitionTo(char c)
{
  if (_transitions.find(c) == _transitions.end())
  {
    //fmt::println("no transition found for {}: {}", c, _transitions);
    return {};
  }
  return _transitions[c];
}

State& StateMachine::AddState(const std::string& name)
{
  if (_states.find(name) == _states.end())
  {
    _states.emplace(name, name);
  }
  return _states.at(name);
}

void StateMachine::SetInitialState(std::string_view name)
{
  _initialState = name;
}

void StateMachine::SetFinalStates(std::vector<std::string> finalStates)
{
  _finalStates = finalStates;
}

bool StateMachine::Run(std::string_view str)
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

    fmt::println("current state: {}, current char: {}", current, str[idx]);
    auto& s = _states.at(current);
    auto trans = s.TransitionTo(str[idx]);

    if (!trans.has_value())
    {
      fmt::println("  -> no transition found");
      return false;
    }

    current = trans.value();
    fmt::println("  -> transition to state: {}", current);
    ++idx;
  }
}
