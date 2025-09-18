#include <ncurses.h>
#include <stdio.h>

typedef struct {
    int y;
} Racket;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct {
    Racket player1;
    Racket player2;
    Ball ball;
    int score1;
    int score2;
} State;

void field_at_start(const State *state) {
    clear();
    printw("Welcome to Pong!\nPress any key to start\n");
    printw("Player 1: %d | Player 2: %d\n\n", state->score1, state->score2);
    char line[83];
    printw("  ");
    for (int i = 0; i < 82; i++) {
        printw("_");
    }
    printw("\n ");
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 82; x++) {
            if (x == 0 || x == 81) {
                line[x] = '|';
                continue;
            }
            if (x == 1 && (state->player1.y == y || state->player1.y == y + 1 || state->player1.y == y - 1)) {
                line[x] = '|';
                continue;
            }
            if (x == 80 &&
                (state->player2.y == y || state->player2.y == y + 1 || state->player2.y == y - 1)) {
                line[x] = '|';
                continue;
            }
            if (x == state->ball.x + 1 && y == state->ball.y) {
                line[x] = 'o';
                continue;
            }
            line[x] = ' ';
        }
        line[82] = '\0';
        printw(" %s \n ", line);
    }
    printw(" ");
    for (int i = 0; i < 82; i++) {
        printw("-");
    }
    printw("\n");
    refresh();
}

void field_after_goal(int winner, const State *state) {
    clear();
    printw("Player %d got the score!\nPress any key to continue\n", winner);
    printw("Player 1: %d | Player 2: %d\n\n", state->score1, state->score2);
    char line[83];
    printw("  ");
    for (int i = 0; i < 82; i++) {
        printw("_");
    }
    printw("\n ");
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 82; x++) {
            if (x == 0 || x == 81) {
                line[x] = '|';
                continue;
            }
            if (x == 1 && (state->player1.y == y || state->player1.y == y + 1 || state->player1.y == y - 1)) {
                line[x] = '|';
                continue;
            }
            if (x == 80 &&
                (state->player2.y == y || state->player2.y == y + 1 || state->player2.y == y - 1)) {
                line[x] = '|';
                continue;
            }
            if (x == state->ball.x + 1 && y == state->ball.y) {
                line[x] = 'o';
                continue;
            }
            line[x] = ' ';
        }
        line[82] = '\0';
        printw(" %s \n ", line);
    }
    printw(" ");
    for (int i = 0; i < 82; i++) {
        printw("-");
    }
    printw("\n");
    refresh();
}

void field_rendering(const State *state) {
    clear();

    printw("\n\nPlayer 1: %d | Player 2: %d\n\n", state->score1, state->score2);
    char line[83];
    printw("  ");
    for (int i = 0; i < 82; i++) {
        printw("_");
    }
    printw("\n ");
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 82; x++) {
            if (x == 0 || x == 81) {
                line[x] = '|';
                continue;
            }
            if (x == 1 && (state->player1.y == y || state->player1.y == y + 1 || state->player1.y == y - 1)) {
                line[x] = '|';
                continue;
            }
            if (x == 80 &&
                (state->player2.y == y || state->player2.y == y + 1 || state->player2.y == y - 1)) {
                line[x] = '|';
                continue;
            }
            if (x == state->ball.x + 1 && y == state->ball.y) {
                line[x] = 'o';
                continue;
            }
            line[x] = ' ';
        }
        line[82] = '\0';
        printw(" %s \n ", line);
    }
    printw(" ");
    for (int i = 0; i < 82; i++) {
        printw("-");
    }
    printw("\n");
    refresh();
}

void ball_move(State *state) {
    int cur_x = state->ball.x;

    if (state->ball.dx == 1 && cur_x == 78) {
        if (state->player2.y == state->ball.y || state->player2.y - 1 == state->ball.y ||
            state->player2.y + 1 == state->ball.y) {
            if (state->ball.y == 0 && state->ball.dy == -1) {
                state->ball.dy = 1;
            }
            if (state->ball.y == 24 && state->ball.dy == 1) {
                state->ball.dy = -1;
            }
            state->ball.dx = -1;
            state->ball.x += state->ball.dx;
            state->ball.y += state->ball.dy;
            return;
        } else {
            state->ball.dx = -1;
            state->ball.x = 40;
            state->ball.y = 12;
            state->score1 += 1;
            nodelay(stdscr, FALSE);
            if (state->score1 >= 21) {
                clear();
                printw(
                    "\n\n\n\n\n\n\n                Congratiolations, Player 1 have "
                    "won!\n                       Press any key to exit.");
                refresh();
                getch();

                return;
            }
            field_after_goal(1, state);
            getch();
            nodelay(stdscr, TRUE);
            return;
        }
    } else if (state->ball.dx == -1 && cur_x == 1) {
        if (state->player1.y == state->ball.y || state->player1.y - 1 == state->ball.y ||
            state->player1.y + 1 == state->ball.y) {
            if (state->ball.y == 0 && state->ball.dy == -1) {
                state->ball.dy = 1;
            }
            if (state->ball.y == 24 && state->ball.dy == 1) {
                state->ball.dy = -1;
            }
            state->ball.dx = 1;
            state->ball.x += state->ball.dx;
            state->ball.y += state->ball.dy;
            return;
        } else {
            state->ball.dx = 1;
            state->ball.x = 39;
            state->ball.y = 12;
            state->score2 += 1;
            nodelay(stdscr, FALSE);
            if (state->score2 >= 21) {
                clear();
                printw(
                    "\n\n\n\n\n\n\n                Congratiolations, Player 2 have "
                    "won!\n                       Press any key to exit.");
                refresh();
                getch();
                return;
            }
            field_after_goal(2, state);
            getch();
            nodelay(stdscr, TRUE);
            return;
        }
    } else {
        state->ball.y += state->ball.dy;
        if (state->ball.y == 0 && state->ball.dy == -1) {
            state->ball.dy = 1;
        }
        if (state->ball.y == 24 && state->ball.dy == 1) {
            state->ball.dy = -1;
        }
        state->ball.x += state->ball.dx;
        return;
    }
}

void handler(char input, State *state) {
    if (input == 'a') {
        if (state->player1.y > 1) {
            state->player1.y -= 1;
        }
        ball_move(state);
    } else if (input == 'z') {
        if (state->player1.y < 23) {
            state->player1.y += 1;
        }
        ball_move(state);
    } else if (input == 'k') {
        if (state->player2.y > 1) {
            state->player2.y -= 1;
        }
        ball_move(state);
    } else if (input == 'm') {
        if (state->player2.y < 23) {
            state->player2.y += 1;
        }
        ball_move(state);
    } else {
        ball_move(state);
    }

    return;
}

int main() {
    State state = {{12}, {12}, {39, 12, 1, 1}, 0, 0};

    initscr();
    cbreak();
    field_at_start(&state);
    noecho();
    getch();
    nodelay(stdscr, TRUE);
    while (state.score1 < 21 && state.score2 < 21) {
        char f = getch();
        field_rendering(&state);
        handler(f, &state);
        napms(100);
    }
    endwin();
    return 0;
}
