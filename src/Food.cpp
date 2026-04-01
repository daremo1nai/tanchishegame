#include "Food.h"

void Food::Respawn(int width, int height, const std::deque<Point>& snakeBody, std::mt19937& rng) {
    if (width <= 2 || height <= 2) {
        position_ = {1, 1};
        return;
    }

    std::uniform_int_distribution<int> distX(1, width - 2);
    std::uniform_int_distribution<int> distY(1, height - 2);

    while (true) {
        Point candidate{distX(rng), distY(rng)};
        bool onSnake = false;
        for (const Point& segment : snakeBody) {
            if (segment == candidate) {
                onSnake = true;
                break;
            }
        }
        if (!onSnake) {
            position_ = candidate;
            return;
        }
    }
}

const Point& Food::Position() const {
    return position_;
}

void Food::SetPosition(const Point& point) {
    position_ = point;
}
