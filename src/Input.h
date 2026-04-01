#pragma once

enum class InputAction {
    None = 0,
    MoveLeft,
    MoveRight,
    MoveUp,
    MoveDown,
    PauseToggle,
    Quit,
    Save,
    Load,
    Start,
    Restart
};

class InputHandler {
public:
    InputAction PollAction() const;
};
