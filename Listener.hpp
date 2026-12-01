/** @file Listener.hpp
 *  @brief Console input declarations.
 *  @project Cyber Defense @author Ion Popovici @year 2026
 */
#pragma once
#include "GameTypes.hpp"

/** @brief Reads and exposes player commands and build choices. */
class Listener {
public:
    /** @brief Reads the next command from standard input. */
    void readInput();
    /** @brief Tests whether the current command requests building. */
    bool wantsToBuildTower() const;
    /** @brief Tests whether the current command starts a wave. */
    bool wantsToStartWave() const;
    /** @brief Tests whether the current command advances simulation. */
    bool wantsToAdvance() const;
    /** @brief Tests whether the current command quits. */
    bool wantsToQuit() const;
    /** @brief Reads and returns the selected tower type. */
    TowerType readTowerType();
    /** @brief Reads and returns the requested map coordinate. */
    Position readPosition();
    /** @brief Asks whether the player wants another session. */
    bool askPlayAgain();
private:
    char command_{'n'}; ///< Most recently read command.
};
