#include "../include/mySimpleComputer.h"

int
sc_commandValidate (int command)
{
  const int valid_commands[]
      = { 0x00, 0x01, 0x0A, 0x0B, 0x14, 0x15, 0x1E, 0x1F, 0x20, 0x21,
          0x28, 0x29, 0x2A, 0x2B, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
          0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42,
          0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C };

  for (size_t i = 0; i < sizeof (valid_commands) / sizeof (valid_commands[0]);
       i++)
    {
      if (command == valid_commands[i])
        {
          return 0;
        }
    }
  return -1;
}
int
sc_commandEncode (int sign, int command, int operand, int *value)
{
  if ((sign != 0 && sign != 1) || sc_commandValidate (command) == -1
      || operand < 0 || operand > MAX_OPERAND)
    {
      return -1;
    }

  int abs_value = (command << 7) | operand;

  *value = (sign == 1) ? -abs_value : abs_value;

  return 0;
}
int
sc_commandDecode (int value, int *sign, int *command, int *operand)
{
  *sign = (value < 0) ? 1 : 0;

  int k = 0;

  for(int i = 0; i < N; i++){
    int value2 = RAM[i];
    unsigned int abs_value = value2 & 0x7FFF;
    *command = (abs_value >> 7) & 0x7F;
    *operand = abs_value & 0x7F;
    if (sc_commandValidate (*command))
    {
      k++;
    }
  }

  unsigned int abs_value = value & 0x7FFF;
  *command = (abs_value >> 7) & 0x7F;
  *operand = abs_value & 0x7F;

  if (k > 0)
    {
      return -1;
    }

  return 0;
}
