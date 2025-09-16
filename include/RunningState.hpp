#pragma once

#include "State.hpp"

class RunningState : public State {
public:
    void on_enter() override;
    void on_exit() override;
    void handle_event(const Event& event) override;
    std::string get_name() const override { return "Running"; }
    
private:
    uint8_t current_led_{0};
    void move_to_next_led();
};