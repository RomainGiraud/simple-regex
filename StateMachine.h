#pragma once

#include <map>
#include <vector>
#include <string>
#include <string_view>
#include <optional>

class State {
public:
    State(const std::string& name);
    State(const State& state) = delete;

    void AddTransition(char c, std::string_view toState);
    std::optional<std::string> TransitionTo(char c);

private:
    std::string _name;
    std::map<char, std::string> _transitions;
};

class StateMachine {
public:
    State& AddState(const std::string& name);
    void SetInitialState(std::string_view name);
    void SetFinalStates(std::vector<std::string> finalStates);

    bool Run(std::string_view str);

private:
    std::map<std::string, State> _states;
    std::string _initialState;
    std::vector<std::string> _finalStates;
};
