#include "structures.h"
#include <cstring>
#include <iostream>
int main() {
    dd::InventoryList inventory;
    inventory.insert("Potion"); inventory.insert("Torch");
    std::cout << "inventory: ";
    inventory.traverse([](const std::string& s){ std::cout << s << ' '; });
    std::cout << "\n";
    Hero hero{};
    std::strcpy(hero.name, "Ash"); hero.hp = 100; hero.gold = 24;
    dd::ActionStack history;
    history.push({&hero, hero.hp, hero.gold, "kobold bite"});
    hero.hp -= 6;
    history.undo_last();
    std::cout << "undo combat: " << hero.name << " " << hero.hp << " HP\n";
    dd::TurnQueue turns;
    turns.enqueue({"Ash", 12}); turns.enqueue({"Kobold", 7});
    std::cout << "initiative: " << turns.dequeue()->actor << " then " << turns.dequeue()->actor << "\n";
    dd::SkillTree skills;
    skills.insert("Mend"); skills.insert("Bite"); skills.insert("Summon");
    std::cout << "skills (recursive): ";
    skills.traverse_recursive([](const std::string& s){ std::cout << s << ' '; });
    std::cout << "\nskills (iterative): ";
    skills.traverse_iterative([](const std::string& s){ std::cout << s << ' '; });
    std::cout << '\n';
}
