#include "Snake.h"

void Snake::Reset(int startX, int startY) {
    body_.clear();
    body_.push_back({startX, startY});
    direction_ = Direction::Stop;
    growNextMove_ = false;
}

void Snake::SetDirection(Direction newDirection) {
    direction_ = newDirection;
}

Direction Snake::GetDirection() const {
    return direction_;
}

void Snake::Move() {
    if (body_.empty()) {
        return;
    }

    Point nextHead = body_.front();
    switch (direction_) {
        case Direction::Left:
            --nextHead.x;
            break;
        case Direction::Right:
            ++nextHead.x;
            break;
        case Direction::Up:
            --nextHead.y;
            break;
        case Direction::Down:
            ++nextHead.y;
            break;
        case Direction::Stop:
            return;
    }

    body_.push_front(nextHead);
    if (!growNextMove_) {
        body_.pop_back();
    } else {
        growNextMove_ = false;
    }
}

void Snake::Grow() {
    growNextMove_ = true;
}

const Point& Snake::Head() const {
    return body_.front();
}

const std::deque<Point>& Snake::Body() const {
    return body_;
}

std::vector<Point> Snake::BodyAsVector() const {
    return std::vector<Point>(body_.begin(), body_.end());
}

void Snake::SetBody(const std::vector<Point>& body) {
    body_.assign(body.begin(), body.end());
    if (body_.empty()) {
        body_.push_back({0, 0});
    }
    growNextMove_ = false;
}

bool Snake::Contains(int x, int y, bool ignoreHead) const {
    if (body_.empty()) {
        return false;
    }

    for (std::size_t i = 0; i < body_.size(); ++i) {
        if (ignoreHead && i == 0) {
            continue;
        }
        if (body_[i].x == x && body_[i].y == y) {
            return true;
        }
    }
    return false;
}

bool Snake::CheckSelfCollision() const {
    if (body_.size() <= 1) {
        return false;
    }
    const Point& head = body_.front();
    for (std::size_t i = 1; i < body_.size(); ++i) {
        if (body_[i] == head) {
            return true;
        }
    }
    return false;
}
