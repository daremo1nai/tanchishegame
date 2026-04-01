#pragma once

#include <string>

#include "Food.h"
#include "Snake.h"
#include "Types.h"

class Renderer {
public:
    Renderer(int width, int height);

    std::string BuildFrame(const Snake& snake, const Food& food, int score, GameStatus status, const std::string& tip) const;

private:
    int width_;
    int height_;
};
