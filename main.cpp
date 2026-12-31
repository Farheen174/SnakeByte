// main.cpp  -  SnakeByte menu and game loop (Windows)
#include <cctype>
#include <ctime>
#include <string>
#include <conio.h>
#include <windows.h>
#include "Features.h"
using namespace std;

class Game {
    Board board;
    Snake snake;
    Food food;
    HighScores scores;
    AutoPlayer ai;
    Queue<char> keys;
    int score;

    void show(bool autoMode) {
        COORD top = { 0, 0 };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), top);
        cout << "SNAKEBYTE  " << (autoMode ? "[AUTO BFS]" : "[PLAYER]")
             << "  Score: " << score << "  Length: " << snake.getLength() << "\n"
             << board.text() << "W A S D = Move   P = Pause   Q = Quit\n";
    }

    void play(bool autoMode) {
        snake.reset();
        food.place(snake);
        score = 0;
        int dx = 1, dy = 0;             // start moving right
        bool quit = false;
        char key;
        while (keys.dequeue(key)) {}    // empty old keys
        system("cls");

        while (!quit) {
            board.clear();
            GameObject* objects[2] = { &food, &snake };
            for (int i = 0; i < 2; i++) objects[i]->draw(board);

            Position head = snake.getHead();
            Position next = { head.x + dx, head.y + dy };
            if (autoMode) next = ai.nextMove(snake, food.getPosition(), board);
            show(autoMode);
            Sleep(autoMode ? 60 : 150);

            while (_kbhit()) keys.enqueue((char)tolower(_getch()));
            while (keys.dequeue(key)) {
                if (key == 'q') { quit = true; break; }
                if (key == 'p') { cout << "Paused, press any key..."; _getch(); system("cls"); }
                if (autoMode) continue;
                int nx = dx, ny = dy;
                if (key == 'w' && dy == 0)      { nx = 0;  ny = -1; }
                else if (key == 's' && dy == 0) { nx = 0;  ny = 1;  }
                else if (key == 'a' && dx == 0) { nx = -1; ny = 0;  }
                else if (key == 'd' && dx == 0) { nx = 1;  ny = 0;  }
                if (nx != dx || ny != dy) { dx = nx; dy = ny; break; }  // one turn per step
            }
            if (quit) break;
            if (!autoMode) { next.x = head.x + dx; next.y = head.y + dy; }

            bool ate = same(next, food.getPosition());
            if (!inside(next) || snake.occupies(next, !ate)) break;     // collision
            snake.addHead(next);
            if (ate) {
                score += 10;
                if (snake.getLength() == WIDTH * HEIGHT) break;         // board full
                food.place(snake);
            } else {
                snake.removeTail();
            }
        }

        cout << "\nGAME OVER!  Final Score: " << score << "\n";
        if (autoMode) cout << "Auto play scores are not saved.\n";
        else scores.add(score);
        scores.show();
    }

public:
    void run() {
        string choice;
        while (true) {
            system("cls");
            cout << "===== SNAKEBYTE =====\n1. Start Game\n2. Auto Play (BFS)\n"
                 << "3. High Scores\n4. Exit\nEnter your choice: ";
            if (!getline(cin, choice) || choice == "4") break;
            if (choice == "1" || choice == "2") {
                char key;
                do {
                    play(choice == "2");
                    cout << "Press R to restart or M for menu\n";
                    do key = (char)tolower(_getch()); while (key != 'r' && key != 'm');
                } while (key == 'r');
            } else {
                if (choice == "3") scores.show();
                else cout << "Invalid choice!\n";
                cout << "Press Enter...";
                getline(cin, choice);
            }
        }
    }
};

int main() {
    srand((unsigned)time(NULL));
    Game game;
    game.run();
    return 0;
}
