#include <ncurses.h>

int
main ()
{
    initscr ();   // Инициализация ncurses
    noecho ();    // Отключение отображения ввода
    curs_set (0); // Скрытие курсора

    int row = 10, col = 5;
    int width = 10, height = 7;

    // Отрисовка углов
    mvaddch (row, col, ACS_ULCORNER);                  // ┌
    mvaddch (row, col + width, ACS_URCORNER);          // ┐
    mvaddch (row + height, col, ACS_LLCORNER);         // └
    mvaddch (row + height, col + width, ACS_LRCORNER); // ┘

    // Отрисовка горизонтальных линий
    for (int i = 1; i < width; i++)
    {
        mvaddch (row, col + i, ACS_HLINE);          // ─
        mvaddch (row + height, col + i, ACS_HLINE); // ─
    }

    // Отрисовка вертикальных линий
    for (int i = 1; i < height; i++)
    {
        mvaddch (row + i, col, ACS_VLINE);         // │
        mvaddch (row + i, col + width, ACS_VLINE); // │
    }

    refresh (); // Обновление экрана
    getch ();   // Ожидание нажатия клавиши
    endwin ();  // Завершение ncurses

    return 0;
}
