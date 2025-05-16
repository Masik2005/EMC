#include "include.h"

int
DEC_char_to_int_7bit (const char input[100])
{
    int i = 0;
    while (input[i] == ' ')
        i++;

    if (input[i] == '-')
    {
        i++;
    }

    if (!isdigit (input[i]))
    {
        return -1;
    }

    for (; input[i] != '\0'; i++)
    {
        if (!isdigit (input[i]))
        {
            return -1;
        }
    }

    char *endptr;
    long value = strtol (input, &endptr, 10);

    if (*endptr != '\0' || value < 0 || value > 127)
    {
        return -1;
    }

    return (int)value;
}

int
DEC_char_to_int_15bit (const char input[100])
{
    int i = 0;

    while (input[i] == ' ')
        i++;

    if (input[i] == '-' || input[i] == '+')
    {
        if (!isdigit (input[i + 1]))
        {
            return -99999;
        }
        i++;
    }
    else if (!isdigit (input[i]))
    {
        return -99999;
    }

    for (; input[i] != '\0'; i++)
    {
        if (!isdigit (input[i]))
        {
            return -99999;
        }
    }

    char *endptr;
    long value = strtol (input, &endptr, 10);

    if (*endptr != '\0' || value < -16384 || value > 16383)
    {
        return -99999;
    }

    return (int)value;
}

void
bin_to_hex (const char mas[7], char out[3])
{
    int decimal = 0;

    for (int i = 0; i < 7; i++)
    {
        if (mas[i] == '1')
        {
            decimal = (decimal << 1) | 1;
        }
        else if (mas[i] == '0')
        {
            decimal = (decimal << 1);
        }
        else
        {
            out[0] = out[1] = '?';
            out[2] = '\0';
            return;
        }
    }

    snprintf (out, 3, "%02X", decimal);
}

int
hex_to_dec (const char mas[6])
{

    if (strncmp (mas, "-----", 5) == 0)
    {
        return -99999;
    }

    int result = 0;
    int is_negative = (mas[0] == '-') ? 1 : 0;

    for (int i = 1; i <= 4; i++)
    {
        char c = toupper (mas[i]);
        int digit;

        if (c >= '0' && c <= '9')
        {
            digit = c - '0';
        }
        else if (c >= 'A' && c <= 'F')
        {
            digit = 10 + (c - 'A');
        }
        else
        {
            return -99999;
        }

        result = result * 16 + digit;
    }

    return is_negative ? -result : result;
}

void
decimalToOctal (int num, char *result)
{

    if (num == 0)
    {
        result[0] = '0';
        result[1] = '\0';
        return;
    }

    int i = 0;
    char temp[32];

    while (num > 0)
    {
        temp[i++] = (num % 8) + '0';
        num /= 8;
    }

    int j = 0;
    while (i > 0)
    {
        result[j++] = temp[--i];
    }
    result[j] = '\0';
}

void
decimalToHexWindow (int num, char *result)
{
    if (num == 0)
    {
        result[0] = '0';
        result[1] = '\0';
        return;
    }

    int i = 0;
    char temp[32];
    const char hex_digits[] = "0123456789ABCDEF";

    while (num > 0)
    {
        temp[i++] = hex_digits[num % 16];
        num /= 16;
    }

    int j = 0;
    while (i > 0)
    {
        result[j++] = temp[--i];
    }
    result[j] = '\0';
}

char *
intToString (int num)
{
    char *str = (char *)malloc (12 * sizeof (char));
    if (!str)
        return NULL;

    snprintf (str, 12, "%+d", num);
    return str;
}

void
hexMinus (char *mas, int k)
{
    for (int i = 0; i < 4; i++)
    {
        mas[i] = masHEX[k][i + 1];
    }
    mas[4] = '\0';
}

char *
decimalToBinary (int num)
{
    char *binary = (char *)malloc (17 * sizeof (char));
    if (!binary)
        return NULL;

    unsigned int unum = (num < 0) ? -num : num;

    for (int i = 14; i >= 1; i--)
    {
        binary[i] = (unum % 2) ? '1' : '0';
        unum /= 2;
    }

    binary[0] = (num < 0) ? '1' : '0';

    if (num < 0)
    {
        for (int i = 1; i < 15; i++)
        {
            binary[i] = (binary[i] == '0') ? '1' : '0';
        }

        int carry = 1;
        for (int i = 14; i >= 1; i--)
        {
            if (carry == 0)
                break;
            if (binary[i] == '0')
            {
                binary[i] = '1';
                carry = 0;
            }
            else
            {
                binary[i] = '0';
            }
        }
    }

    binary[15] = '\0';
    return binary;
}

char *
binReverse (char *input)
{
    char *binary = (char *)malloc (17 * sizeof (char));
    if (!binary)
        return NULL;

    binary[0] = input[0];

    for (int i = 1; i < 15; i++)
    {
        binary[i] = input[15 - i];
    }

    binary[15] = input[15];

    binary[16] = '\0';
    return binary;
}

int
binary_to_decimal (const char *binary_str)
{
    int decimal = 0;
    while (*binary_str)
    {
        decimal = decimal * 2 + (*binary_str - '0');
        binary_str++;
    }
    return decimal;
}

void
Format (int numberItem)
{
    sc_memoryLoad ("mySimpleComputer/bin/DataBase.dat");

    attron (COLOR_PAIR (1));

    char *strDEC = intToString (RAM[numberItem]);
    char strHEX[5];
    hexMinus (strHEX, numberItem);
    char *strBIN = decimalToBinary (RAM[numberItem]);

    int intTemp10 = binary_to_decimal (strBIN);

    char octal[6], hex[6];
    decimalToOctal (intTemp10, octal);
    decimalToHexWindow (intTemp10, hex);

    char zero[57];
    for (int i = 0; i < 57; i++)
    {
        zero[i] = ' ';
    }

    int checkERROR = strcmp (strDEC, "-99999");

    if (checkERROR)
    {
        mvprintw (16, 3, "%s", zero);
        mvprintw (16, 3, "dec:");
        mvprintw (16, 7, "%s", strDEC);
        mvprintw (16, 13, "| oct:");
        mvprintw (16, 19, "%s", octal);
        mvprintw (16, 25, "| hex:");
        mvprintw (16, 31, "%s", hex);
        mvprintw (16, 36, "| bin:");
        mvprintw (16, 42, "%s", strBIN);
    }

    mvaddch (15, 0, ACS_ULCORNER);  // ┌
    mvaddch (15, 60, ACS_URCORNER); // ┐
    mvaddch (16, 0, ACS_VLINE);     // │
    mvaddch (16, 60, ACS_VLINE);    // │
    mvaddch (17, 0, ACS_LLCORNER);  // └
    mvaddch (17, 60, ACS_LRCORNER); // ┘
    for (int i = 1; i < 60; i++)
    {
        mvaddch (15, i, ACS_HLINE); // ─
        mvaddch (17, i, ACS_HLINE); // ─
    }

    attroff (COLOR_PAIR (1));

    attron (COLOR_PAIR (3));
    mvprintw (15, 15, "Redaktiryemaya yacheyka (format)");
    attroff (COLOR_PAIR (3));

    FILE *file = fopen ("display/bin/strBIN.dat", "wb");
    fwrite (strBIN, sizeof (char), 15, file);
    fclose (file);

    free (strDEC);
    free (strBIN);
}

int
hexCommandToInt (const char command[3])
{
    if (command == NULL || command[0] == '\0')
    {
        return 0;
    }

    char hexStr[3];
    hexStr[0] = command[0];
    hexStr[1] = command[1];
    hexStr[2] = '\0';

    return (int)strtol (hexStr, NULL, 16);
}

int
commandBIN_toDEC (const char *binary_str)
{
    if (strlen (binary_str) != 15)
        return -99999;

    int is_negative = (binary_str[0] == '1');

    int result = 0;

    if (!is_negative)
    {
        for (int i = 0; i < 15; i++)
        {
            result = result * 2 + (binary_str[i] - '0');
        }
        return result;
    }
    else
    {
        char inverted[16];
        inverted[15] = '\0';
        for (int i = 1; i < 15; i++)
        {
            inverted[i] = (binary_str[i] == '1') ? '0' : '1';
        }

        int carry = 1;
        for (int i = 14; i >= 1; i--)
        {
            if (inverted[i] == '0' && carry == 1)
            {
                inverted[i] = '1';
                carry = 0;
            }
            else if (inverted[i] == '1' && carry == 1)
            {
                inverted[i] = '0';
            }
        }

        for (int i = 1; i < 15; i++)
        {
            result = result * 2 + (inverted[i] - '0');
        }

        return -result;
    }
}
