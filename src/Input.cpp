#include "Input.h"

#include <conio.h>

InputAction InputHandler::PollAction() const {
    if (!_kbhit()) {
        return InputAction::None;
    }

    int ch = _getch();
    if (ch == 0 || ch == 224) {
        int arrow = _getch();
        switch (arrow) {
            case 75:
                return InputAction::MoveLeft;
            case 77:
                return InputAction::MoveRight;
            case 72:
                return InputAction::MoveUp;
            case 80:
                return InputAction::MoveDown;
            default:
                return InputAction::None;
        }
    }

    switch (ch) {
        case 'a':
        case 'A':
            return InputAction::MoveLeft;
        case 'd':
        case 'D':
            return InputAction::MoveRight;
        case 'w':
        case 'W':
            return InputAction::MoveUp;
        case 's':
        case 'S':
            return InputAction::MoveDown;
        case 'p':
        case 'P':
            return InputAction::PauseToggle;
        case 'q':
        case 'Q':
        case 27:
            return InputAction::Quit;
        case 'k':
        case 'K':
            return InputAction::Save;
        case 'l':
        case 'L':
            return InputAction::Load;
        case 'r':
        case 'R':
            return InputAction::Restart;
        case 13:
            return InputAction::Start;
        default:
            return InputAction::None;
    }
}
