#pragma once

#include <map>
#include <vector>
#include <string>
#include <string_view>
#include <optional>

class StateMachine;

class Transition
{
public:
  Transition(std::string toState); // epsilon
  Transition(char c, std::string toState);

  bool Accept(char c, size_t& newIndex, std::string& toState) const;

private:
  bool _consume;
  std::optional<char> _char;
  std::string _toState;

  friend class StateMachine;
};

class State {
public:
  State();
  State(const std::string& name);
  State(const State& state) = delete;
  State(State&& state) noexcept
    : _name(std::move(state._name))
    , _transitions(std::move(state._transitions))
  {}

  template <typename... Args>
  void AddTransition(Args&&... args)
  {
    _transitions.emplace_back(std::forward<Args>(args)...);
  }

  const std::vector<Transition>& GetTransitions() const { return _transitions; }

private:
  std::string _name;
  std::vector<Transition> _transitions;

  friend class StateMachine;
};

class StateMachine {
public:
  State& AddState(const std::string& name);
  void AddStateMachine(StateMachine&& sm);
  void SetInitialState(std::string_view name);
  void SetFinalStates(std::vector<std::string> finalStates);

  bool Validate();
  bool Run(std::string_view str);

  void AddPrefix(const std::string& prefix);
  std::map<std::string, State>& GetStates() { return _states; }
  const std::string& GetInitialState() const { return _initialState; }
  const std::vector<std::string>& GetFinalStates() const { return _finalStates; }

  void Print() const;

  static StateMachine FromRegex(const std::string& regex);

private:
  std::map<std::string, State> _states;
  std::string _initialState;
  std::vector<std::string> _finalStates;
};
