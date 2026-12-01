#include "GameTypes.hpp"
#include <cassert>
#include <sstream>

int main() {
    Position origin;
    Position point(3, 4);
    assert(origin == Position(0, 0));
    assert(point.isInsideMap());
    assert(point.distanceSquaredTo(origin) == 25);
    assert(Position(-1, 0).isInsideMap() == false);

    Tower basic = Tower::create(TowerType::Basic, Position(2, 2));
    Tower fast = Tower::create(TowerType::Fast, Position(2, 2));
    Tower heavy = Tower::create(TowerType::Heavy, Position(2, 2));
    assert(basic.cost == 50 && basic.damage == 10 && basic.range == 2);
    assert(fast.shotsPerStep() == 2 && fast.damage == 6);
    assert(heavy.cost == 120 && heavy.isInRange(Position(5, 2)));
    assert(basic != fast);

    Enemy enemy = Enemy::spawnForWave(2);
    assert(enemy.health == 50 && enemy.isAlive());
    enemy.advance();
    assert(enemy.pathIndex == 1);
    enemy.applyDamage(50);
    assert(!enemy.isAlive());
    assert(enemy.hasReachedEnd(1));

    GameState state;
    state.path.push_back(Position(0, 1));
    state.path.push_back(Position(1, 1));
    state.towers.push_back(basic);
    assert(state.isPositionOnPath(Position(1, 1)));
    assert(state.isPositionOccupied(Position(2, 2)));
    assert(!state.isPositionOccupied(Position(3, 3)));
    assert(state.canAfford(100));
    state.spendCredits(50);
    state.addCredits(10);
    assert(state.credits == 60);
    assert(!state.isGameOver());

    GameState copy(state);
    assert(copy == state);
    copy.path[0].x = 9;
    assert(copy != state);

    std::stringstream stream;
    stream << state;
    GameState restored;
    stream >> restored;
    assert(stream && restored == state);

    state.baseHealth = 0;
    assert(state.isGameOver());
}
