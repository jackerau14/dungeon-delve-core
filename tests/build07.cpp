#include "front_end_controller.h"
#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <string>

int main() {
    FrontEndController game;
    const auto initial = game.snapshot();
    assert(initial.roster.size() == 2);
    assert(initial.roster[0].find("Ash") != std::string::npos);
    assert(initial.roster[1].find("Bree") != std::string::npos);
    assert(initial.encounter.find("Kobold") != std::string::npos);
    assert(!initial.finished);
    assert(initial.abilities == available_abilities());
    assert(std::find(initial.abilities.begin(), initial.abilities.end(), "Sunder") != initial.abilities.end());

    bool invalid = false;
    try { game.take_turn("Not Registered"); }
    catch (const std::invalid_argument&) { invalid = true; }
    assert(invalid && game.snapshot().events.size() == initial.events.size());

    game.take_turn("Guard");
    auto changed = game.snapshot();
    assert(changed.events.size() > initial.events.size());
    assert(changed.events.back().find("counterattacks") != std::string::npos || changed.finished);
    assert(changed.abilities == initial.abilities);

    game.reset();
    assert(game.snapshot().roster == initial.roster);
    assert(game.snapshot().encounter == initial.encounter);
    assert(!game.snapshot().finished);

    // Real event-driven turns advance state until the encounter ends.
    int steps = 0;
    while (!game.snapshot().finished && steps++ < 30) game.take_turn("Bite");
    assert(game.snapshot().finished);
    invalid = false;
    try { game.take_turn("Bite"); }
    catch (const std::logic_error&) { invalid = true; }
    assert(invalid);
}
