#include "../include/myReadkey.h"

#ifdef RKREADVALUE
int
TEST3 ()
{
    int master_fd, slave_fd;
    char slave_name[256];

    master_fd = posix_openpt (O_RDWR);
    if (master_fd == -1 || grantpt (master_fd) || unlockpt (master_fd)
        || ptsname_r (master_fd, slave_name, sizeof (slave_name)))
    {
        perror ("Ошибка инициализации PTY");
        return 1;
    }

    slave_fd = open (slave_name, O_RDWR);
    if (slave_fd == -1)
    {
        perror ("open slave pty");
        return 1;
    }

    int saved_stdin = dup (STDIN_FILENO);
    if (dup2 (slave_fd, STDIN_FILENO) == -1)
    {
        perror ("dup2");
        return 1;
    }

    int value, res;

    printf ("=== Тест 1: Проверка таймаута (5 сек) ===\n");
    res = rk_readvalue (&value, 50); // 5 сек
    if (res == -2)
    {
        printf ("Тест 1 пройден: таймаут сработал корректно\n");
    }
    else
    {
        printf ("Тест 1 не пройден: ожидался таймаут, получен код %d\n", res);
    }

    printf ("\n=== Тест 2: Проверка ввода числа ===\n");
    write (master_fd, "123\n", 4);
    res = rk_readvalue (&value, 50);
    if (res == 0 && value == 123)
    {
        printf ("Тест 2 пройден: получено значение %d\n", value);
    }
    else
    {
        printf ("Тест 2 не пройден: res=%d, value=%d\n", res, value);
    }

    printf ("\n=== Тест 3: Проверка backspace ===\n");
    char backspace_input[] = { '1', '2', 127, '3', '4', '\n' };
    write (master_fd, backspace_input, sizeof (backspace_input));
    res = rk_readvalue (&value, 50);
    if (res == 0 && value == 134)
    {
        printf ("Тест 3 пройден: бэкспейс обработан, значение %d\n", value);
    }
    else
    {
        printf ("Тест 3 не пройден: res=%d, value=%d\n", res, value);
    }

    // Восстановление stdin и закрытие дескрипторов
    dup2 (saved_stdin, STDIN_FILENO);
    close (saved_stdin);
    close (master_fd);
    close (slave_fd);

    return 0;
}
#endif

#ifdef RKMYTERMREGIME
int
TEST4 ()
{
    struct termios original, test;

    // Сохраняем текущие настройки
    if (tcgetattr (STDIN_FILENO, &original) != 0)
    {
        perror ("Не удалось сохранить исходные настройки");
        return 1;
    }

    printf ("=== Тест: Проверка rk_mytermregime ===\n");

    // Устанавливаем режим без echo и sigint
    if (rk_mytermregime (1, 5, 1, 0, 0) != 0)
    {
        printf ("Тест не пройден: ошибка установки неканонического режима\n");
        return 1;
    }

    if (tcgetattr (STDIN_FILENO, &test) != 0)
    {
        perror ("tcgetattr после установки режима");
        rk_mytermrestore ();
        return 1;
    }

    int passed = 1;

    // Проверка, что ICANON снят
    if (test.c_lflag & ICANON)
    {
        printf ("Ошибка: ICANON должен быть отключен\n");
        passed = 0;
    }

    // Проверка echo
    if (test.c_lflag & ECHO)
    {
        printf ("Ошибка: ECHO должен быть отключён\n");
        passed = 0;
    }

    // Проверка ISIG
    if (test.c_lflag & ISIG)
    {
        printf ("Ошибка: ISIG должен быть отключён\n");
        passed = 0;
    }

    // Проверка VTIME и VMIN
    if (test.c_cc[VTIME] != 5 || test.c_cc[VMIN] != 1)
    {
        printf ("Ошибка: VTIME/VMIN не установлены корректно (ожидалось 5/1, "
                "получено %d/%d)\n",
                test.c_cc[VTIME], test.c_cc[VMIN]);
        passed = 0;
    }

    // Восстанавливаем режим
    if (rk_mytermregime (0, 0, 0, 1, 1) != 0)
    {
        printf ("Ошибка восстановления канонического режима\n");
        return 1;
    }

    // Сравниваем с оригиналом (по ключевым флагам)
    if (tcgetattr (STDIN_FILENO, &test) == 0)
    {
        if (!(test.c_lflag & ICANON) || !(test.c_lflag & ECHO))
        {
            printf ("Ошибка: канонический режим не восстановлен корректно\n");
            passed = 0;
        }
    }

    if (passed)
    {
        printf ("Тест пройден: rk_mytermregime работает корректно\n");
    }
    else
    {
        printf ("Тест не пройден: ошибки в установке флагов терминала\n");
    }

    // Восстанавливаем оригинальные настройки
    tcsetattr (STDIN_FILENO, TCSANOW, &original);

    return passed ? 0 : 1;
}
#endif

int
main ()
{

#ifdef RKREADKEY
    setlocale (LC_ALL, "");
    enum keys key;

    printf ("=== Тестирование myReadkey ===\n");
    printf ("Нажимайте клавиши (для выхода нажмите ESC дважды)\n\n");

    while (1)
    {
        printf ("Ожидание ввода... ");
        fflush (stdout);

        if (rk_readkey (&key) != 0)
        {
            printf ("\nОшибка чтения клавиши!\n");
            continue;
        }

        switch (key)
        {
        case KEY_LETTER: printf ("Буквенно-цифровой символ\n"); break;

        case KEY_F5: printf ("F5\n"); break;

        case KEY_F6: printf ("F6\n"); break;

        case KEY_UP: printf ("Стрелка вверх\n"); break;

        case KEY_DOWN: printf ("Стрелка вниз\n"); break;

        case KEY_LEFT: printf ("Стрелка влево\n"); break;

        case KEY_RIGHT: printf ("Стрелка вправо\n"); break;

        case KEY_ENTER: printf ("Enter\n"); break;

        case KEY_ESC:
            printf ("ESC. Повторное нажатие выйдет из программы.\n");
            // Проверяем второе нажатие ESC для выхода
            if (rk_readkey (&key) == 0 && key == KEY_ESC)
            {
                printf ("\nЗавершение теста.\n");
                return 0;
            }
            break;

        case KEY_UNKNOWN: printf ("Неизвестная клавиша\n"); break;

        default: printf ("Непредвиденная ошибка: %d\n", key); break;
        }
    }
#endif

#ifdef MYTERMRESTOREandSAVE
    if (rk_mytermsave () != 0)
    {
        fprintf (stderr, "Не удалось сохранить параметры терминала\n");
        return 1;
    }

    struct termios broken_attr;
    tcgetattr (STDIN_FILENO, &broken_attr);

    // 1. Отключаем echo и canonical mode (символы не будут отображаться)
    broken_attr.c_lflag &= ~(ECHO | ICANON);

    // 2. Устанавливаем минимальное время ожидания и кол-во символов
    broken_attr.c_cc[VMIN] = 0; // Не ждём ни одного символа
    broken_attr.c_cc[VTIME] = 0; // Нулевое время ожидания

    // 3. Отключаем обработку сигналов (Ctrl+C не будет работать)
    broken_attr.c_lflag &= ~ISIG;

    // 4. Отключаем обработку специальных символов
    broken_attr.c_lflag &= ~IEXTEN;

    // Применяем сломанные настройки
    tcsetattr (STDIN_FILENO, TCSANOW, &broken_attr);

    printf ("\nТерминал сейчас 'сломан':\n");
    printf ("- Символы не отображаются при вводе\n");
    printf ("- Ctrl+C не работает\n");
    printf ("- Ввод не буферизируется\n");

    // Демонстрация сломанного состояния
    char c;
    read (STDIN_FILENO, &c, 1);

    if (rk_mytermrestore () != 0)
    {
        fprintf (stderr, "\nНе удалось восстановить параметры терминала\n");
        return 1;
    }

    printf ("\nВСЁ ГУД: настройки терминала восстановлены!\n");
#endif

#ifdef RKREADVALUE
    TEST3 ();
#endif

#ifdef RKMYTERMREGIME
    TEST4 ();
#endif
    return 0;
}
