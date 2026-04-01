#pragma once

#include <string>
#include <vector>

#include "Types.h"

struct GameState {
    std::vector<Point> snake;
    Point food{};
    Direction direction = Direction::Stop;
    int score = 0;
    GameStatus status = GameStatus::Start;
};

class SaveSystem {
public:
    bool SaveToText(const std::string& path, const GameState& state) const;
    bool LoadFromText(const std::string& path, GameState& state) const;
};
