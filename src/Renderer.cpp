#include "Renderer.h"

#include <sstream>
#include <vector>

Renderer::Renderer(int width, int height) : width_(width), height_(height) {}

std::string Renderer::BuildFrame(const Snake& snake, const Food& food, int score, GameStatus status, const std::string& tip) const {
    std::vector<std::string> grid(height_, std::string(width_, ' '));

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (y == 0 || y == height_ - 1 || x == 0 || x == width_ - 1) {
                grid[y][x] = '#';
            }
        }
    }

    const Point& foodPos = food.Position();
    if (foodPos.y > 0 && foodPos.y < height_ - 1 && foodPos.x > 0 && foodPos.x < width_ - 1) {
        grid[foodPos.y][foodPos.x] = 'F';
    }

    const auto& body = snake.Body();
    for (std::size_t i = 0; i < body.size(); ++i) {
        const Point& p = body[i];
        if (p.y <= 0 || p.y >= height_ - 1 || p.x <= 0 || p.x >= width_ - 1) {
            continue;
        }
        grid[p.y][p.x] = (i == 0) ? 'O' : 'o';
    }

    std::ostringstream out;
    out << "Score: " << score << "\n";
    out << "Status: ";
    switch (status) {
        case GameStatus::Start:
            out << "Start";
            break;
        case GameStatus::Running:
            out << "Running";
            break;
        case GameStatus::Paused:
            out << "Paused";
            break;
        case GameStatus::GameOver:
            out << "GameOver";
            break;
        case GameStatus::Quit:
            out << "Quit";
            break;
    }
    out << "\n";

    for (const auto& line : grid) {
        out << line << "\n";
    }

    out << "Controls: WASD/Arrows move | P pause | K save | L load | R restart | Q or ESC quit\n";
    out << tip << "\n";
    return out.str();
}
