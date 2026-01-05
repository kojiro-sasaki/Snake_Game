#include "snake.h"
#include <cstdlib>
#include <ctime>
#include <ncurses.h>
#include <vector>
#include <deque>
CSnake::CSnake(CRect r, char _c /*=' '*/) : CFramedWindow(r, _c)
{
    srand(time(nullptr));
    applePosition = CPoint(rand() % geom.size.x + geom.topleft.x,
                           rand() % geom.size.y + geom.topleft.y);
    snakeHead = CPoint(2, 2);
    currentDirection = CPoint(0, 1);
    pausedDirection = CPoint(0, 0);

    snakeLength = 2;
    seconds = 0;
    moveDelay = 20;
    points = 0;
    level = 1;

    snakeBody.assign(snakeLength, snakeHead);

    fail = false;
    pause = false;
    help = false;
}

// Обработка событий
bool CSnake::handleEvent(int key)
{
    switch (key) {
    case KEY_UP:
        if (currentDirection == CPoint(0, 1) || pause)
            return true;
        currentDirection = CPoint(0, -1);
        return true;
    case KEY_DOWN:
        if (currentDirection == CPoint(0, -1) || pause)
            return true;
        currentDirection = CPoint(0, 1);
        return true;
    case KEY_RIGHT:
        if (currentDirection == CPoint(-1, 0) || pause)
            return true;
        currentDirection = CPoint(1, 0);
        return true;
    case KEY_LEFT:
        if (currentDirection == CPoint(1, 0) || pause)
            return true;
        currentDirection = CPoint(-1, 0);
        return true;
    case 'p':
        pauses();
        return true;
    case 'r':
        restart();
        return true;
    case 'h':
        help = !help;
        return true;
    };

    if (moveDelay <= seconds) {
        seconds = 0;
        return true;
    }
    else {
        seconds++;
        return false;
    }
}

// Движение змейки
void CSnake::move_snake(CPoint direction)
{
    if (!(direction.x == 0 && direction.y == 0)) {
       snakeBody.push_front(snakeHead);
        snakeHead += direction;

        if (snakeHead.x < geom.topleft.x)
            snakeHead.x += geom.size.x;
        if (snakeHead.x >= geom.topleft.x + geom.size.x)
            snakeHead.x -= geom.size.x;
        if (snakeHead.y < geom.topleft.y)
            snakeHead.y += geom.size.y;
        if (snakeHead.y >= geom.topleft.y + geom.size.y)
            snakeHead.y -= geom.size.y;

        while ((int)snakeBody.size() > snakeLength)
            snakeBody.pop_back();
    }
}

// Отрисовка
void CSnake::paint()
{
    // Очистка игрового поля
    for (int y = geom.topleft.y; y < geom.topleft.y + geom.size.y; y++) {
        for (int x = geom.topleft.x; x < geom.topleft.x + geom.size.x; x++) {
            gotoyx(y, x);
            printl("%c", c);
        }
    }

    // Информация о состоянии игры
    gotoyx(geom.topleft.y - 1, geom.topleft.x);
    printl("Level: %i Apples: %i %s", level, points, pause ? "Pause" : "");

    // Проверка на столкновение с телом
    for (auto i = snakeBody.begin(); i != snakeBody.end(); ++i) {
        if (snakeHead == *i && isWithinBounds()) {
            currentDirection = CPoint(0, 0);
            fail = true;
        }
    }

    if (fail) {
        gotoyx(geom.topleft.y + 6, geom.topleft.x + 1);
        printl("%s", "You died. Press r to restart");
    }
    else if (currentDirection == CPoint(0,0) && !pause) {
        gotoyx(geom.topleft.y + 6, geom.topleft.x + 1);
        printl("%s", "p: Pause");
        gotoyx(geom.topleft.y + 8, geom.topleft.x + 1);
        printl("%s", "h: Help");
        gotoyx(geom.topleft.y + 10, geom.topleft.x + 1);
        printl("%s", "r: Restart");
        gotoyx(geom.topleft.y + 12, geom.topleft.x + 1);
        printl("%s", "Use arrows to move");
    }
    else {
        move_snake(currentDirection);
        if (help) {
            gotoyx(geom.topleft.y + 14, geom.topleft.x + 1);
            printl("Snake Head: %i %i", snakeHead.x, snakeHead.y);
        }
    }

    // Отрисовка змейки
    for (auto &pt : snakeBody) {
        gotoyx(pt.y, pt.x);
        printl("%c", '#');
    }

    gotoyx(snakeHead.y, snakeHead.x);
    printl("%c", '*');

    // Проверка поедания яблока
    if (snakeHead == applePosition) {
        applePosition = CPoint(rand() % geom.size.x + geom.topleft.x,
                               rand() % geom.size.y + geom.topleft.y);
        snakeLength++;
        points++;
    }

    apples();

    if (points % 5 == 0 && level < points / 5 + 1) {
        level++;
        moveDelay -= 4;
    }
}

// Рисуем яблоко
void CSnake::apples()
{
    gotoyx(applePosition.y, applePosition.x);
    printl("%c", 'O');
}

// Проверка выхода за границы
bool CSnake::isWithinBounds()
{
    return (snakeHead.x >= geom.topleft.x && snakeHead.x < geom.topleft.x + geom.size.x) &&
           (snakeHead.y >= geom.topleft.y && snakeHead.y < geom.topleft.y + geom.size.y);
}

// Пауза
void CSnake::pauses()
{
    pause = !pause;
    if (pausedDirection == CPoint(0,0)) {
        pausedDirection = currentDirection;
        currentDirection = CPoint(0,0);
    }
    else {
        currentDirection = pausedDirection;
        pausedDirection = CPoint(0,0);
    }
}

// Перезапуск игры
void CSnake::restart()
{
    applePosition = CPoint(rand() % geom.size.x + geom.topleft.x,
                           rand() % geom.size.y + geom.topleft.y);
    snakeHead = CPoint(2,2);
    snakeLength = 2;
    seconds = 0;
    moveDelay = 20;
    points = 0;
    level = 1;
    snakeBody.clear();
    snakeBody.assign(snakeLength, snakeHead);
    currentDirection = CPoint(0,0);
    fail = false;
    pause = false;
    help = false;
}
