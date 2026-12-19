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
    for (int i = 1; i < 13; i++) {
        int index = 0;
        for (int j = 0; j < start_list[i].size; j++) {
            board_shadow[start_list[i].squares[j]] = index++;
        }
    }
}
// assume its correct
void piece_list_delete(piece_type p, U8 index) {
    piece_list *temp = &piece_list_main[p];

    U8 i = board_shadow[index];

    U8 square = temp->squares[temp->size - 1];
    temp->squares[i] = square;
    board_shadow[square] = i;
    temp->size--;
}

void piece_list_add(piece_type p, U8 square) {
    if (!p) return;
    piece_list_main[p].squares[piece_list_main[p].size++] = square;
    board_shadow[square] = 0;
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

typedef struct {
    move moves[256];
    int size;
} move_array;

move_array all_legal_moves;
move_array all_unchecked_moves;

error init_move(move *m, U8 start_square, U8 end_square) {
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
    return OK;
}

void make_move(move *m) {
    board[m->end_square] = m->piece_move;
    board[m->start_square] = NX;
    piece_list_add(m->piece_move, m->end_square);
    piece_list_delete(m->piece_move, m->start_square);
    piece_list_delete(m->piece_capture, m->start_square);
}

// castling not included yet
int king_move(move_array *mvarr, U8 index) {
    if (board[index] != WK && board[index] != BK) return -1;
    int side = board[index] > BP;
    int file = index % 8;

    const int king_table[8] = {
        +7, +8, +9, //
        -1, +1,     //
        -9, -8, -7,
    };
    int possible_moves = 0;
    for (int i = 0; i < 8; i++) {
        int offset = king_table[i];
        if ((offset == -1 || offset == -9 || offset == 7) && file == 0)
            continue;

        if ((offset == 1 || offset == 9 || offset == -7) && file == 7) continue;

        int move_index = offset + index;

        if (move_index < 0 || move_index > 63) continue;
        if ((board[move_index] > BP) == side && board[move_index]) continue;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};

        possible_moves++;
    }
    return possible_moves;
}

int knight_move(move_array *mvarr, U8 index) {
    if (board[index] != WN && board[index] != BN) return -1;
    int side = board[index] > BP;
    int file = index % 8;

    const int knight_table[8] = {
        +15, +17, //
        -6,  +10, //
        -10, +6,  //
        -15, -17, //
    };
    int possible_moves = 0;
    for (int i = 0; i < 8; i++) {
        int offset = knight_table[i];
        if ((offset < 0 || offset == 15) && file == 0) continue;
        if ((offset == -6 || offset == -10) && file == 1) continue;
        if ((offset > 0 || offset == 17) && file == 7) continue;
        if ((offset == 6 || offset == 10) && file == 1) continue;
        int move_index = offset + index;

        if (move_index < 0 || move_index > 63) continue;
        if ((board[move_index] > BP) == side && board[move_index]) continue;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};

        possible_moves++;
    }
    return possible_moves;
}

int rook_move(move_array *mvarr, U8 index) {
    if (board[index] != WR && board[index] != BR) return -1;
    int side = board[index] > BP;

    int possible_moves = 0;
    for (int right = 1; right < 8; right++) {
        int move_index = index + right;
        if (move_index > 63) break;
        if (move_index % 8 == 0) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int left = 1; left < 8; left++) {
        int move_index = index - left;
        if (move_index < 0) break;
        if (move_index % 8 == 7) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int up = 1; up < 8; up++) {
        int move_index = index + up * 8;
        if (move_index > 63) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int down = 1; down < 8; down++) {
        int move_index = index - down * 8;
        if (move_index < 0) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }

    return possible_moves;
}

int bishop_move(move_array *mvarr, U8 index) {
    if (board[index] != WB && board[index] != BB) return -1;
    int side = board[index] > BP;

    int possible_moves = 0;
    for (int top_right = 1; top_right < 8; top_right++) {
        int move_index = index + top_right * 9;
        if (move_index > 63) break;
        if (move_index % 8 == 0) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int bottom_right = 1; bottom_right < 8; bottom_right++) {
        int move_index = index + bottom_right * -7;
        if (move_index < 0) break;
        if (move_index % 8 == 0) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int top_left = 1; top_left < 8; top_left++) {
        int move_index = index + top_left * 7;
        if (move_index > 63) break;
        if (move_index % 8 == 7) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int bottom_left = 1; bottom_left < 8; bottom_left++) {
        int move_index = index + bottom_left * -9;
        if (move_index < 0) break;
        if (move_index % 8 == 7) break;
        if ((board[move_index] > BP) == side && board[move_index]) break;

        mvarr->moves[mvarr->size++] =
            (move){index, move_index, board[index], board[move_index]};
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }

    return possible_moves;
}

int queen_move(move_array *mvarr, U8 index){
    int possible_moves = 0;
    possible_moves+=rook_move(mvarr,index);
    possible_moves+=bishop_move(mvarr,index);
    return possible_moves;
}


int main() {
    // init_board();
    board[index_to_number("E5")] = WB;
    board[index_to_number("A5")] = WB;
    show_board(board);
    show_single_list(WB);

    // move m;
    //  make_move(&m, index_to_number("E2"), index_to_number("E4"));
    //  init_move(&m, index_to_number("E1"), index_to_number("H4"));
    //  make_move(&m);
    // printf("\n move: %c\n", p_table[m.piece_move]);

    printf("\nPossible bishop moves: %d\n",
           bishop_move(&all_unchecked_moves, index_to_number("E5")));
    printf("%d", fingers_cross());
    return 0;
}