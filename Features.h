// Features.h  -  food, high scores and BFS auto play
#ifndef FEATURES_H
#define FEATURES_H
#include <cstdlib>
#include <fstream>
#include <iostream>
#include "Snake.h"

class Food : public GameObject {
    Position pos;
public:
    void place(const Snake& snake) {    // random empty cell
        do {
            pos.x = rand() % WIDTH;
            pos.y = rand() % HEIGHT;
        } while (snake.occupies(pos, false));
    }
    Position getPosition() const { return pos; }
    void draw(Board& board) const { board.set(pos, '*'); }
};

// Top 5 scores: array + bubble sort + file handling
class HighScores {
    int list[5];
    void sort() {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4 - i; j++)
                if (list[j] < list[j + 1]) {
                    int temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
    }
public:
    HighScores() {                      // load from file
        std::ifstream in("highscores.txt");
        for (int i = 0; i < 5; i++)
            if (!(in >> list[i])) list[i] = 0;
        sort();
    }
    void add(int score) {
        if (score <= list[4]) return;
        list[4] = score;
        sort();
        std::ofstream out("highscores.txt");
        for (int i = 0; i < 5; i++) out << list[i] << "\n";
    }
    void show() const {
        std::cout << "High Scores:\n";
        for (int i = 0; i < 5; i++) std::cout << " " << i + 1 << ". " << list[i] << "\n";
    }
};

// Breadth First Search: shortest path from the snake head to the food
class AutoPlayer {
public:
    // Returns the next cell to move to and marks the path with dots
    Position nextMove(const Snake& snake, Position food, Board& board) {
        const int dx[4] = { 0, 0, -1, 1 }, dy[4] = { -1, 1, 0, 0 };
        bool visited[HEIGHT][WIDTH] = {};
        Position parent[HEIGHT][WIDTH];
        Position head = snake.getHead();
        Queue<Position> q;
        q.enqueue(head);
        visited[head.y][head.x] = true;

        Position current;
        while (q.dequeue(current) && !same(current, food)) {
            for (int i = 0; i < 4; i++) {
                Position n = { current.x + dx[i], current.y + dy[i] };
                if (inside(n) && !visited[n.y][n.x] && !snake.occupies(n, true)) {
                    visited[n.y][n.x] = true;
                    parent[n.y][n.x] = current;
                    q.enqueue(n);
                }
            }
        }

        if (visited[food.y][food.x]) {  // walk back from food to head
            Position step = food;
            while (!same(parent[step.y][step.x], head)) {
                step = parent[step.y][step.x];
                if (board.get(step) == ' ') board.set(step, '.');
            }
            return step;
        }
        for (int i = 0; i < 4; i++) {   // no path: take any safe cell
            Position n = { head.x + dx[i], head.y + dy[i] };
            if (inside(n) && !snake.occupies(n, true)) return n;
        }
        Position crash = { -1, -1 };    // trapped
        return crash;
    }
};
#endif
