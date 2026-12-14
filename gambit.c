#include <stdio.h>
char board[4][4];
void initialize() {
    board[0][0] = 'r';
    board[0][1] = '.';
    board[0][2] = '.';
    board[0][3] = 'k';
    board[1][0] = '.';
    board[1][1] = '.';
    board[1][2] = '.';
    board[1][3] = '.';
    board[2][0] = '.';
    board[2][1] = '.';
    board[2][2] = '.';
    board[2][3] = '.';
    board[3][0] = 'R';
    board[3][1] = '.';
    board[3][2] = '.';
    board[3][3] = 'K';
}
void display() {
    int i, j;
    printf("\n   1 2 3 4\n");
    for (i = 0; i < 4; i++) {
        printf("%d  ", i + 1);
        for (j = 0; j < 4; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}
int isOwnPiece(char piece, char turn) {
    if (turn == 'W') {
        return piece == 'R' || piece == 'K';
    } else {
        return piece == 'r' || piece == 'k';
    }
}
int clearPath(int sr, int sc, int dr, int dc) {
    int rowStep = 0;
    int colStep = 0;
    int r, c;
    if (dr > sr)
        rowStep = 1;
    else if (dr < sr)
        rowStep = -1;
    if (dc > sc)
        colStep = 1;
    else if (dc < sc)
        colStep = -1;
    r = sr + rowStep;
    c = sc + colStep;

    while (r != dr || c != dc) {
        if (board[r][c] != '.') {
            return 0;
        }
        r += rowStep;
        c += colStep;
    }
    return 1;
}
int validMove(int sr, int sc, int dr, int dc, char turn) {
    int rowDiff, colDiff;
    char piece;
    if (sr < 0 || sr >= 4 || sc < 0 || sc >= 4 ||
        dr < 0 || dr >= 4 || dc < 0 || dc >= 4) {
        return 0;
    }
    if (sr == dr && sc == dc) {
        return 0;
    }
    piece = board[sr][sc];

    if (piece == '.') {
        return 0;
    }
    if (!isOwnPiece(piece, turn)) {
        return 0;
    }
    if (isOwnPiece(board[dr][dc], turn)) {
        return 0;
    }
    rowDiff = dr - sr;
    colDiff = dc - sc;
    if (piece == 'K' || piece == 'k') {
        if (rowDiff >= -1 && rowDiff <= 1 &&
            colDiff >= -1 && colDiff <= 1) {
            return 1;
        }
        return 0;
    }
    if (piece == 'R' || piece == 'r') {
        if (sr != dr && sc != dc) {
            return 0;
        }
        if (clearPath(sr, sc, dr, dc)) {
            return 1;
        }
        return 0;
    }
    return 0;
}
int main() {
    int sr, sc, dr, dc;
    int gameOver = 0;
    char turn = 'W';
    char captured;
    initialize();
    printf("PROJECT GAMBIT\n");
    printf("4x4 Terminal Based Chess Game\n");
    while (gameOver == 0) {
        display();
        if (turn == 'W') {
            printf("White's Turn (R and K)\n");
        } else {
            printf("Black's Turn (r and k)\n");
        }
        printf("Enter source row and column: ");

        if (scanf("%d %d", &sr, &sc) != 2) {
            printf("Invalid input.\n");
            break;
        }
        printf("Enter destination row and column: ");

        if (scanf("%d %d", &dr, &dc) != 2) {
            printf("Invalid input.\n");
            break;
        }
        sr--;
        sc--;
        dr--;
        dc--;
        if (validMove(sr, sc, dr, dc, turn)) {
            captured = board[dr][dc];
            board[dr][dc] = board[sr][sc];
            board[sr][sc] = '.';

            if (captured == 'k') {
                display();
                printf("White Wins!\n");
                gameOver = 1;
            }
            else if (captured == 'K') {
                display();
                printf("Black Wins!\n");
                gameOver = 1;
            }
            else {
                if (turn == 'W') {
                    turn = 'B';
                } else {
                    turn = 'W';
                }
            }
        }
        else {
            printf("Invalid move! Try again.\n");
        }
    }
    printf("Game Over.\n");
    return 0;
}
