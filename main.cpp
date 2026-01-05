#include "winsys.h"
#include "snake.h"

int main ()
{
  CDesktop d;
 d.insert(new CSnake(CRect(CPoint(5, 5), CPoint(45, 20)), ' '));

  return 0;
}
