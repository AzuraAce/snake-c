#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#include "snake.h"

#define HEIGHT 20
#define WIDTH 40

struct termios oldt, newt;

void
print_field (Snake *snake, Pos *apple)
{
  int is_snake;

  // Clear screen
  printf ("\033[H\033[2J");

  for (int i = 0; i < HEIGHT; i++)
    {
      for (int j = 0; j < WIDTH; j++)
        {
          is_snake = 0;
          for (int k = 0; k < snake->length; k++)
            {
              if (i == snake->body[k].y && j == snake->body[k].x)
                {
                  is_snake = 1;
                  putchar ('0');
                  break;
                }
            }
          if (!is_snake && apple->x == j && apple->y == i)
            putchar ('*');
          else if (!is_snake)
            putchar ('-');
        }
      putchar ('\n');
    }
}

Snake *
create_snake ()
{
  Snake *snake = (Snake *)malloc (sizeof (Snake));
  snake->length = 1;
  snake->body = (Pos *)malloc (snake->length * sizeof (Pos));

  Pos pos = { 3, 2 };
  snake->body[0] = pos;

  return snake;
}

void
update_snake (Snake *snake, int dx, int dy)
{
  for (int i = snake->length - 1; i > 0; i--)
    {
      snake->body[i] = snake->body[i - 1];
    }

  // New head
  snake->body[0].x += dx;
  snake->body[0].y += dy;
}

void
init_game ()
{
  // Hide cursor
  printf ("\033[?25l");
  fflush (stdout);

  tcgetattr (STDIN_FILENO, &oldt);

  memcpy (&newt, &oldt, sizeof (struct termios));

  // Disable canonical mode and echo
  newt.c_lflag &= ~(ICANON | ECHO);

  tcsetattr (STDIN_FILENO, TCSANOW, &newt);
  fcntl (STDIN_FILENO, F_SETFL, O_NONBLOCK);
}

void
exit_game ()
{
  // Restore old terminal properties
  tcsetattr (STDIN_FILENO, TCSANOW, &oldt);

  // Show cursor again
  printf ("\033[?25h");
  fflush (stdout);
}

int
main (void)
{
  int quit = 0;
  Snake *snake = create_snake ();
  int dx = 1, dy = 0;
  Pos apple;

  srand (time (NULL));
  apple.x = rand () % WIDTH;
  apple.y = rand () % HEIGHT;

  init_game ();
  while (quit == 0)
    {
      print_field (snake, &apple);
      usleep (150000);

      if (snake->body[0].x == apple.x && snake->body[0].y == apple.y)
        {
          snake->length++;
          snake->body
              = (Pos *)realloc (snake->body, snake->length * sizeof (Pos));

          // Set newly added tail pos to previous last tail
          // to make sure new tail isnt garbage from realloc
          snake->body[snake->length - 1] = snake->body[snake->length - 2];

          apple.x = rand () % WIDTH;
          apple.y = rand () % HEIGHT;
        }

      char c;
      if (read (STDIN_FILENO, &c, 1) > 0)
        {
          switch (c)
            {
            case 'q':
              quit = 1;
              break;
            case 'w':
              dx = 0;
              dy = -1;
              break;
            case 'a':
              dx = -1;
              dy = 0;
              break;
            case 's':
              dx = 0;
              dy = 1;
              break;
            case 'd':
              dx = 1;
              dy = 0;
              break;
            }
        }

      update_snake (snake, dx, dy);

      if (snake->body[0].x < 0 || snake->body[0].x >= WIDTH
          || snake->body[0].y < 0 || snake->body[0].y >= HEIGHT)
        quit = 1;

      for (int i = 1; i < snake->length; i++)
        {
          if (snake->body[0].x == snake->body[i].x
              && snake->body[0].y == snake->body[i].y)
            {
              quit = 1;
              break;
            }
        }
    }

  printf ("\nGame Over!\n");
  exit_game ();

  return 0;
}
