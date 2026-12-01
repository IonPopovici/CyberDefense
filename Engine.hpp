/** @file Engine.hpp
 *  @brief Main game flow and simulation.
 *  @project Cyber Defense @author Ion Popovici @year 2026
 */
#pragma once
#include "GameTypes.hpp"
#include "Renderer.hpp"
#include "Listener.hpp"

/** @brief Coordinates game rules, player input, and rendering. */
class Engine {
public:
    /** @brief Creates an engine with the built-in console renderer. */
    Engine() : renderer_(defaultRenderer_) {}
    /** @brief Creates an engine using a caller-owned renderer. @param renderer Renderer that must outlive this engine. */
    explicit Engine(IRenderer& renderer) : renderer_(renderer) {}
    /** @brief Copying is disabled because the engine holds a renderer reference. */
    Engine(const Engine&) = delete;
    /** @brief Copy assignment is disabled because the engine holds a renderer reference. */
    Engine& operator=(const Engine&) = delete;
    /** @brief Resets the session and initializes the route. */
    void start();
    /** @brief Runs the interactive game loop. */
    void run();
    /** @brief Advances enemies, towers, rewards, and wave state by one step. */
    void update();
    /** @brief Builds a tower if the position and credits allow it. */
    bool buildTower(TowerType type, Position position);
    /** @brief Starts a wave unless another wave is active. */
    bool startWave();
    /** @brief Returns a read-only view of the current state. */
    const GameState& getState() const;
private:
    /** @brief Draws the current game state. */
    void render() const;
    GameState state_; ///< Current game session.
    Renderer defaultRenderer_; ///< Renderer owned by this engine.
    IRenderer& renderer_; ///< Renderer used by the engine.
    Listener listener_; ///< Player input handler.
    int enemiesToSpawn_{0}; ///< Enemies remaining in the active wave queue.
    bool waveActive_{false}; ///< Whether a wave is running.
    bool running_{false}; ///< Whether the game loop is active.
};
