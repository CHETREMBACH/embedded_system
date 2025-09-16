#pragma once

#include "State.hpp"

class InitState : public State {
public:
    InitState() = default;
    void on_enter() override;
    void on_exit() override;
    void handle_event(const Event& event) override;
    std::string get_name() const override { return "Init"; }
};