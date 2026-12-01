/** @file Renderer.hpp
 *  @brief Console renderer implementation.
 *  @project Cyber Defense @author Ion Popovici @year 2026
 */
#pragma once
#include <array>
#include <string>
#include "IRenderer.hpp"

/** @brief Draws the map and game interface in a terminal. */
class Renderer : public IRenderer {
public:
    /** @brief Clears the terminal. */
    void clearScreen() const override;
    /** @brief Initializes the map grid and draws the route. */
    void drawMap(const GameState& state) const override;
    /** @brief Draws towers onto the map. */
    void drawTowers(const GameState& state) const override;
    /** @brief Draws active enemies onto the map. */
    void drawEnemies(const GameState& state) const override;
    /** @brief Prints the map and resource summary. */
    void drawInterface(const GameState& state) const override;
    /** @brief Prints a game message. */
    void displayMessage(const std::string& message) const override;
private:
    mutable std::array<std::string, kMapHeight> grid_; ///< Fixed-height map rows.
};
