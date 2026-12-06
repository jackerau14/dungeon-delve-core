#include "structures.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>

int main() {
    dd::InventoryList inventory;
    assert(inventory.size() == 0 && !inventory.find("Potion"));
    inventory.insert("Potion"); inventory.insert("Torch"); inventory.insert("Rope");
    assert(inventory.find("Torch") && inventory.size() == 3);
    std::string order;
    inventory.traverse([&](const std::string& s){ order += s + ","; });
    assert(order == "Rope,Torch,Potion,");
    assert(inventory.remove("Rope") && inventory.remove("Potion"));
    assert(!inventory.remove("missing") && inventory.size() == 1);
    assert(inventory.remove("Torch") && inventory.size() == 0);

    Hero hero{}; std::strcpy(hero.name, "Ash"); hero.hp = 100; hero.gold = 25;
    dd::ActionStack history;
    assert(!history.pop() && !history.undo_last());
    history.push({&hero, hero.hp, hero.gold, "damage"}); hero.hp = 85;
    history.push({&hero, hero.hp, hero.gold, "spend"}); hero.gold = 10;
    assert(history.peek()->description == "spend");
    assert(history.undo_last_n(2) == 2);
    assert(hero.hp == 100 && hero.gold == 25 && history.size() == 0);

    dd::TurnQueue queue;
    assert(!queue.dequeue() && !queue.front());
    queue.enqueue({"Ash", 15}); queue.enqueue({"Kobold", 7});
    assert(queue.front()->actor == "Ash" && queue.size() == 2);
    assert(queue.dequeue()->actor == "Ash");
    assert(queue.dequeue()->actor == "Kobold");
    assert(!queue.dequeue());
    queue.enqueue({"Yarrow", 4});
    assert(queue.dequeue()->actor == "Yarrow");

    dd::SkillTree skills;
    std::string recursive, iterative;
    auto compare = [&]() {
        recursive.clear(); iterative.clear();
        skills.traverse_recursive([&](const std::string& s) { recursive += s + ","; });
        skills.traverse_iterative([&](const std::string& s) { iterative += s + ","; });
        assert(recursive == iterative);
    };
    compare();
    assert(skills.insert("Mend") && !skills.insert("Mend"));
    compare();
    for (const char* n : {"Cleave", "Bite", "Summon", "Rally", "Guard", "Hex"})
        assert(skills.insert(n));
    assert(skills.size() == 7 && skills.find("Guard") && !skills.find("Unknown"));
    compare();
    assert(recursive == "Bite,Cleave,Guard,Hex,Mend,Rally,Summon,");
    skills.clear(); assert(skills.size() == 0); compare();

    // Stress non-recursive destruction. Long chains must not overflow stack.
    { dd::InventoryList huge; for (int i=0; i<100000; ++i) huge.insert("x"); }
    { dd::ActionStack huge; for (int i=0; i<100000; ++i) huge.push({}); }
    { dd::TurnQueue huge; for (int i=0; i<100000; ++i) huge.enqueue({"x", 0}); }
    { dd::SkillTree huge;
      // 10k ordered keys makes a degenerate tree, then forces safe destruction.
      for (int i=0; i<10000; ++i) {
          char buf[20]; std::snprintf(buf, sizeof(buf), "%06d", i);
          huge.insert(buf);
      }
      assert(huge.find("009999"));
    }
    std::cout << "Build 06: all structure, ownership, and traversal checks passed\n";
}
