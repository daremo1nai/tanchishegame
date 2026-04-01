#pragma once

struct Point {
    int x = 0;
    int y = 0;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Direction {
    Stop = 0,
    Left,
    Right,
    Up,
    Down
};

enum class GameStatus {
    Start = 0,
    Running,
    Paused,
    GameOver,
    Quit
};
