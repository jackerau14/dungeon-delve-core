#ifndef DD_FRONT_END_CONTROLLER_H
#define DD_FRONT_END_CONTROLLER_H

#include "ability.h"
#include <string>
#include <string_view>
#include <vector>

// Presentation-neutral view model: the UI never owns or modifies game objects.
struct FrontEndState {
    std::vector<std::string> roster;
    std::string encounter;
    std::vector<std::string> abilities;
    std::vector<std::string> events;
    bool finished = false;
};

// All domain changes, encounter steps and ability dispatch live here.
class FrontEndController {
public:
    FrontEndController();
    FrontEndState snapshot() const;
    // Registered ability name is supplied by the view, not a type tag.
    void take_turn(std::string_view ability_name);
    void reset();

private:
    std::vector<HeroPtr> party_;
    Wave wave_;
    std::vector<std::string> events_;
    int turn_ = 0;
};
#endif
