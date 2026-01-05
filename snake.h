#ifndef __SNAKE_H__
#define __SNAKE_H__

#include "winsys.h"
#include "cpoint.h"
#include "screen.h"
#include <ctime>
#include <vector>
#include <deque>
class CSnake : public CFramedWindow {
public:
    CSnake(CRect geom, char ch = ' ');
    virtual bool handleEvent(int c);
    virtual void paint();
    void move_snake(CPoint direction);
    void apples();
    bool isWithinBounds();
    void pauses();
    void restart();

private:
    CPoint applePosition;
    CPoint snakeHead;
    CPoint currentDirection;
    CPoint pausedDirection;
    int snakeLength;
    int seconds;
    int moveDelay;

    int points;
    int level;
    bool fail;
    bool pause;
    bool help;

    std::deque<CPoint> snakeBody;
};

#endif
