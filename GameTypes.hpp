/**
 * @file GameTypes.hpp
 * @brief Value types and game-state declarations for Cyber Defense.
 * @project Cyber Defense
 * @author Ion Popovici
 * @year 2026
 */
#pragma once
#include <deque>
#include <iosfwd>

/** @brief Number of horizontal map cells. */
constexpr int kMapWidth = 10;
/** @brief Number of vertical map cells. */
constexpr int kMapHeight = 7;

/** @brief Grid coordinate used by map objects. */
struct Position {
    /** @brief Creates the origin coordinate. */
    Position();
    /** @brief Copies another coordinate. */
    Position(const Position& other);
    /** @brief Creates a coordinate from its components. */
    Position(int xValue, int yValue);
    /** @brief Replaces this coordinate with another. */
    Position& operator=(const Position& other);
    /** @brief Tests coordinate equality. */
    bool operator==(const Position& other) const;
    /** @brief Tests coordinate inequality. */
    bool operator!=(const Position& other) const;
    /** @brief Compares coordinates lexicographically. */
    bool operator<(const Position& other) const;
    /** @brief Tests whether this coordinate sorts after another. */
    bool operator>(const Position& other) const;
    /** @brief Tests whether this coordinate is no greater than another. */
    bool operator<=(const Position& other) const;
    /** @brief Tests whether this coordinate is no less than another. */
    bool operator>=(const Position& other) const;
    /** @brief Reads x and y from a stream. */
    friend std::istream& operator>>(std::istream& in, Position& value);
    /** @brief Writes x and y to a stream. */
    friend std::ostream& operator<<(std::ostream& out, const Position& value);
    int x{0}; ///< Horizontal coordinate.
    int y{0}; ///< Vertical coordinate.
    /** @brief Checks whether this coordinate is inside the map. */
    bool isInsideMap() const;
    /** @brief Returns squared Euclidean distance to a coordinate. */
    int distanceSquaredTo(const Position& other) const;
};

/** @brief Available tower classes. */
enum class TowerType { Basic, Fast, Heavy };

/** @brief Tower configuration and map position. */
struct Tower {
    /** @brief Creates a basic tower with default statistics. */
    Tower();
    /** @brief Copies another tower. */
    Tower(const Tower& other);
    /** @brief Creates a tower with explicit statistics. */
    Tower(Position positionValue, TowerType typeValue, int damageValue, int rangeValue, int costValue);
    /** @brief Replaces this tower with another. */
    Tower& operator=(const Tower& other);
    /** @brief Tests whether all tower fields match. */
    bool operator==(const Tower& other) const;
    /** @brief Tests whether any tower field differs. */
    bool operator!=(const Tower& other) const;
    /** @brief Compares towers lexicographically. */
    bool operator<(const Tower& other) const;
    /** @brief Tests whether this tower sorts after another. */
    bool operator>(const Tower& other) const;
    /** @brief Tests whether this tower is no greater than another. */
    bool operator<=(const Tower& other) const;
    /** @brief Tests whether this tower is no less than another. */
    bool operator>=(const Tower& other) const;
    /** @brief Reads a tower from a stream. */
    friend std::istream& operator>>(std::istream& in, Tower& value);
    /** @brief Writes a tower to a stream. */
    friend std::ostream& operator<<(std::ostream& out, const Tower& value);
    Position position; ///< Grid location.
    TowerType type{TowerType::Basic}; ///< Tower class.
    int damage{10}; ///< Damage per shot.
    int range{2}; ///< Attack radius in cells.
    int cost{50}; ///< Purchase cost.
    /** @brief Creates a tower with statistics for its class. */
    static Tower create(TowerType type, Position position);
    /** @brief Checks whether a target is within attack range. */
    bool isInRange(const Position& target) const;
    /** @brief Returns the number of shots fired per update. */
    int shotsPerStep() const;
};

/** @brief Enemy health, reward, and progress along the path. */
struct Enemy {
    /** @brief Creates an enemy with default statistics. */
    Enemy();
    /** @brief Copies another enemy. */
    Enemy(const Enemy& other);
    /** @brief Creates an enemy with explicit statistics. */
    Enemy(int healthValue, int speedValue, int rewardValue, int pathIndexValue);
    /** @brief Replaces this enemy with another. */
    Enemy& operator=(const Enemy& other);
    /** @brief Tests whether all enemy fields match. */
    bool operator==(const Enemy& other) const;
    /** @brief Tests whether any enemy field differs. */
    bool operator!=(const Enemy& other) const;
    /** @brief Compares enemies lexicographically. */
    bool operator<(const Enemy& other) const;
    /** @brief Tests whether this enemy sorts after another. */
    bool operator>(const Enemy& other) const;
    /** @brief Tests whether this enemy is no greater than another. */
    bool operator<=(const Enemy& other) const;
    /** @brief Tests whether this enemy is no less than another. */
    bool operator>=(const Enemy& other) const;
    /** @brief Reads an enemy from a stream. */
    friend std::istream& operator>>(std::istream& in, Enemy& value);
    /** @brief Writes an enemy to a stream. */
    friend std::ostream& operator<<(std::ostream& out, const Enemy& value);
    int health{100}; ///< Remaining health.
    int speed{1}; ///< Path cells advanced per update.
    int reward{10}; ///< Credits awarded when defeated.
    int pathIndex{0}; ///< Current path index.
    /** @brief Creates an enemy scaled for a wave. */
    static Enemy spawnForWave(int wave);
    /** @brief Returns whether the enemy has positive health. */
    bool isAlive() const;
    /** @brief Advances the enemy along the path. */
    void advance();
    /** @brief Applies damage to the enemy. */
    void applyDamage(int damage);
    /** @brief Checks whether the enemy reached the path endpoint. */
    bool hasReachedEnd(int lastPathIndex) const;
};

/** @brief Complete mutable state for one game session. */
struct GameState {
    /** @brief Creates a new game state with default values. */
    GameState();
    /** @brief Copies all state, including its STL containers. */
    GameState(const GameState& other);
    /** @brief Creates state from explicit values and collections. */
    GameState(int creditsValue, int baseHealthValue, int waveValue, std::deque<Position> pathValue, std::deque<Tower> towersValue, std::deque<Enemy> enemiesValue);
    /** @brief Replaces this state with another. */
    GameState& operator=(const GameState& other);
    /** @brief Compares every state value and collection. */
    bool operator==(const GameState& other) const;
    /** @brief Tests state inequality. */
    bool operator!=(const GameState& other) const;
    /** @brief Compares states lexicographically. */
    bool operator<(const GameState& other) const;
    /** @brief Tests whether this state sorts after another. */
    bool operator>(const GameState& other) const;
    /** @brief Tests whether this state is no greater than another. */
    bool operator<=(const GameState& other) const;
    /** @brief Tests whether this state is no less than another. */
    bool operator>=(const GameState& other) const;
    /** @brief Reads a serialized state from a stream. */
    friend std::istream& operator>>(std::istream& in, GameState& value);
    /** @brief Writes a serialized state to a stream. */
    friend std::ostream& operator<<(std::ostream& out, const GameState& value);
    int credits{100}; ///< Available build credits.
    int baseHealth{10}; ///< Remaining server health.
    int wave{1}; ///< Current wave number.
    std::deque<Position> path; ///< Ordered enemy route.
    std::deque<Tower> towers; ///< Towers placed by the player.
    std::deque<Enemy> enemies; ///< Active enemies.
    /** @brief Checks whether a coordinate is part of the route. */
    bool isPositionOnPath(const Position& position) const;
    /** @brief Checks whether a tower occupies a coordinate. */
    bool isPositionOccupied(const Position& position) const;
    /** @brief Checks whether the state has enough credits. */
    bool canAfford(int cost) const;
    /** @brief Deducts a purchase cost. */
    void spendCredits(int cost);
    /** @brief Adds a credit reward. */
    void addCredits(int amount);
    /** @brief Checks whether the server has been destroyed. */
    bool isGameOver() const;
};
