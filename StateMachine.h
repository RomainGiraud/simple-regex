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
    State(const std::string& name);
    State(const State& state) = delete;

    template <typename... Args>
    void AddTransition(Args&&... args)
    {
      _transitions.emplace_back(std::forward<Args>(args)...);
    }

    const std::vector<Transition>& GetTransitions() const { return _transitions; }

private:
    std::string _name;
    std::vector<Transition> _transitions;
};

class StateMachine {
public:
    State& AddState(const std::string& name);
    void SetInitialState(std::string_view name);
    void SetFinalStates(std::vector<std::string> finalStates);

    bool Validate();
    bool Run(std::string_view str);

    void Print() const;

    static StateMachine FromRegex(const std::string& regex);
private:
    std::map<std::string, State> _states;
    std::string _initialState;
    std::vector<std::string> _finalStates;
};
