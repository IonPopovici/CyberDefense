/** @file SaveSystem.hpp
 *  @brief Persistent game-state storage API.
 *  @project Cyber Defense @author Ion Popovici @year 2026
 */
#pragma once
#include "GameTypes.hpp"
#include <string>

/** @brief Saves and restores game sessions through the JSON persistence library. */
class SaveSystem {
public:
    /** @brief Writes a state as JSON. @return True if writing succeeds. */
    static bool save(const GameState& state, const std::string& fileName);
    /** @brief Reads a state from JSON without replacing state on invalid input. @return True if loading succeeds. */
    static bool load(GameState& state, const std::string& fileName);
};
