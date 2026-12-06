#include "structures.h"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;
volatile std::size_t sink = 0;

template<class F> double measure(F&& function) {
    auto start = Clock::now();
    function();
    return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
static std::string key(int i) {
    auto x = std::to_string(i);
    return std::string(7 - x.size(), '0') + x;
}
static void line(const char* structure, const char* operation, int n, double ms) {
    std::cout << std::left << std::setw(19) << structure << std::setw(23) << operation
              << std::right << std::setw(9) << n << std::setw(15)
              << std::fixed << std::setprecision(4) << ms << '\n';
}
int main() {
    std::cout << "Build 06 benchmark | wall clock milliseconds | one run per size\n";
    std::cout << "Release optimization recommended. Find uses one successful tail/deep key.\n";
    std::cout << std::left << std::setw(16) << "Structure" << std::setw(21) << "Operation"
              << std::right << std::setw(9) << "n" << std::setw(15) << "ms" << '\n';
    for (int n : {1000,10000,100000}) {
        dd::InventoryList items;
        line("InventoryList","insert_front",n,measure([&]{ for(int i=0;i<n;++i) items.insert(key(i)); }));
        line("InventoryList","find_tail",n,measure([&]{ sink = sink + items.find(key(0)); }));
        line("InventoryList","traverse",n,measure([&]{ std::size_t sum=0; items.traverse([&](const std::string& x){sum+=x.size();}); sink = sink + sum; }));
        line("InventoryList","remove_tail",n,measure([&]{ sink = sink + items.remove(key(0)); }));
        line("InventoryList","size_n",n,measure([&]{for(int i=0;i<n;++i)sink = sink + items.size();}));
        dd::InventoryList remove_heads;
        for (int i=0;i<n;++i)remove_heads.insert("x");
        line("InventoryList","remove_head_n",n,measure([&]{for(int i=0;i<n;++i)sink = sink + remove_heads.remove("x");}));
        line("InventoryList","clear_n",n,measure([&]{items.clear();}));

        dd::ActionStack actions;
        line("ActionStack","push_n",n,measure([&]{ for(int i=0;i<n;++i) actions.push({}); }));
        line("ActionStack","peek_n",n,measure([&]{ for(int i=0;i<n;++i) sink = sink + (actions.peek()!=nullptr); }));
        line("ActionStack","size_n",n,measure([&]{for(int i=0;i<n;++i)sink = sink + actions.size();}));
        line("ActionStack","pop_n",n,measure([&]{ for(int i=0;i<n;++i) sink = sink + actions.pop().has_value(); }));
        dd::ActionStack undo_actions;
        for (int i=0;i<n;++i)undo_actions.push({});
        line("ActionStack","undo_n",n,measure([&]{sink = sink + undo_actions.undo_last_n(static_cast<std::size_t>(n));}));
        for (int i=0;i<n;++i)undo_actions.push({});
        line("ActionStack","clear_n",n,measure([&]{undo_actions.clear();}));
        dd::TurnQueue turns;
        line("TurnQueue","enqueue_n",n,measure([&]{ for(int i=0;i<n;++i) turns.enqueue({"fighter",i}); }));
        line("TurnQueue","front_n",n,measure([&]{ for(int i=0;i<n;++i) sink = sink + (turns.front()!=nullptr); }));
        line("TurnQueue","size_n",n,measure([&]{for(int i=0;i<n;++i)sink = sink + turns.size();}));
        line("TurnQueue","dequeue_n",n,measure([&]{ for(int i=0;i<n;++i) sink = sink + turns.dequeue().has_value(); }));
        for(int i=0;i<n;++i)turns.enqueue({"fighter",i});
        line("TurnQueue","clear_n",n,measure([&]{turns.clear();}));

        std::vector<int> values(static_cast<std::size_t>(n));
        std::iota(values.begin(),values.end(),0);
        std::mt19937 generator(267);
        std::shuffle(values.begin(),values.end(),generator);
        dd::SkillTree tree;
        line("SkillTree","insert_shuffled",n,measure([&]{ for(int i:values) tree.insert(key(i)); }));
        line("SkillTree","find_deep_key",n,measure([&]{ sink = sink + tree.find(key(values.back())); }));
        line("SkillTree","find_missing",n,measure([&]{ sink = sink + tree.find("not_found"); }));
        line("SkillTree","duplicate_insert",n,measure([&]{ sink = sink + tree.insert(key(values.back())); }));
        line("SkillTree","size_n",n,measure([&]{for(int i=0;i<n;++i)sink = sink + tree.size();}));
        line("SkillTree","inorder_recursive",n,measure([&]{ std::size_t sum=0; tree.traverse_recursive([&](const std::string& x){sum+=x.size();}); sink = sink + sum; }));
        line("SkillTree","inorder_iterative",n,measure([&]{ std::size_t sum=0; tree.traverse_iterative([&](const std::string& x){sum+=x.size();}); sink = sink + sum; }));
        line("SkillTree","clear_n",n,measure([&]{tree.clear();}));
        // Sorted insertion into an unbalanced BST is O(n^2) overall. To keep
        // the 100k case practical, time actual sorted insertion at smaller
        // sizes separately below, rather than mislabel another fixture as it.
    }
    for(int n : {1000,3000,6000}) {
        dd::SkillTree sorted;
        line("SkillTree(sorted)","insert_n_sorted",n,measure([&]{for(int i=0;i<n;++i)sorted.insert(key(i));}));
        line("SkillTree(sorted)","find_deepest",n,measure([&]{sink = sink + sorted.find(key(n-1));}));
    }
    std::cout << "Guard: " << sink << "\n";
}
