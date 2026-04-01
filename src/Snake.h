#pragma once

#include <deque>
#include <vector>

#include "Types.h"

class Snake {
public:
    void Reset(int startX, int startY);
    void SetDirection(Direction newDirection);
    Direction GetDirection() const;

    void Move();
    void Grow();

    const Point& Head() const;
    const std::deque<Point>& Body() const;
    std::vector<Point> BodyAsVector() const;
    void SetBody(const std::vector<Point>& body);

    bool Contains(int x, int y, bool ignoreHead = false) const;
    bool CheckSelfCollision() const;

private:
    std::deque<Point> body_;
    Direction direction_ = Direction::Stop;
    bool growNextMove_ = false;
};
