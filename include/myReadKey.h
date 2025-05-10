#ifndef MYREADKEY_H
#define MYREADKEY_H

#include <termios.h>

typedef enum keys
{
  KEY_NONE = 0,
  KEY_A = 1,
  KEY_B,
  KEY_C,
  KEY_D,
  KEY_E,
  KEY_F,
  KEY_G,
  KEY_H,
  KEY_I,
  KEY_J,
  KEY_K,
  KEY_L,
  KEY_M,
  KEY_N,
  KEY_O,
  KEY_P,
  KEY_Q,
  KEY_R,
  KEY_S,
  KEY_T,
  KEY_U,
  KEY_V,
  KEY_W,
  KEY_X,
  KEY_Y,
  KEY_Z,
  KEY_0,
  KEY_1,
  KEY_2,
  KEY_3,
  KEY_4,
  KEY_5,
  KEY_6,
  KEY_7,
  KEY_8,
  KEY_9,
  KEY_PLUS,
  KEY_MINUS,
  KEY_ENTER,
  KEY_BACKSPACE,
  KEY_ESC,
  KEY_F5,
  KEY_F6,
  KEY_LEFT,
  KEY_RIGHT,
  KEY_UP,
  KEY_DOWN
} key_t;

int rk_readkey (key_t *key);

int rk_mytermsave (void);

int rk_mytermrestore (void);

int rk_mytermregime (int regime, int vtime, int vmin, int echo, int sigint);

int rk_readvalue (int *value, int timeout);

#endif
