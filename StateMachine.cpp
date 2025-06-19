#include "StateMachine.h"

#include <algorithm>
#include <queue>

#include <fmt/base.h>

Transition::Transition(std::string toState) // epsilon
  : _consume(false)
  , _char(std::nullopt)
  , _toState(std::move(toState))
{
}

Transition::Transition(char c, std::string toState)
  : _consume(true)
  , _char(c)
  , _toState(std::move(toState))
{
}

bool Transition::Accept(char c, size_t& newIndex, std::string& toState) const
{
  if (_char.has_value())
  {
    if (c != _char.value())
    {
      return false;
    }

    if (_consume) newIndex++;
    toState = _toState;
  }
  else
  {
    // epsilon transition
    if (_consume) newIndex++;
    toState = _toState;
  }

  return true;
}

State::State(const std::string& name)
  : _name(name)
{}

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
  struct RunningState
  {
    size_t index;
    std::string state;
  };
  std::queue<RunningState> queue;
  queue.emplace(0, _initialState);

  while (!queue.empty())
  {
    auto rs = queue.front();
    queue.pop();

    if (rs.index == str.size())
    {
      if (std::find(_finalStates.begin(), _finalStates.end(), rs.state) == _finalStates.end())
      {
        continue; // not a final state
      }
      fmt::println("[final] state: {}", rs.state);
      return true;
    }

    fmt::println("[current] state: {}, position: {}, char: {}", rs.state, rs.index, str[rs.index]);
    const auto& currentState = _states.at(rs.state);
    for (const auto& trans : currentState.GetTransitions())
    {
      std::string toState;
      if (trans.Accept(str[rs.index], rs.index, toState))
      {
        queue.emplace(rs.index, toState);
        fmt::println("[transition] from {} to {}, next index: {}", rs.state, toState, rs.index);
      }
    }
  }

  return false;
}
