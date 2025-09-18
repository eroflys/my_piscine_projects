#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

void game(int **field, int WIDTH, int HEIGHT);
void field_rendering(int **field, int game_speed, int HEIGHT, int WIDTH, int MIN_SPEED, int MAX_SPEED,
                     char *message);
void initialization(int **field, int start_x, int start_y, int height, int width, int **matrix);
void incorrect_input(int **field, int HEIGHT, int WIDTH);
int input_matrix(int ***matrix, int h, int w);
int input_matrix_sizes(int ***matrix, int *h, int *w, int x, int y, int HEIGHT, int WIDTH);
void input(int **field, int HEIGHT, int WIDTH);
int amount_of_neighbors(int **field, int x, int y, int HEIGHT, int WIDTH);
int step(int **field, int HEIGHT, int WIDTH);
void update_speed(int *game_speed, int change, int MIN_SPEED, int MAX_SPEED);
int handle_input(int *game_speed, char inp, int MIN_SPEED, int MAX_SPEED);

int main() {
    initscr();

    int WIDTH = 80;
    int HEIGHT = 25;

    int **field = malloc(HEIGHT * sizeof(int *));
    for (int i = 0; i < HEIGHT; i++) {
        field[i] = malloc(WIDTH * sizeof(int));
    }

    input(field, HEIGHT, WIDTH);

    if (freopen("/dev/tty", "r", stdin) != NULL) {
        game(field, WIDTH, HEIGHT);
    }
    for (int i = 0; i < HEIGHT; i++) {
        free(field[i]);
    }
    free(field);

    nocbreak();
    echo();
    nodelay(stdscr, FALSE);
    endwin();

    return 0;
}

void game(int **field, int WIDTH, int HEIGHT) {
    int game_speed = 110;
    int MAX_SPEED = 10;
    int MIN_SPEED = 850;
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);

    int slow_step = 0;
    int if_keep = 0;
    while (!if_keep) {
        int ch = getch();
        if_keep = handle_input(&game_speed, ch, MIN_SPEED, MAX_SPEED);

        field_rendering(field, game_speed, HEIGHT, WIDTH, MIN_SPEED, MAX_SPEED, "");

        slow_step++;
        if (slow_step >= (game_speed / 10) && game_speed != MIN_SPEED) {
            if (step(field, HEIGHT, WIDTH) != 1) {
                if_keep = 2;
            }
            slow_step = 0;
        }
        field_rendering(field, game_speed, HEIGHT, WIDTH, MIN_SPEED, MAX_SPEED, "");
        napms(10);
        field_rendering(field, game_speed, HEIGHT, WIDTH, MIN_SPEED, MAX_SPEED, "");
    }
    if (if_keep == 2) {
        field_rendering(field, game_speed, HEIGHT, WIDTH, MIN_SPEED, MAX_SPEED,
                        "Your field is stable. The game finished. You exit in 10 seconds");
        slow_step = 0;
        if_keep = 0;
        while (!if_keep) {
            if (getch() == ' ' || slow_step >= 1000) {
                if_keep = 1;
            }
            napms(10);
            slow_step++;
        }
    }
}

void field_rendering(int **field, int game_speed, int HEIGHT, int WIDTH, int MIN_SPEED, int MAX_SPEED,
                     char *message) {
    clear();
    mvprintw(0, 3, "%s", message);
    double speed = MIN_SPEED - game_speed;
    speed = (speed / (MIN_SPEED - MAX_SPEED)) * 100;
    mvprintw(2, 3, "Game speed: %.0f", speed);
    if (game_speed == MAX_SPEED) {
        printw("  MAX");
    } else if (game_speed == MIN_SPEED) {
        printw("  MIN");
    }
    char line[WIDTH + 1];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (field[y][x] == 1) {
                line[x] = 'O';
            } else {
                line[x] = '_';
            }
        }
        line[WIDTH] = '\0';
        mvprintw(y + 3, 3, "%s", line);
    }
    refresh();
    return;
}

void initialization(int **field, int start_x, int start_y, int height, int width, int **matrix) {
    for (int i = start_y; i < height + start_y; i++) {
        for (int j = start_x; j < width + start_x; j++) {
            field[i][j] = matrix[i - start_y][j - start_x];
        }
    }
}

void incorrect_input(int **field, int HEIGHT, int WIDTH) {
    printw("You enter incorrect data. Try again\nPress any key to continue ");
    cbreak();
    noecho();
    refresh();
    flushinp();
    getch();
    nocbreak();
    echo();
    input(field, HEIGHT, WIDTH);
    return;
}

int input_matrix(int ***matrix, int h, int w) {
    int r = 0;
    printw("Input the matrix %dx%d with 0 and 1 (0 - dead cell, 1 - alive):\n", h, w);
    refresh();
    *matrix = malloc(h * sizeof(int *));
    char buf[512];
    for (int i = 0; i < h && !r; i++) {
        (*matrix)[i] = malloc(w * sizeof(int));
        echo();
        nocbreak();
        mvgetnstr(i + 7, 0, buf, sizeof(buf) - 1);
        noecho();
        cbreak();
        int j = 0, k = 0;
        int if_previous_number = 0;
        while (buf[k] != '\0' && j < w) {
            if (r != 1) {
                while (buf[k] == ' ') {
                    k++;
                    if_previous_number = 0;
                }
                if ((buf[k] == '0' || buf[k] == '1') && if_previous_number == 0) {
                    (*matrix)[i][j++] = buf[k++] - '0';
                    if_previous_number = 1;
                } else if (buf[k] != '\0') {
                    r = 1;
                    j = w;
                }
            }
        }
        if (j != w) r = 1;
    }
    if (r) {
        for (int i = 0; i < h; i++) free((*matrix)[i]);
        free(*matrix);
    }
    return r;
}

int input_matrix_sizes(int ***matrix, int *h, int *w, int x, int y, int HEIGHT, int WIDTH) {
    int r = 0;
    printw("Enter the height and the width (1 <= h <= %d, 1 <= w <= %d). -1 to skip.\nHeight: ", HEIGHT - y,
           WIDTH - x);
    refresh();
    if (scanw("%d", h) != 1 || (*h != -1 && (*h < 1 || *h > HEIGHT - y)))
        r = 1;
    else if (*h != -1) {
        printw("Width: ");
        refresh();
        if (scanw("%d", w) != 1 || (*w != -1 && (*w < 1 || *w > WIDTH - x)))
            r = 1;
        else if (*w != -1) {
            r = input_matrix(matrix, *h, *w);
        }
    }
    if (*h == -1 || *w == -1) r = 2;
    return r;
}

void input(int **field, int HEIGHT, int WIDTH) {
    int start_x, start_y, height, width, **matrix;
    clear();
    printw("Enter the top-left coordinate (0 <= x <= %d, 0 <= y <= %d) of the matrix. To skip input -1.\nX: ",
           WIDTH - 1, HEIGHT - 1);
    refresh();
    if (scanw("%d", &start_x) != 1 || (start_x != -1 && (start_x < 0 || start_x > WIDTH - 1))) {
        incorrect_input(field, HEIGHT, WIDTH);
    } else if (start_x != -1) {
        printw("Y: ");
        refresh();
        if (scanw("%d", &start_y) != 1 || (start_y != -1 && (start_y < 0 || start_y > HEIGHT - 1))) {
            incorrect_input(field, HEIGHT, WIDTH);
        } else if (start_y != -1) {
            int tmp = input_matrix_sizes(&matrix, &height, &width, start_x, start_y, HEIGHT, WIDTH);
            if (tmp == 1) {
                incorrect_input(field, HEIGHT, WIDTH);
            } else if (tmp == 0) {
                initialization(field, start_x, start_y, height, width, matrix);
                for (int i = 0; i < height; i++) {
                    free(matrix[i]);
                }
                free(matrix);
                printw("If you want to add one more matrix press 1. To start game press any other key");
                refresh();
                cbreak();
                noecho();
                if (getch() == '1') {
                    nocbreak();
                    echo();
                    input(field, HEIGHT, WIDTH);
                }
                nocbreak();
                echo();
            }
        }
    }
}

int amount_of_neighbors(int **field, int x, int y, int HEIGHT, int WIDTH) {
    int res = 0;
    int f_x, s_x = x, t_x, f_y, s_y = y, t_y;
    if (x == 0) {
        f_x = HEIGHT - 1;
        t_x = x + 1;
    } else if (x == HEIGHT - 1) {
        f_x = x - 1;
        t_x = 0;
    } else {
        f_x = x - 1;
        t_x = x + 1;
    }
    if (y == 0) {
        f_y = WIDTH - 1;
        t_y = y + 1;
    } else if (y == WIDTH - 1) {
        f_y = y - 1;
        t_y = 0;
    } else {
        f_y = y - 1;
        t_y = y + 1;
    }
    res += field[s_x][f_y];
    res += field[s_x][t_y];
    res += field[t_x][f_y];
    res += field[t_x][s_y];
    res += field[t_x][t_y];
    res += field[f_x][f_y];
    res += field[f_x][s_y];
    res += field[f_x][t_y];
    return res;
}

int step(int **field, int HEIGHT, int WIDTH) {
    int if_changed = 0;
    int **new_field = malloc(HEIGHT * sizeof(int *));
    for (int i = 0; i < HEIGHT; i++) {
        new_field[i] = malloc(WIDTH * sizeof(int));
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int a_m = amount_of_neighbors(field, i, j, HEIGHT, WIDTH);
            if (field[i][j] == 1 && (a_m == 2 || a_m == 3)) {
                new_field[i][j] = 1;
            } else if (field[i][j] == 0 && a_m == 3) {
                new_field[i][j] = 1;
            } else {
                new_field[i][j] = 0;
            }
            if (field[i][j] != new_field[i][j]) {
                if_changed = 1;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = new_field[i][j];
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        free(new_field[i]);
    }
    free(new_field);
    return if_changed;
}

void update_speed(int *game_speed, int change, int MIN_SPEED, int MAX_SPEED) {
    int new_speed = *game_speed + 10 * change;

    if (new_speed <= MIN_SPEED && new_speed >= MAX_SPEED) {
        *game_speed = new_speed;
    }
}

int handle_input(int *game_speed, char inp, int MIN_SPEED, int MAX_SPEED) {
    int res = 0;
    if (inp == 'a' || inp == 'A') {
        update_speed(game_speed, -1, MIN_SPEED, MAX_SPEED);
    } else if (inp == 'z' || inp == 'Z') {
        update_speed(game_speed, 1, MIN_SPEED, MAX_SPEED);
    } else if (inp == ' ') {
        res = 1;
    }
    return res;
}