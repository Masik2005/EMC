#include "../../include/controlDevice.h"

// ADD
void
Ox1E (int *NumberAccumulator, int slovo)
{
    int num = *NumberAccumulator;
    char *bin = decimalToBinary (num);
    char sc_rezult[6], a[7], b[7], hex1[3], hex2[3], SlovoAcumCHAR[3];
    ;
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin[j + 1];
        b[j] = bin[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    char *endptr;
    int SlovoAcum = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    num = RAM[slovo];
    char *bin2 = decimalToBinary (num);
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin2[j + 1];
        b[j] = bin2[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    int Slovo = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    *NumberAccumulator = SlovoAcum + Slovo;
}

// SUB
void
Ox1F (int *NumberAccumulator, int slovo)
{
    int num = *NumberAccumulator;
    char *bin = decimalToBinary (num);
    char sc_rezult[6], a[7], b[7], hex1[3], hex2[3], SlovoAcumCHAR[3];
    ;
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin[j + 1];
        b[j] = bin[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    char *endptr;
    int SlovoAcum = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    num = RAM[slovo];
    char *bin2 = decimalToBinary (num);
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin2[j + 1];
        b[j] = bin2[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    int Slovo = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    *NumberAccumulator = SlovoAcum - Slovo;
}

// DIVIDE
void
Ox20 (int *NumberAccumulator, int slovo)
{
    int num = *NumberAccumulator;
    char *bin = decimalToBinary (num);
    char sc_rezult[6], a[7], b[7], hex1[3], hex2[3], SlovoAcumCHAR[3];
    ;
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin[j + 1];
        b[j] = bin[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    char *endptr;
    int SlovoAcum = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    num = RAM[slovo];
    char *bin2 = decimalToBinary (num);
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin2[j + 1];
        b[j] = bin2[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    int Slovo = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    *NumberAccumulator = SlovoAcum / Slovo;
}

// MUL
void
Ox21 (int *NumberAccumulator, int slovo)
{
    int num = *NumberAccumulator;
    char *bin = decimalToBinary (num);
    char sc_rezult[6], a[7], b[7], hex1[3], hex2[3], SlovoAcumCHAR[3];
    ;
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin[j + 1];
        b[j] = bin[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    char *endptr;
    int SlovoAcum = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    num = RAM[slovo];
    char *bin2 = decimalToBinary (num);
    sc_rezult[0] = (num < 0) ? '-' : '+';

    for (int j = 0; j < 7; j++)
    {
        a[j] = bin2[j + 1];
        b[j] = bin2[j + 8];
    }
    bin_to_hex (a, hex1);
    bin_to_hex (b, hex2);
    sc_rezult[1] = hex1[0];
    sc_rezult[2] = hex1[1];
    sc_rezult[3] = hex2[0];
    sc_rezult[4] = hex2[1];

    SlovoAcumCHAR[0] = sc_rezult[3];
    SlovoAcumCHAR[1] = sc_rezult[4];
    SlovoAcumCHAR[2] = '\0';
    int Slovo = (int)strtol (SlovoAcumCHAR, &endptr, 16);

    *NumberAccumulator = SlovoAcum * Slovo;
}
