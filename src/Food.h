#pragma once

#include <deque>
#include <random>

#include "Types.h"

class Food {
public:
    void Respawn(int width, int height, const std::deque<Point>& snakeBody, std::mt19937& rng);

    const Point& Position() const;
    void SetPosition(const Point& point);

private:
    Point position_{};
};
