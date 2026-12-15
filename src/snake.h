#ifndef __SNAKE_H__
#define __SNAKE_H__

#include "winsys.h"
#include "timer.h"
#include <random>
#include <string>
#include <vector>
//--------UTILITY-----------
#define MAX_INTERVAL 200u
#define MIN_INTERVAL 20u

template <typename T>
T clamp(T value, T min, T max){
    if(value < min) return min;
    if(value > max) return max;
    return value;
}
//---------------------------



enum class ModalVariant{
    PAUSED,
    LOST
};
enum class Direction{
    LEFT,
    RIGHT,
    UP,
    DOWN
};

class CModalWindow:public CFramedWindow{
private:
    std::string title;
    bool visible;
    CPoint size;
    ModalVariant variant;
    unsigned int score;
    unsigned int best_score;
public:
    CModalWindow(CRect r, char _c = ' ');

    void paint();
    void toggleVisibility();
    void winGotoxy(int x, int y);
    void setVariant(ModalVariant variant);
    void setScores(unsigned int score, unsigned int best_score);

    CPoint getSize();
};

struct Segment{
    CPoint position;
    CPoint prev_position;
};
struct Body{
    std::vector<Segment> segments;
};
struct Food{
    char symbol;
    CPoint position;
};

class CSnake:public CFramedWindow
{
private:
    Body body;
    Direction direction;
    Direction next_direction;
    CModalWindow modal_window;
    Timer movement_timer;
    unsigned int best_score;
    Food food;
    std::mt19937 rng;
    bool lost;
    bool paused;
    unsigned int score;

public:
    CSnake(CRect r, char _c = ' ');

    int getBodySize();
    void reset();
    bool isMoveLegal();
    void eat();
    bool isFieldOccupied(CPoint pos);
    void spawnFood();
    unsigned int getScore();
    unsigned int getBestScore();
    bool checkCollision();

    void paint() override;
    void update() override;
    bool handleEvent(int key) override;
};

#endif