#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define U8 unsigned char

typedef enum { NX, WP, WN, WB, WR, WQ, WK, BP, BN, BB, BR, BQ, BK } piece_type;

typedef struct {
    U8 square;
    piece_type type;
} piece;

typedef struct {
    U8 size;
    U8 squares[10];
} piece_list;

// board representation
U8 board[64] = {0};
piece_list piece_list_main[13] = {0};
U8 board_shadow[64] = {0};
int ply = 0;

void init_board() {
    U8 start_board[64] = {WR, WN, WB, WQ, WK, WB, WN, WR, WP, WP, WP, WP, WP,
                          WP, WP, WP, NX, NX, NX, NX, NX, NX, NX, NX, NX, NX,
                          NX, NX, NX, NX, NX, NX, NX, NX, NX, NX, NX, NX, NX,
                          NX, NX, NX, NX, NX, NX, NX, NX, NX, BP, BP, BP, BP,
                          BP, BP, BP, BP, BR, BN, BB, BQ, BK, BB, BN, BR};
    memcpy(&board, &start_board, sizeof(start_board));

    piece_list start_list[13] = {
        [NX] = (piece_list){},

        [WP] = (piece_list){8, {8, 9, 10, 11, 12, 13, 14, 15}},
        [WN] = (piece_list){2, {1, 6}},
        [WB] = (piece_list){2, {2, 5}},
        [WR] = (piece_list){2, {0, 7}},
        [WQ] = (piece_list){1, {3}},
        [WK] = (piece_list){1, {4}},

        [BP] = (piece_list){8, {48, 49, 50, 51, 52, 53, 54, 55}},
        [BN] = (piece_list){2, {57, 62}},
        [BB] = (piece_list){2, {58, 61}},
        [BR] = (piece_list){2, {56, 63}},
        [BQ] = (piece_list){1, {59}},
        [BK] = (piece_list){1, {60}} //
    };
    memcpy(&piece_list_main, start_list, sizeof(start_list));
}

// debug helpers
const char p_table[14] = ".PNBRQKpnbrqk";
const char c_table[9] = "ABCDEFGH";
const char r_table[9] = "12345678";
void show_board(U8 *b) {
    printf("\n --board start--\n");

    for (int r = 7; r >= 0; r--) {
        for (int c = 0; c < 8; c++) {
            piece_type p = b[r * 8 + c];
            printf("%c ", p_table[p]);
        }
        printf("\n");
    }
    printf("--board stop--\n");
}

typedef struct {
    char column;
    char row;
} board_index;

board_index number_to_index(U8 index) {
    return (board_index){c_table[index % 8], r_table[index / 8]};
}

U8 index_to_number(char *index) {
    if (index[2] != '\0') {
        printf("Board index too long You idiot");
        return 255;
    }
    return (index[0] - 'A') + (index[1] - '1') * 8;
}

void show_single_list(piece_type index) {
    printf("\n --piece list start--\n");

    printf("piece type: %c\n", p_table[index]);

    piece_list p = piece_list_main[index];
    printf("size: %d\nindex: ", p.size);

    for (int i = 0; i < p.size; i++) {
        board_index bi = number_to_index(p.squares[i]);
        printf("%c%c, ", bi.column, bi.row);
    }
    printf("\n --piece list stop--\n");
}

// check board representation, if its correct or not
typedef enum {
    OK,
    PieceNotFoundInPieceList,
    PieceSizeNotEqual,
    KingNotEqualTo1,
    DuplicatePieces,
    PieceMissingFromList,
    PieceNotSameAsBoard,
    InvalidPiece,
    InvalidSquare,

    MoveOutOfBounds,
    MoveSquareIsEmpty,
    MoveWrongTurn
} error;

// add castling and enpassant validation later
void print_error(piece_type p, error e) {
    printf("\nError from: %c | Error code: %d\n", p_table[p], e);
}

error fingers_cross() {
    int size[13] = {0};

    if (piece_list_main[WK].size != 1 || piece_list_main[BK].size != 1) {
        return KingNotEqualTo1;
    }
    for (int i = 0; i < 64; i++) {
        piece_type p = board[i];
        if (p > BK) return InvalidPiece;
        size[p] += 1;
    }
    for (int i = 1; i < 13; i++) {
        if (piece_list_main[i].size != size[i]) {
            printf("\nError from: %c\n", p_table[i]);
            return PieceSizeNotEqual;
        }
        for (int j = 0; j < piece_list_main[i].size; j++) {
            U8 sq = piece_list_main[i].squares[j];
            if (sq >= 64) return InvalidSquare;
            if (board[sq] != i) {
                printf("\nError from: %c\n", p_table[i]);
                return PieceNotSameAsBoard;
            }
            // printf("j: %d\n", j);
            for (int k = j + 1; k < piece_list_main[i].size; k++) {
                if (sq == piece_list_main[i].squares[k]) {
                    printf("\nError from: %c\n", p_table[i]);
                    return DuplicatePieces;
                }
            }
        }
    }
    printf("\n--fingers crossed--\nSHOULD BE OK\n");
    return OK;
}

// move

// note this is first revision, i will add more later
typedef struct {
    U8 start_square;
    U8 end_square;
    piece_type piece_move;
    piece_type piece_capture;
} move;

error make_move(move *m, U8 start_square, U8 end_square) {
    if (start_square > 63 || end_square > 63) {
        printf("MOVE OUT OF BOUNDS");
        return MoveOutOfBounds;
    }
    if (board[start_square] == NX) {
        printf("\nMOVE SQUARE IS EMPTY: %d\n", start_square);
        return MoveWrongTurn;
    }
    if ((board[start_square] > BP) != (ply % 2)) {
        printf("MOVE WRONG TURN");
        return MoveWrongTurn;
    }
    piece_type piece_move = board[start_square];
    piece_type piece_capture = board[end_square];

    move mv = (move){start_square, end_square, piece_move, piece_capture};
    *m = mv;

    board[end_square] = piece_move;
    board[start_square] = NX;

    piece_list_main[piece_move];

    return OK;
}

int main() {
    init_board();
    show_board(board);
    show_single_list(WK);

    move m;
    make_move(&m, index_to_number("E2"), index_to_number("E4"));
    printf("\n move: %d\n", m.piece_move);
    return 0;
}