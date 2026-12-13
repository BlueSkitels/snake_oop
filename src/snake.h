#ifndef __SNAKE_H__
#define __SNAKE_H__

#include "winsys.h"
#include <vector>

enum class Direction{
    LEFT,
    RIGHT,
    UP,
    DOWN
};
struct Segment{
    CPoint position;
    CPoint prev_position;
};
struct Body{
    std::vector<Segment> segments;
};

class CSnake:public CFramedWindow
{
private:
    Body body;
    Direction direction;
public:
    CSnake(CRect r, char _c = ' ');

    int getBodySize();

    void paint() override;
    void update() override;
    bool handleEvent(int key) override;
};

#endif