#include "../include/myReadKey.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static struct termios saved_termios;

static int
match_sequence (const char *buf, size_t len, const char *seq)
{
  return (len == strlen (seq)) && (strncmp (buf, seq, len) == 0);
}

int
rk_readkey (key_t *key)
{
  if (!key)
    return -1;

  char buffer[16] = { 0 };
  ssize_t n = read (STDIN_FILENO, buffer, sizeof (buffer));
  if (n < 0)
    return -1;

  if (n == 1)
    {
      unsigned char c = buffer[0];

      if (c == 127 || c == 8 || c == '\x7f' || c == '\b')
        {
          *key = KEY_BACKSPACE;
          return 0;
        }

      if (c == '\n' || c == '\r')
        {
          *key = KEY_ENTER;
          return 0;
        }

      if (isprint (c))
        {
          if (c >= 'a' && c <= 'z')
            {
              c = toupper (c);
            }
          if (c >= 'A' && c <= 'Z')
            {
              *key = KEY_A + (c - 'A');
            }
          else if (c >= '0' && c <= '9')
            {
              *key = KEY_0 + (c - '0');
            }
          else if (c == '+')
            {
              *key = KEY_PLUS;
            }
          else if (c == '-')
            {
              *key = KEY_MINUS;
            }
          else
            {
              *key = KEY_NONE;
            }
          return 0;
        }
    }

  if (buffer[0] == 27)
    {
      if (n == 1)
        {
          *key = KEY_ESC;
          return 0;
        }
      if (match_sequence (buffer, n, "\033[15~"))
        {
          *key = KEY_F5;
          return 0;
        }
      if (match_sequence (buffer, n, "\033[17~"))
        {
          *key = KEY_F6;
          return 0;
        }
      if (match_sequence (buffer, n, "\033[A"))
        {
          *key = KEY_UP;
          return 0;
        }
      if (match_sequence (buffer, n, "\033[B"))
        {
          *key = KEY_DOWN;
          return 0;
        }
      if (match_sequence (buffer, n, "\033[C"))
        {
          *key = KEY_RIGHT;
          return 0;
        }
      if (match_sequence (buffer, n, "\033[D"))
        {
          *key = KEY_LEFT;
          return 0;
        }
    }

  *key = KEY_NONE;
  return 0;
}

int
rk_mytermsave (void)
{
  struct termios term;
  if (tcgetattr (STDIN_FILENO, &term) < 0)
    return -1;
  saved_termios = term;
  return 0;
}

int
rk_mytermrestore (void)
{
  if (tcsetattr (STDIN_FILENO, TCSANOW, &saved_termios) < 0)
    return -1;
  return 0;
}

int
rk_mytermregime (int regime, int vtime, int vmin, int echo, int sigint)
{
  struct termios term;
  if (tcgetattr (STDIN_FILENO, &term) < 0)
    return -1;

  if (regime == 1)
    {
      term.c_lflag &= ~(ICANON);
      if (!echo)
        term.c_lflag &= ~(ECHO);
      else
        term.c_lflag |= ECHO;
      if (!sigint)
        term.c_lflag &= ~(ISIG);
      else
        term.c_lflag |= ISIG;
      term.c_cc[VTIME] = vtime;
      term.c_cc[VMIN] = vmin;
    }
  else
    {
      term.c_lflag |= ICANON;
      term.c_lflag |= ECHO;
    }

  if (tcsetattr (STDIN_FILENO, TCSANOW, &term) < 0)
    return -1;
  return 0;
}

int
rk_readvalue (int *value, int timeout)
{
  if (!value)
    return -1;

  char buf[64] = { 0 };
  int pos = 0;
  key_t key;

  if (rk_mytermregime (1, timeout, 0, 1, 1) == -1)
    return -1;

  while (1)
    {
      if (rk_readkey (&key) == -1)
        return -1;
      if (key == KEY_ENTER)
        break;
      if ((key >= KEY_0 && key <= KEY_9) || key == KEY_PLUS
          || key == KEY_MINUS)
        {
          char c = '\0';
          if (key >= KEY_0 && key <= KEY_9)
            {
              c = '0' + (key - KEY_0);
            }
          else if (key == KEY_PLUS)
            {
              c = '+';
            }
          else if (key == KEY_MINUS)
            {
              c = '-';
            }
          if (pos < (int)(sizeof (buf) - 1))
            buf[pos++] = c;
        }
    }
  buf[pos] = '\0';

  rk_mytermrestore ();

  *value = atoi (buf);
  return 0;
}
