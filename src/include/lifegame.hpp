#ifndef LIFEGAME_LIFEGAME_HPP
#define LIFEGAME_LIFEGAME_HPP

#include <array>
#include <expected>
#include <functional>
#include <stdint.h>

namespace lifegame
{
    //! @class core
    //! @brief The core class for the Game of Life simulation
    //! @tparam Width The width of the game board
    //! @tparam Height The height of the game board
    template<uintmax_t Width, uintmax_t Height>
    class core
    {
        // export public definitions
      public:
        //! @brief The error codes for the Game of Life simulation
        enum class error
        {
            INVALID_POSITION, //!< The specified position is invalid (out of
                              //!< bounds)
        };

        //! @brief The result type for the Game of Life simulation
        //! @tparam T The type of the result value (default is void)
        template<typename T = void>
        using result = std::expected<T, error>;

        //! @brief The cell structure representing a single cell in the game
        struct cell
        {
            //! @brief The state of the cell (true for alive, false for dead)
            bool alive;
        };

        //! @brief The unit class representing a valid coordinate in the game
        //! @tparam Max The maximum valid value for the coordinate
        template<uintmax_t Max>
        class unit
        {
            // special member functions
          private:
            constexpr unit(uintmax_t valid_value) : value(valid_value)
            {
            }

          public:
            //! @brief Create a unit from a raw value
            //! @param[in] raw_value The raw value to convert to a unit
            //! @return std::expected<unit, error> Returns a unit if the raw
            //! value is valid, otherwise returns an error
            static constexpr auto make(uintmax_t raw_value) -> result<unit>
            {
                if (raw_value >= Max)
                {
                    return std::unexpected(error::INVALID_POSITION);
                }

                return unit(raw_value);
            }

            //! @brief Get the underlying value of the unit
            const uintmax_t value {};
        };

        //! @brief The board type representing the game board
        using board = std::array<std::array<cell, Width>, Height>;
        //! @brief The x-coordinate unit type
        using x_unit = unit<Width>;
        //! @brief The y-coordinate unit type
        using y_unit = unit<Height>;

      private:
        board     current {};
        uintmax_t generation {};

      public:
        //! @brief configure the state of the cell at (x, y) to be alive or dead
        //! @param[in] x The x-coordinate of the cell
        //! @param[in] y The y-coordinate of the cell
        //! @param[in] alive The new state of the cell (true for alive, false
        //! for dead)
        //! @return std::expected<void, error> Returns an error if the position
        //! is invalid
        constexpr auto configure(uintmax_t x, uintmax_t y, bool alive) -> result<>
        {
            auto x_unit_result = x_unit::make(x);
            auto y_unit_result = y_unit::make(y);

            if (!x_unit_result || !y_unit_result)
            {
                return std::unexpected(error::INVALID_POSITION);
            }

            current[y][x].alive = alive;

            return {};
        }

        //! @brief advance the game to the next generation
        //! @return std::expected<void, error> Returns an error if the position
        //! is invalid
        constexpr auto next(void) -> result<>
        {
            for (auto y = 0; y < Height; ++y)
            {
                for (auto x = 0; x < Width; ++x)
                {
                    auto x_unit_result = x_unit::make(x);
                    auto y_unit_result = y_unit::make(y);

                    if (!x_unit_result || !y_unit_result)
                    {
                        return std::unexpected(error::INVALID_POSITION);
                    }

                    auto new_cell
                        = update_cell_status(*x_unit_result, *y_unit_result);
                    current[y][x] = new_cell;
                }
            }

            ++generation;

            return {};
        }

        //! @brief get the current state of the board
        //! @return const board& Returns a reference to the current board
        constexpr auto current_board(void) const -> const board &
        {
            return current;
        }

        //! @brief get the current generation number
        //! @return uintmax_t Returns the current generation number
        constexpr auto current_generation(void) const -> uintmax_t
        {
            return generation;
        }

      private:
        constexpr auto get_surrounding_cells(x_unit x, y_unit y)
            -> std::array<std::optional<std::reference_wrapper<cell>>, 8>
        {
            std::array<std::optional<std::reference_wrapper<cell>>, 8> surrounding_cells;

            int index = 0;
            for (int dy = -1; dy <= 1; ++dy)
            {
                for (int dx = -1; dx <= 1; ++dx)
                {
                    if (dx == 0 && dy == 0)
                    {
                        continue; // skip the cell itself
                    }

                    int new_x = static_cast<int>(x.value) + dx;
                    int new_y = static_cast<int>(y.value) + dy;

                    if (new_x >= 0 && new_x < static_cast<int>(Width)
                        && new_y >= 0 && new_y < static_cast<int>(Height))
                    {
                        surrounding_cells[index]
                            = std::ref(current[new_y][new_x]); // valid neighbor
                    }
                    else
                    {
                        surrounding_cells[index] = std::nullopt; // out of bounds
                    }
                    ++index;
                }
            }

            return surrounding_cells;
        }

        constexpr auto update_cell_status(x_unit x, y_unit y) -> cell
        {
            // live cell: with 2 or 3 live neighbors survives, otherwise dies
            // dead cell: with exactly 3 live neighbors becomes alive, otherwise

            auto &current_cell      = current[y.value][x.value];
            auto  surrounding_cells = get_surrounding_cells(x, y);
            auto  live_neighbors    = 0;

            for (const auto &cell : surrounding_cells)
            {
                if (!cell)
                {
                    continue; // skip out of bounds
                }

                if (cell.value().get().alive)
                {
                    ++live_neighbors;
                }
            }

            if (current_cell.alive)
            {
                if (live_neighbors == 2 || live_neighbors == 3)
                {
                    return current_cell;
                }
                else
                {
                    return cell { false };
                }
            }
            else
            {
                if (live_neighbors == 3)
                {
                    return cell { true };
                }
                else
                {
                    return current_cell;
                }
            }
        }
    };

}
#endif
