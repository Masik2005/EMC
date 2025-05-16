#include "include.h"

void
nullMas (void)
{
    for (int i = 0; i < N; i++)
    {
        RAM[i] = 0;
        masHEX[i][0] = '+';
        for (int j = 1; j < 5; j++)
        {
            masHEX[i][j] = '0';
        }
    }
}

void
create_to_memory_file (const char *filename)
{
    char full_path[256];
    snprintf (full_path, sizeof (full_path), "memory/%s", filename);

    // Удаляем подкаталог
    DIR *dir = opendir (full_path);
    if (dir)
    {
        struct dirent *entry;
        while ((entry = readdir (dir)) != NULL)
        {
            if (strcmp (entry->d_name, ".") != 0
                && strcmp (entry->d_name, "..") != 0)
            {
                char file_path[512];
                snprintf (file_path, sizeof (file_path), "%s/%s", full_path,
                          entry->d_name);
                remove (file_path);
            }
        }
        closedir (dir);
        rmdir (full_path);
    }

    // Создаем каталог
    if (mkdir (full_path, 0777) != 0)
    {
        perror ("Ошибка создания директории");
        return;
    }

    // Создаем файлы
    char mas_dat_path[512];
    snprintf (mas_dat_path, sizeof (mas_dat_path), "%s/mas.dat", full_path);
    FILE *mas_dat = fopen (mas_dat_path, "w");
    if (!mas_dat)
        perror ("Ошибка создания mas.dat");
    else
        fclose (mas_dat);

    char mas_hex_path[512];
    snprintf (mas_hex_path, sizeof (mas_hex_path), "%s/masHEX.dat", full_path);
    FILE *mas_hex = fopen (mas_hex_path, "w");
    if (!mas_hex)
        perror ("Ошибка создания masHEX.dat");
    else
        fclose (mas_hex);
}

void
record_to_memory_file (const char *filename)
{
    char full_path[256];
    snprintf (full_path, sizeof (full_path), "memory/%s", filename);

    char mas_dat_path[512];
    snprintf (mas_dat_path, sizeof (mas_dat_path), "%s/mas.dat", full_path);
    FILE *mas_dat = fopen (mas_dat_path, "wb");
    if (!mas_dat)
    {
        perror ("Ошибка открытия mas.dat");
    }
    else
    {
        if (fwrite (RAM, sizeof (int), N, mas_dat) != N)
        {
            perror ("Ошибка записи в mas.dat");
        }
        fclose (mas_dat);
    }

    char mas_hex_path[512];
    snprintf (mas_hex_path, sizeof (mas_hex_path), "%s/masHEX.dat", full_path);
    FILE *mas_hex = fopen (mas_hex_path, "wb");
    if (!mas_hex)
    {
        perror ("Ошибка открытия masHEX.dat");
    }
    else
    {
        if (fwrite (masHEX, sizeof (masHEX[0]), N, mas_hex) != N)
        {
            perror ("Ошибка записи в masHEX.dat");
        }
        fclose (mas_hex);
    }
    printf ("Запись прошла успешно\nФайл: %s обновлён\n", filename);
}

void
load_to_memory_file (const char *filename)
{
    char full_path[256];
    snprintf (full_path, sizeof (full_path), "memory/%s", filename);

    char mas_dat_path[512];
    snprintf (mas_dat_path, sizeof (mas_dat_path), "%s/mas.dat", full_path);
    FILE *mas_dat = fopen (mas_dat_path, "rb");
    if (!mas_dat)
    {
        perror ("Ошибка открытия mas.dat");
    }
    else
    {
        if (fread (RAM, sizeof (int), N, mas_dat) != N)
        {
            perror ("Ошибка чтения mas.dat");
        }
        fclose (mas_dat);
    }

    char mas_hex_path[512];
    snprintf (mas_hex_path, sizeof (mas_hex_path), "%s/masHEX.dat", full_path);
    FILE *mas_hex = fopen (mas_hex_path, "rb");
    if (!mas_hex)
    {
        perror ("Ошибка открытия masHEX.dat");
    }
    else
    {
        if (fread (masHEX, sizeof (masHEX[0]), N, mas_hex) != N)
        {
            perror ("Ошибка чтения masHEX.dat");
        }
        fclose (mas_hex);
    }
}

int
hex_to_bin7 (const char a[3], char bin_a[8])
{
    int value = (int)strtol (a, NULL, 16);

    if (value < 0 || value > 0x7F)
    {
        return 0;
    }

    for (int i = 6; i >= 0; i--)
    {
        bin_a[6 - i] = ((value >> i) & 1) ? '1' : '0';
    }
    bin_a[7] = '\0';

    return 1;
}

int
bin_to_decimal (const char *bin)
{
    int result = 0;

    if (bin[0] == '0')
    {
        for (int i = 1; i < 15; i++)
        {
            result <<= 1;
            if (bin[i] == '1')
            {
                result |= 1;
            }
        }
    }
    else
    {
        int temp = 0;
        for (int i = 1; i < 15; i++)
        {
            temp <<= 1;
            if (bin[i] == '1')
            {
                temp |= 1;
            }
        }
        temp = (~temp) & 0x3FFF;
        temp += 1;
        result = -temp;
    }

    return result;
}

int
load_value (int NumberItem, int *error)
{
    int check = 1;
    char TEMP[6];
    for (int i = 0; i < 5; i++)
    {
        TEMP[i] = masHEX[NumberItem][i];
        masHEX[NumberItem][i] = '-';
    }

    Opetariva (NumberItem);
    char user_input[5];

    PictureSaveANDLoad ();
    get_input_string (user_input);

    for (int i = 1; i < 5; i++)
    {
        if (!((user_input[i] >= '0' && user_input[i] <= '9')
              || (user_input[i] >= 'A' && user_input[i] <= 'F')))
        {
            check = 0;
        }
    }

    if (!(user_input[0] == '+' || user_input[0] == '-'))
    {
        check = 0;
    }

    if (check == 1)
    {
        char bin[16], a[3], b[3], a_bin[8], b_bin[8];
        bin[0] = (user_input[0] == '+') ? '0' : '1';

        a[0] = user_input[1];
        a[1] = user_input[2];
        a[2] = '\0';

        b[0] = user_input[3];
        b[1] = user_input[4];
        b[2] = '\0';

        if (hex_to_bin7 (a, a_bin) + hex_to_bin7 (b, b_bin) == 2)
        {
            for (int j = 0; j < 7; j++)
            {
                bin[j + 1] = a_bin[j];
                bin[j + 8] = b_bin[j];
            }
            bin[15] = '\0';

            int number_dec = bin_to_decimal (bin);
            RAM[NumberItem] = number_dec;

            for (int j = 0; j < 5; j++)
            {
                masHEX[NumberItem][j] = user_input[j];
            }
            masHEX[NumberItem][5] = '\0';
        }
        else
        {
            for (int i = 0; i < 5; i++)
            {
                masHEX[NumberItem][i] = TEMP[i];
            }
            (*error) = 1;
        }
    }
    else
    {
        for (int i = 0; i < 5; i++)
        {
            masHEX[NumberItem][i] = TEMP[i];
        }
        (*error) = 1;
    }

    Format (NumberItem);
    return 1;
}

void
CleanDisplFull ()
{
    attron (COLOR_PAIR (1));
    for (int i = 0; i < 120; i++)
    {
        for (int j = 0; j < 30; j++)
        {
            mvprintw (j, i, " ");
        }
    }
    attroff (COLOR_PAIR (1));
}