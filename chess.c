#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Board representation (8x8)
char board[8][8];
int is_white_turn = 1; // 1 for white, 0 for black

void initialize_board() {
    strcpy(board[0], "rnbqkbnr"); // Black pieces
    strcpy(board[1], "pppppppp");
    for (int i = 2; i < 6; i++) strcpy(board[i], "        ");
    strcpy(board[6], "PPPPPPPP");
    strcpy(board[7], "RNBQKBNR"); // White pieces
}

void print_board() {
    printf("\n   a b c d e f g h\n");
    printf("  +-----------------+\n");
    for (int i = 0; i < 8; i++) {
        printf("%d | ", 8 - i);
        for (int j = 0; j < 8; j++) {
            printf("%c ", board[i][j] == ' ' ? '.' : board[i][j]);
        }
        printf("| %d\n", 8 - i);
    }
    printf("  +-----------------+\n");
    printf("   a b c d e f g h\n");
}

int is_valid_move(int start_row, int start_col, int end_row, int end_col) {
    char piece = board[start_row][start_col];
    char target = board[end_row][end_col];

    // Basic checks: moving a piece, not to the same square, and turn-based
    if (piece == ' ') return 0;
    if (start_row == end_row && start_col == end_col) return 0;
    if ((is_white_turn && islower(piece)) || (!is_white_turn && isupper(piece))) return 0;

    // Check if target square has a friendly piece
    if (target != ' ') {
        if ((is_white_turn && isupper(target)) || (!is_white_turn && islower(target))) return 0;
    }

    int row_diff = abs(start_row - end_row);
    int col_diff = abs(start_col - end_col);
    int row_dir = (end_row > start_row) ? 1 : -1;
    int col_dir = (end_col > start_col) ? 1 : -1;

    switch (tolower(piece)) {
        case 'p': // Pawn
            if (is_white_turn) {
                if (start_col == end_col && target == ' ') { // Move forward
                    if (start_row == 6 && end_row == 4 && board[5][start_col] == ' ') return 1;
                    if (end_row == start_row - 1) return 1;
                } else if (col_diff == 1 && end_row == start_row - 1 && target != ' ' && islower(target)) {
                    return 1; // Capture
                }
            } else { // Black's turn
                if (start_col == end_col && target == ' ') { // Move forward
                    if (start_row == 1 && end_row == 3 && board[2][start_col] == ' ') return 1;
                    if (end_row == start_row + 1) return 1;
                } else if (col_diff == 1 && end_row == start_row + 1 && target != ' ' && isupper(target)) {
                    return 1; // Capture
                }
            }
            break;
        case 'r': // Rook
            if (start_row != end_row && start_col != end_col) return 0; // Not moving straight
            if (start_row == end_row) { // Horizontal
                for (int i = start_col + col_dir; i != end_col; i += col_dir) if (board[start_row][i] != ' ') return 0;
            } else { // Vertical
                for (int i = start_row + row_dir; i != end_row; i += row_dir) if (board[i][start_col] != ' ') return 0;
            }
            return 1;
        case 'n': // Knight
            return (row_diff == 2 && col_diff == 1) || (row_diff == 1 && col_diff == 2);
        case 'b': // Bishop
            if (row_diff != col_diff) return 0; // Not diagonal
            for (int i = 1; i < row_diff; i++) if (board[start_row + i * row_dir][start_col + i * col_dir] != ' ') return 0;
            return 1;
        case 'q': // Queen
            if (start_row == end_row || start_col == end_col) { // Rook-like
                if (start_row == end_row) {
                    for (int i = start_col + col_dir; i != end_col; i += col_dir) if (board[start_row][i] != ' ') return 0;
                } else {
                    for (int i = start_row + row_dir; i != end_row; i += row_dir) if (board[i][start_col] != ' ') return 0;
                }
                return 1;
            } else if (row_diff == col_diff) { // Bishop-like
                for (int i = 1; i < row_diff; i++) if (board[start_row + i * row_dir][start_col + i * col_dir] != ' ') return 0;
                return 1;
            }
            break;
        case 'k': // King
            return row_diff <= 1 && col_diff <= 1;
    }
    return 0; // Invalid move
}

int main() {
    char move[5];
    initialize_board();

    while (1) {
        print_board();
        printf("%s's turn. Enter move (e.g., e2e4): ", is_white_turn ? "White" : "Black");
        scanf("%4s", move);

        if (strcmp(move, "exit") == 0) break;
        if (strlen(move) != 4) {
            printf("Invalid move format. Use 4 characters like e2e4.\n"); continue;
        }

        int start_col = move[0] - 'a';
        int start_row = 8 - (move[1] - '0');
        int end_col = move[2] - 'a';
        int end_row = 8 - (move[3] - '0');

        if (start_row < 0 || start_row > 7 || start_col < 0 || start_col > 7 ||
            end_row < 0 || end_row > 7 || end_col < 0 || end_col > 7) {
            printf("Invalid coordinates.\n"); continue;
        }

        if (is_valid_move(start_row, start_col, end_row, end_col)) {
            board[end_row][end_col] = board[start_row][start_col];
            board[start_row][start_col] = ' ';
            is_white_turn = !is_white_turn;
        } else {
            printf("!!! ILLEGAL MOVE !!!\n");
        }
    }

    return 0;
}