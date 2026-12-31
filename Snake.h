// Snake.h  -  queue, board and linked list snake
#ifndef SNAKE_H
#define SNAKE_H
#include <cstddef>
#include <string>

const int WIDTH = 30, HEIGHT = 15;

struct Position { int x, y; };

inline bool same(Position a, Position b) { return a.x == b.x && a.y == b.y; }
inline bool inside(Position p) { return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT; }

// Our own queue (First In, First Out), used for keys and BFS
template <class T>
class Queue {
    struct QNode { T data; QNode* next; };
    QNode *front, *rear;
public:
    Queue() : front(NULL), rear(NULL) {}
    ~Queue() { T temp; while (dequeue(temp)) {} }
    void enqueue(T value) {
        QNode* n = new QNode;
        n->data = value;
        n->next = NULL;
        if (front == NULL) front = n;
        else rear->next = n;
        rear = n;
    }
    bool dequeue(T& value) {
        if (front == NULL) return false;
        QNode* old = front;
        value = old->data;
        front = old->next;
        delete old;
        return true;
    }
};

// Board stored as a 2D array
class Board {
    char grid[HEIGHT][WIDTH];
public:
    void clear() {
        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++) grid[y][x] = ' ';
    }
    void set(Position p, char c) { grid[p.y][p.x] = c; }
    char get(Position p) const { return grid[p.y][p.x]; }
    std::string text() const {
        std::string wall(WIDTH + 2, '#'), out = wall + "\n";
        for (int y = 0; y < HEIGHT; y++)
            out += "#" + std::string(grid[y], WIDTH) + "#\n";
        return out + wall + "\n";
    }
};

// Abstract base class
class GameObject {
public:
    virtual ~GameObject() {}
    virtual void draw(Board& board) const = 0;
};

struct Node { Position pos; Node* next; };

// Snake body as a linked list: head is first, tail is last
class Snake : public GameObject {
    Node* head;
    int length;
public:
    Snake() : head(NULL), length(0) {}
    ~Snake() { clear(); }

    void clear() {
        while (head != NULL) {
            Node* old = head;
            head = head->next;
            delete old;
        }
        length = 0;
    }
    void reset() {                      // 3 segments in the middle
        clear();
        for (int i = 2; i >= 0; i--) {
            Position p = { WIDTH / 2 - i, HEIGHT / 2 };
            addHead(p);
        }
    }
    void addHead(Position p) {          // O(1)
        Node* n = new Node;
        n->pos = p;
        n->next = head;
        head = n;
        length++;
    }
    void removeTail() {                 // O(n)
        Node* current = head;
        while (current->next->next != NULL) current = current->next;
        delete current->next;
        current->next = NULL;
        length--;
    }
    // Linear search. The tail is skipped when it is about to move away.
    bool occupies(Position p, bool skipTail) const {
        for (Node* c = head; c != NULL; c = c->next) {
            if (skipTail && c->next == NULL) break;
            if (same(c->pos, p)) return true;
        }
        return false;
    }
    Position getHead() const { return head->pos; }
    int getLength() const { return length; }

    void draw(Board& board) const {     // polymorphism
        for (Node* c = head; c != NULL; c = c->next)
            board.set(c->pos, c == head ? '@' : 'O');
    }
};
#endif
