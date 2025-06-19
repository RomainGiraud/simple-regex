#include "StateMachine.h"

#include <algorithm>
#include <queue>
#include <memory>
#include <stack>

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

    char c = ' ';
    if (rs.index == str.size())
    {
      if (std::find(_finalStates.begin(), _finalStates.end(), rs.state) != _finalStates.end())
      {
        fmt::println("[final] state: {}", rs.state);
        return true;
      }

      fmt::println("[not final] state: {}, check for empty transitions to a final state", rs.state);
    }
    else
    {
      c = str[rs.index];
    }

    fmt::println("[current] state: {}, position: {}, char: {}", rs.state, rs.index, c);
    const auto& currentState = _states.at(rs.state);
    for (const auto& trans : currentState.GetTransitions())
    {
      std::string toState;
      if (trans.Accept(c, rs.index, toState))
      {
        queue.emplace(rs.index, toState);
        fmt::println("[transition] from {} to {}, next index: {}", rs.state, toState, rs.index);
      }
    }
  }

  return false;
}

void StateMachine::AddPrefix(const std::string& prefix)
{
  _initialState = prefix + _initialState;
  for (auto& finalState : _finalStates)
  {
    finalState = prefix + finalState;
  }

  std::map<std::string, State> newStates;
  for (auto& [name, state] : _states)
  {
    std::string newName = prefix + name;
    state._name = newName;
    for (auto& trans : state._transitions)
    {
      trans._toState = prefix + trans._toState;
    }
    newStates.emplace(newName, std::move(state));
  }
  _states = std::move(newStates);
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

class ExpressionNode
{
public:
  virtual ~ExpressionNode() = default;
  virtual StateMachine ToStateMachine() const = 0;
};

class StringNode : public ExpressionNode
{
public:
  StringNode(const std::string& value)
    : _value(value)
  {}

  StateMachine ToStateMachine() const override
  {
    StateMachine sm;
    sm.SetInitialState("string_0");

    for (size_t i = 0; i < _value.size(); ++i)
    {
      char c = _value[i];
      std::string stateName = "string_" + std::to_string(i);
      State& state = sm.AddState(stateName);
      state.AddTransition(c, "string_" + std::to_string(i + 1));
    }

    std::string stateName = "string_" + std::to_string(_value.size());
    State& state = sm.AddState(stateName);
    sm.SetFinalStates({stateName});

    return sm;
  }

private:
  std::string _value;
};

class OrNode : public ExpressionNode
{
public:
  OrNode(std::unique_ptr<ExpressionNode> left, std::unique_ptr<ExpressionNode> right)
    : _left(std::move(left))
    , _right(std::move(right))
  {}

  StateMachine ToStateMachine() const override
  {
    StateMachine leftSM = _left->ToStateMachine();
    leftSM.AddPrefix("or_left-");
    StateMachine rightSM = _right->ToStateMachine();
    rightSM.AddPrefix("or_right-");

    StateMachine sm;
    sm.SetInitialState("or_initial");
    sm.AddStateMachine(std::move(leftSM));
    sm.AddStateMachine(std::move(rightSM));

    // Add epsilon transitions from new initial state to both left and right initial states
    auto& initialState = sm.AddState("or_initial");
    initialState.AddTransition(leftSM.GetInitialState());
    initialState.AddTransition(rightSM.GetInitialState());

    // Set final states
    auto& finalState = sm.AddState("or_final");
    sm.SetFinalStates({"or_final"});
    for (const auto& leftFinal : leftSM.GetFinalStates())
    {
      sm.GetStates().at(leftFinal).AddTransition("or_final");
    }
    for (const auto& rightFinal : rightSM.GetFinalStates())
    {
      sm.GetStates().at(rightFinal).AddTransition("or_final");
    }

    return sm;
  }

private:
  std::unique_ptr<ExpressionNode> _left;
  std::unique_ptr<ExpressionNode> _right;
};

void StateMachine::AddStateMachine(StateMachine&& sm)
{
  for (auto& [name, state] : sm._states)
  {
    _states.emplace(name, std::move(state));
  }
}

std::vector<std::string> split(const std::string& s, const std::string& delimiter) {
  std::vector<std::string> tokens;
  size_t pos = 0, last = 0;
  std::string token;
  while ((pos = s.find(delimiter, last)) != std::string::npos) {
    token = s.substr(last, pos - last);
    tokens.push_back(token);
    last = pos + delimiter.length();
  }
  tokens.push_back(s.substr(last));

  return tokens;
}

StateMachine StateMachine::FromRegex(const std::string& regex)
{
  std::vector<std::string> tokens = split(regex, " ");
  fmt::println("Tokens: {}", tokens);

  std::stack<std::unique_ptr<ExpressionNode>> stack;

  auto it = tokens.begin();
  while (it != tokens.end())
  {
    if (*it == "|")
    {
      auto left = std::make_unique<StringNode>(++it != tokens.end() ? *it : "");
      auto right = std::make_unique<StringNode>(++it != tokens.end() ? *it : "");
      auto node = std::make_unique<OrNode>(std::move(left), std::move(right));
      stack.push(std::move(node));
    }
    else
    {
      auto node = std::make_unique<StringNode>(*it);
      stack.push(std::move(node));
    }
    ++it;
  }

  return stack.top()->ToStateMachine();
}
