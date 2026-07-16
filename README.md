# lifegame-cpp (header only)

Simple life game implementation with modern C++ (C++23). This is a header-only library, so you can just include the header file in your project.

## Build Demo (Out-of-Source)

```sh
cmake -B build
cmake --build build
```

## How to Use
```cpp
// should include <lifegame.hpp>

using game_core = lifegame::core<board_width, board_height>;
game_core game;

// 1. update cell status (initial state)
game.update_cell_status(x_result.value(), y_result.value(), true);

// 2. run simulation

while(true) {
    auto result = game.next();
    if (!result) {
        // handle error
    }
    
    auto &current_board = result.value().current_board();
    // cell access: current_board[y][x]
}

```
