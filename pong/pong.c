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

void field_rendering(const State *state) {
    printf("\033[2J\033[H");
    printf("\n\nPlayer 1: %d | Player 2: %d\n\n", state->score1, state->score2);
    char line[83];
    printf("  ");
    for (int i = 0; i < 82; i++) {
        printf("_");
    }
    printf("\n ");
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
        printf(" %s \n ", line);
    }
    printf(" ");
    for (int i = 0; i < 82; i++) {
        printf("-");
    }
    printf("\n");
    return;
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
    } else if (input == ' ') {
        ball_move(state);
    }

    return;
}

int main() {
    State state = {{12}, {12}, {39, 12, 1, 1}, 0, 0};
    field_rendering(&state);
    while (state.score1 < 21 && state.score2 < 21) {
        char f = getchar();
        if (f == '\n') {
            field_rendering(&state);
            continue;
        }
        char s = getchar();
        if (s != '\n') {
            s = getchar();
            while (s != '\n') {
                s = getchar();
            }
            field_rendering(&state);
            continue;
        }
        handler(f, &state);
        field_rendering(&state);
    }
    if (state.score1 >= 21) {
        printf("\033[2J\033[H");
        printf("\n\n\n\n          Congratiolations, Player 1!");
    } else {
        printf("\033[2J\033[H");
        printf("\n\n\n\n          Congratiolations, Player 2!");
    }

    return 0;
}