#include "SaveSystem.h"

#include <fstream>
#include <sstream>

bool SaveSystem::SaveToText(const std::string& path, const GameState& state) const {
    std::ofstream out(path);
    if (!out.is_open()) {
        return false;
    }

    out << "score=" << state.score << "\n";
    out << "dir=" << static_cast<int>(state.direction) << "\n";
    out << "status=" << static_cast<int>(state.status) << "\n";
    out << "snake=";
    for (std::size_t i = 0; i < state.snake.size(); ++i) {
        out << state.snake[i].x << "," << state.snake[i].y;
        if (i + 1 < state.snake.size()) {
            out << ";";
        }
    }
    out << "\n";
    out << "food=" << state.food.x << "," << state.food.y << "\n";
    return true;
}

bool SaveSystem::LoadFromText(const std::string& path, GameState& state) const {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;
    }

    GameState loaded;
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t pos = line.find('=');
        if (pos == std::string::npos) {
            continue;
        }

        const std::string key = line.substr(0, pos);
        const std::string value = line.substr(pos + 1);

        if (key == "score") {
            loaded.score = std::stoi(value);
        } else if (key == "dir") {
            loaded.direction = static_cast<Direction>(std::stoi(value));
        } else if (key == "status") {
            loaded.status = static_cast<GameStatus>(std::stoi(value));
        } else if (key == "food") {
            std::stringstream ss(value);
            std::string sx;
            std::string sy;
            if (std::getline(ss, sx, ',') && std::getline(ss, sy)) {
                loaded.food = {std::stoi(sx), std::stoi(sy)};
            }
        } else if (key == "snake") {
            loaded.snake.clear();
            std::stringstream ss(value);
            std::string segment;
            while (std::getline(ss, segment, ';')) {
                std::stringstream ps(segment);
                std::string sx;
                std::string sy;
                if (std::getline(ps, sx, ',') && std::getline(ps, sy)) {
                    loaded.snake.push_back({std::stoi(sx), std::stoi(sy)});
                }
            }
        }
    }

    if (loaded.snake.empty()) {
        return false;
    }

    state = loaded;
    return true;
}
