/** @file IRenderer.hpp
 *  @brief Abstract rendering interface.
 *  @project Cyber Defense @author Ion Popovici @year 2026
 */
#pragma once
#include <string>
#include "GameTypes.hpp"

/** @brief Contract implemented by game renderers. */
class IRenderer {
public:
    /** @brief Allows safe destruction through the interface. */
    virtual ~IRenderer() = default;
    /** @brief Clears the display. */
    virtual void clearScreen() const = 0;
    /** @brief Draws the route and base. */
    virtual void drawMap(const GameState& state) const = 0;
    /** @brief Draws towers. */
    virtual void drawTowers(const GameState& state) const = 0;
    /** @brief Draws enemies. */
    virtual void drawEnemies(const GameState& state) const = 0;
    /** @brief Draws status and map symbols. */
    virtual void drawInterface(const GameState& state) const = 0;
    /** @brief Displays a message. */
    virtual void displayMessage(const std::string& message) const = 0;
};
