#include "front_end_controller.h"
#include <stdexcept>
#include <string>
#include <utility>

FrontEndController::FrontEndController() { reset(); }

void FrontEndController::reset() {
    dd_seed(1337);
    party_.clear();
    wave_.clear();
    events_.clear();
    turn_ = 0;
    party_.push_back(make_hero("Ash", 100, 9, 2));
    party_.push_back(make_hero("Bree", 84, 7, 1));
    wave_.push_back(make_monster("Kobold", "kobold", 12, 4, 1, 6, ABIL_BITE));
    events_.push_back("Encounter started: Kobold.");
    events_.push_back("Select a registered ability to advance the encounter.");
}

FrontEndState FrontEndController::snapshot() const {
    FrontEndState result;
    for (const auto& hero : party_) {
        result.roster.push_back(std::string(hero->name) + "    " +
                                std::to_string(hero->hp) + "/" +
                                std::to_string(hero->max_hp) + " HP");
    }
    result.encounter = wave_.empty() || wave_.front()->is_dead
        ? "Encounter cleared"
        : std::string(wave_.front()->name) + "    " +
          std::to_string(wave_.front()->hp) + "/" +
          std::to_string(wave_.front()->max_hp) + " HP";
    // This is the source for every button; no hardcoded ability names.
    result.abilities = available_abilities();
    result.events = events_;
    result.finished = wave_.empty() || wave_.front()->is_dead || party_.front()->hp <= 0;
    return result;
}

void FrontEndController::take_turn(std::string_view ability_name) {
    if (wave_.empty() || wave_.front()->is_dead || party_.front()->hp <= 0)
        throw std::logic_error("Encounter is over. Choose New Encounter.");
    // Validate before advancing time or modifying any state.
    auto ability = create_ability(ability_name);
    Monster& enemy = *wave_.front();
    Hero& hero = *party_.front();
    const int enemy_hp_before = enemy.hp;
    const int hero_hp_before = hero.hp;
    const int hero_strength_before = hero.strength;
    const int enemy_armor_before = enemy.armor;
    AbilityContext context{enemy, hero, wave_, 0};
    const int effect = apply_ability(*ability, context);
    ++turn_;
    events_.push_back("Turn " + std::to_string(turn_) + ": Kobold uses " +
                      ability->describe() + " (effect " + std::to_string(effect) + ").");
    if (hero.hp != hero_hp_before)
        events_.push_back("Ash: " + std::to_string(hero_hp_before) + " -> " + std::to_string(hero.hp) + " HP.");
    if (hero.strength != hero_strength_before)
        events_.push_back("Ash strength: " + std::to_string(hero_strength_before) + " -> " + std::to_string(hero.strength) + ".");
    if (enemy.hp != enemy_hp_before || enemy.armor != enemy_armor_before)
        events_.push_back("Kobold: " + std::to_string(enemy.hp) + " HP, " + std::to_string(enemy.armor) + " armor.");
    if (hero.hp > 0 && !enemy.is_dead) {
        const int inflicted = resolve_attack_on_monster(hero, enemy);
        events_.push_back(std::string("Ash counterattacks for ") + std::to_string(inflicted) + " damage.");
        if (enemy.hp <= 0) {
            enemy.is_dead = 1;
            events_.push_back("Kobold defeated. Start a new encounter to play again.");
        }
    }
    if (hero.hp <= 0) events_.push_back("Ash was defeated. Start a new encounter.");
}
