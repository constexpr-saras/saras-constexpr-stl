# saras-constexpr-stl
saras-constexpr-stl 🚀

Saras ISO C++23 Constexpr Library — Zero-runtime-overhead data structures and graph algorithms evaluated strictly at compile time.

✨ Features
```
• Header-Only & Freestanding Friendly: Built purely on std::array with zero dynamic heap allocation (new / malloc).
• Compile-Time BST Map (saras::constexpr_map): Supports constexpr insertion, lookup (count), in-order/pre-order/post-order traversal, and erase using index-based node linking.
• consteval Graph Algorithms: Verified at compile time via static_assert (including Tarjan's Articulation Points).
```
📦 Quick Example
```
cpp
#include "include/constexpr-map.hpp"

consteval auto build_map() {
    saras::constexpr_map<int, char, 16> mp;
    mp[10] = 'A';
    mp[50] = 'B';
    mp[30] = 'C';
    mp.erase(50);
    return mp;
}


static_assert(build_map().map_size() == 2);
static_assert(build_map().count(30) == true);

```

🗂️ Repository Structure
```
saras-constexpr-stl/
├── include/
│   └── constexpr-map.hpp
└── README.md
```

🛠️ Compiler Requirements
```
• C++20 / C++23 compliant compiler (g++ -std=c++23 or clang++ -std=c++23).
```