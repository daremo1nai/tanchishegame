#pragma once

#include <random>
#include <string>

#include "Food.h"
#include "Input.h"
#include "Renderer.h"
#include "SaveSystem.h"
#include "Snake.h"

class Game {
public:
    Game(int width, int height, int tickMs, std::string savePath);
    void Run();

private:
    void ResetNewGame();
    void HandleInput();
    void HandleAction(InputAction action);
    void Update();
    void Render();

    bool IsOpposite(Direction now, Direction next) const;
    bool IsInsideWall(const Point& p) const;

    int width_;
    int height_;
    int tickMs_;
    std::string savePath_;

    Snake snake_;
    Food food_;
    InputHandler input_;
    Renderer renderer_;
    SaveSystem saveSystem_;

    GameStatus status_ = GameStatus::Start;
    int score_ = 0;
    std::string tip_;

    std::mt19937 rng_;
};
