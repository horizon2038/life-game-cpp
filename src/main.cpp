#include <iostream>
#include <lifegame.hpp>

#define LIFEGAME_WIDTH 20
#define LIFEGAME_HEIGHT 20

int main([[maybe_unused]] int argc, [[maybe_unused]] const char *argv[])
{
    using namespace lifegame;
    using game_core = core<LIFEGAME_WIDTH, LIFEGAME_HEIGHT>;

    game_core game;

    // configure the initial state of the game
    for (auto y = 0; y < LIFEGAME_HEIGHT; ++y)
    {
        for (auto x = 0; x < LIFEGAME_WIDTH; ++x)
        {
            // configure the initial state of the game
            if ((x == 1 && y == 0) || (x == 2 && y == 1) || (x == 0 && y == 2)
                || (x == 1 && y == 2) || (x == 2 && y == 2))
            {
                auto result = game.configure(x, y, true);
                if (!result)
                {
                    std::cerr << "Error: Invalid position" << std::endl;
                    return 1;
                }
            }
        }
    }

    // enter key to next generation
    bool running = true;
    while (running)
    {
        std::cout << "Generation: " << game.current_generation() << std::endl;
        for (const auto &row : game.current_board())
        {
            for (const auto &cell : row)
            {
                std::cout << (cell.alive ? 'O' : '.');
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        // update the game state
        auto result = game.next();
        if (!result)
        {
            std::cerr << "Error: Invalid position" << std::endl;
            return 1;
        }

        std::cout << "Press Enter to continue, or type 'exit' to quit: ";
        std::string input;
        std::getline(std::cin, input);
        if (input == "exit")
        {
            running = false;
        }
    }
}
