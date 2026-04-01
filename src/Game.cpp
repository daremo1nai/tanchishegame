#include "Game.h"

#include <chrono>
#include <iostream>
#include <thread>

#include <windows.h>

namespace {
void HideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void MoveCursorToTopLeft() {
    COORD coord{0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
}  // namespace

Game::Game(int width, int height, int tickMs, std::string savePath)
    : width_(width),
      height_(height),
      tickMs_(tickMs),
      savePath_(std::move(savePath)),
      renderer_(width, height),
      rng_(static_cast<unsigned int>(
          std::chrono::steady_clock::now().time_since_epoch().count())) {}

void Game::Run() {
    HideCursor();
    ResetNewGame();
    status_ = GameStatus::Start;
    tip_ = "Press ENTER to start. Press L to load existing save.";

    while (status_ != GameStatus::Quit) {
        HandleInput();
        if (status_ == GameStatus::Running) {
            Update();
        }
        Render();
        std::this_thread::sleep_for(std::chrono::milliseconds(tickMs_));
    }
}

void Game::ResetNewGame() {
    snake_.Reset(width_ / 2, height_ / 2);
    food_.Respawn(width_, height_, snake_.Body(), rng_);
    score_ = 0;
    tip_ = "New game ready.";
}

void Game::HandleInput() {
    InputAction action = input_.PollAction();
    if (action != InputAction::None) {
        HandleAction(action);
    }
}

void Game::HandleAction(InputAction action) {
    if (action == InputAction::Quit) {
        status_ = GameStatus::Quit;
        return;
    }

    if (action == InputAction::Save) {
        GameState state;
        state.snake = snake_.BodyAsVector();
        state.food = food_.Position();
        state.direction = snake_.GetDirection();
        state.score = score_;
        state.status = status_;

        tip_ = saveSystem_.SaveToText(savePath_, state)
                   ? "Save success: " + savePath_
                   : "Save failed.";
        return;
    }

    if (action == InputAction::Load) {
        GameState state;
        if (saveSystem_.LoadFromText(savePath_, state)) {
            snake_.SetBody(state.snake);
            snake_.SetDirection(state.direction);
            food_.SetPosition(state.food);
            score_ = state.score;
            status_ = (state.status == GameStatus::Paused || state.status == GameStatus::GameOver)
                          ? GameStatus::Paused
                          : GameStatus::Running;
            tip_ = "Load success: " + savePath_;
        } else {
            tip_ = "Load failed. Save file not found or invalid.";
        }
        return;
    }

    if (status_ == GameStatus::Start) {
        if (action == InputAction::Start || action == InputAction::MoveLeft ||
            action == InputAction::MoveRight || action == InputAction::MoveUp ||
            action == InputAction::MoveDown) {
            status_ = GameStatus::Running;
            tip_ = "Game started.";
        }
    }

    if (action == InputAction::Restart) {
        ResetNewGame();
        status_ = GameStatus::Running;
        tip_ = "Game restarted.";
        return;
    }

    if (action == InputAction::PauseToggle) {
        if (status_ == GameStatus::Running) {
            status_ = GameStatus::Paused;
            tip_ = "Paused.";
        } else if (status_ == GameStatus::Paused) {
            status_ = GameStatus::Running;
            tip_ = "Resumed.";
        }
        return;
    }

    Direction next = snake_.GetDirection();
    switch (action) {
        case InputAction::MoveLeft:
            next = Direction::Left;
            break;
        case InputAction::MoveRight:
            next = Direction::Right;
            break;
        case InputAction::MoveUp:
            next = Direction::Up;
            break;
        case InputAction::MoveDown:
            next = Direction::Down;
            break;
        default:
            return;
    }

    Direction now = snake_.GetDirection();
    if (!IsOpposite(now, next) || now == Direction::Stop) {
        snake_.SetDirection(next);
        if (status_ == GameStatus::Start) {
            status_ = GameStatus::Running;
        }
    }
}

void Game::Update() {
    snake_.Move();

    const Point& head = snake_.Head();
    if (!IsInsideWall(head) || snake_.CheckSelfCollision()) {
        status_ = GameStatus::GameOver;
        tip_ = "Game over. Press R to restart or L to load.";
        return;
    }

    if (head == food_.Position()) {
        snake_.Grow();
        score_ += 10;
        food_.Respawn(width_, height_, snake_.Body(), rng_);
        tip_ = "Ate food +10.";
    }
}

void Game::Render() {
    MoveCursorToTopLeft();
    std::cout << renderer_.BuildFrame(snake_, food_, score_, status_, tip_);
    std::cout.flush();
}

bool Game::IsOpposite(Direction now, Direction next) const {
    return (now == Direction::Left && next == Direction::Right) ||
           (now == Direction::Right && next == Direction::Left) ||
           (now == Direction::Up && next == Direction::Down) ||
           (now == Direction::Down && next == Direction::Up);
}

bool Game::IsInsideWall(const Point& p) const {
    return p.x > 0 && p.x < width_ - 1 && p.y > 0 && p.y < height_ - 1;
}
