#include "StateMachine.h"

#include <algorithm>
#include <queue>

#include <fmt/base.h>
#include <fmt/ranges.h>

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

bool StateMachine::Validate()
{
  if (_states.find(_initialState) == _states.end())
  {
    fmt::println("Error: Initial state '{}' does not exist.", _initialState);
    return false;
  }

  for (const auto& stateName : _finalStates)
  {
    if (_states.find(stateName) == _states.end())
    {
      fmt::println("Error: Final state '{}' does not exist.", stateName);
      return false;
    }
  }

  for (const auto& [name, state] : _states)
  {
    for (const auto& trans : state.GetTransitions())
    {
      if (_states.find(trans._toState) == _states.end())
      {
        fmt::println("Error: Transition in state '{}' to non-existent state '{}'.", name, trans._toState);
        return false;
      }
    }
  }

  return true;
}

bool StateMachine::Run(std::string_view str)
{
  if (!Validate())
    return false;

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

void StateMachine::Print() const
{
  fmt::println("State Machine:");
  fmt::println("  - Initial State: {}", _initialState);
  fmt::println("  - Final States: {}", _finalStates);
  fmt::println("  - States:");
  for (auto& [name, state] : _states)
  {
    fmt::println("    - {}:", name);
    for (const auto& trans : state.GetTransitions())
    {
      if (trans._char.has_value())
        fmt::println("      - to {} with char {} (consume: {})", trans._toState, trans._char.value(), trans._consume ? "true" : "false");
      else
        fmt::println("      - to {} (consume: {})", trans._toState, trans._consume ? "true" : "false");
    }
  }
  fmt::print("\n");
}

StateMachine StateMachine::FromRegex(const std::string& regex)
{
  StateMachine sm;
  sm.SetInitialState("state_0");

  for (size_t i = 0; i < regex.size(); ++i)
  {
    char c = regex[i];

    std::string stateName = "state_" + std::to_string(i);
    State& state = sm.AddState(stateName);
    state.AddTransition(c, "state_" + std::to_string(i + 1));
  }

  std::string stateName = "state_" + std::to_string(regex.size());
  State& state = sm.AddState(stateName);
  sm.SetFinalStates({stateName});

  return sm;
}
