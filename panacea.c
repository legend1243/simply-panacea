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
int castle_rights_white = 0;
int castle_rights_black = 0;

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
    if (!p) return;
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

void init_board_from_fen(char *FEN_string) {
    U8 FEN_board[64] = {0};
    int i = 63;
    int c = 0;
    while (FEN_string[c] != '\0' && FEN_string[c] != ' ' && i>=0) {
        printf("C: %d\n",i);
        if ((FEN_string[c] > '0') && (FEN_string[c] < '9')) {
            i -= FEN_string[c] - '0';
            c++;
        }
        switch (FEN_string[c]) {
            case 'P': FEN_board[i] = WP;i--;c++; break;
            case 'N': FEN_board[i] = WN;i--;c++; break;
            case 'B': FEN_board[i] = WB;i--;c++; break;
            case 'R': FEN_board[i] = WR;i--;c++; break;
            case 'Q': FEN_board[i] = WQ;i--;c++; break;
            case 'K': FEN_board[i] = WK;i--;c++; break;
            case 'p': FEN_board[i] = BP;i--;c++; break;
            case 'n': FEN_board[i] = BN;i--;c++; break;
            case 'b': FEN_board[i] = BB;i--;c++; break;
            case 'r': FEN_board[i] = BR;i--;c++; break;
            case 'q': FEN_board[i] = BQ;i--;c++; break;
            case 'k': FEN_board[i] = BK;i--;c++; break;
            case '/':c++; break;
            default: break;
        }

    }
    if(FEN_string[c+1] == 'w'){
        ply = 0;
    }else if(FEN_string[c+1] == 'b'){
        ply = 1;
    }
    memset(piece_list_main, 0, sizeof(piece_list_main)); 
    show_single_list(WP);
    memset(board, 0, sizeof(board)); 
    for(int j = 0;j<64;j++){
        if(FEN_board[j] == NX) continue;
        piece_list_add(FEN_board[j],j);
    }
    memcpy(board,FEN_board,sizeof(board));
    show_single_list(WP);
    show_board(FEN_board);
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
    MoveWrongTurn,
    MoveCannibal,
    MoveEMPTY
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

// note this is 1.1 revision, i will add more later
typedef enum { no_castle, castle_left, castle_right } castling;

typedef struct {
    U8 start_square;
    U8 end_square;
    piece_type piece_move;
    piece_type piece_capture;
    U8 is_promotion;
    // U8 is_castle;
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
        printf("\nSQUARE IS EMPTY HOW TO MOVE: %d\n", start_square);
        return MoveEMPTY;
    }
    if (((board[start_square] > WK) == (board[end_square] > WK)) &&
        board[end_square]) {
        printf("\nU EAT UR OWN FLESH??\n");
        return MoveCannibal;
    }
    piece_type piece_move = board[start_square];
    piece_type piece_capture = board[end_square];

    move mv = (move){start_square, end_square, piece_move, piece_capture, NX};
    *m = mv;
    return OK;
}

void make_move(move *m) {
    ply++;
    board[m->end_square] = m->is_promotion ? m->is_promotion : m->piece_move;
    board[m->start_square] = NX;

    piece_list_delete(m->piece_move, m->start_square);
    piece_list_delete(m->piece_capture, m->start_square);
    piece_list_add(m->piece_move, m->end_square);
    piece_list_add(m->is_promotion, m->end_square);
}

void undo_move(move *m) {
    ply--;
    board[m->end_square] = m->piece_capture;
    board[m->start_square] = m->piece_move;

    piece_list_delete(m->is_promotion, m->end_square);
    piece_list_delete(m->piece_move, m->end_square);
    piece_list_add(m->piece_move, m->start_square);
    piece_list_add(m->piece_capture, m->end_square);
}

// castling not included yet
int king_move(move_array *mvarr, U8 index) {
    int side = board[index] > WK;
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
        if ((board[move_index] > WK) == side && board[move_index]) continue;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
    }
    return possible_moves;
}

int knight_move(move_array *mvarr, U8 index) {
    int side = board[index] > WK;
    int file = index % 8;

    const int knight_table[8] = {
        +15, +17, //
        +6,  +10, //
        -10, -6,  //
        -17, -15, //
    };
    int possible_moves = 0;
    for (int i = 0; i < 8; i++) {
        int offset = knight_table[i];
        if ((offset == -17 || offset == 15) && file == 0) continue;
        if ((offset == 6 || offset == -10) && file <= 1) continue;
        if ((offset == -15 || offset == 17) && file == 7) continue;
        if ((offset == -6 || offset == 10) && file >= 6) continue;
        int move_index = offset + index;

        if (move_index < 0 || move_index > 63) continue;
        // board_index x =  number_to_index(move_index);
        // printf("knight square: %c%c\n",x.column,x.row);
        if (((board[move_index] > WK) == side) && board[move_index]) continue;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);

        possible_moves++;
    }
    return possible_moves;
}

int rook_move(move_array *mvarr, U8 index) {
    // if (board[index] != WR && board[index] != BR) return -1;
    int side = board[index] > WK;

    int possible_moves = 0;
    for (int right = 1; right < 8; right++) {
        int move_index = index + right;
        if (move_index > 63) break;
        if (move_index % 8 == 0) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int left = 1; left < 8; left++) {
        int move_index = index - left;
        if (move_index < 0) break;
        if (move_index % 8 == 7) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int up = 1; up < 8; up++) {
        int move_index = index + up * 8;
        if (move_index > 63) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int down = 1; down < 8; down++) {
        int move_index = index - down * 8;
        if (move_index < 0) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }

    return possible_moves;
}

int bishop_move(move_array *mvarr, U8 index) {
    // if (board[index] != WB && board[index] != BB) return -1;
    int side = board[index] > WK;

    int possible_moves = 0;
    for (int top_right = 1; top_right < 8; top_right++) {
        int move_index = index + top_right * 9;
        if (move_index > 63) break;
        if (move_index % 8 == 0) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int bottom_right = 1; bottom_right < 8; bottom_right++) {
        int move_index = index + bottom_right * -7;
        if (move_index < 0) break;
        if (move_index % 8 == 0) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int top_left = 1; top_left < 8; top_left++) {
        int move_index = index + top_left * 7;
        if (move_index > 63) break;
        if (move_index % 8 == 7) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }
    for (int bottom_left = 1; bottom_left < 8; bottom_left++) {
        int move_index = index + bottom_left * -9;
        if (move_index < 0) break;
        if (move_index % 8 == 7) break;
        if ((board[move_index] > WK) == side && board[move_index]) break;

        init_move(&mvarr->moves[mvarr->size++], index, move_index);
        possible_moves++;
        if ((board[move_index] < BP) == side && board[move_index]) break;
    }

    return possible_moves;
}

int queen_move(move_array *mvarr, U8 index) {
    int possible_moves = 0;
    possible_moves += rook_move(mvarr, index);
    possible_moves += bishop_move(mvarr, index);
    return possible_moves;
}

int promotion(move_array *mvarr, U8 index, int side, int file) {
    int possible_moves = 0;
    if (side) {
        int move_index = index + 8;
        if (!board[move_index]) {
            for (int i = WN; i < WK; i++) {
                mvarr->moves[mvarr->size++] =
                    (move){index, move_index, WP, 0, i};
                possible_moves++;
            }
        }
        int left_enemy = index + 7;
        int right_enemy = index + 9;
        if ((file != 0) && board[left_enemy] &&
            ((board[left_enemy] > WK) != side)) {
            for (int i = WN; i < WK; i++) {
                mvarr->moves[mvarr->size++] =
                    (move){index, left_enemy, WP, board[left_enemy], i};
                possible_moves++;
            }
        }

        if ((file != 7) && board[right_enemy] &&
            ((board[right_enemy] > WK) != side)) {
            for (int i = WN; i < WK; i++) {
                mvarr->moves[mvarr->size++] =
                    (move){index, right_enemy, WP, board[right_enemy], i};
                possible_moves++;
            }
        }
    } else {
        int move_index = index - 8;
        if (!board[move_index]) {
            for (int i = BN; i < BK; i++) {
                mvarr->moves[mvarr->size++] =
                    (move){index, move_index, BP, 0, i};
                possible_moves++;
            }
        }
        int left_enemy = index - 9;
        int right_enemy = index - 7;
        if ((file != 0) && board[left_enemy] &&
            ((board[left_enemy] > WK) != side)) {
            for (int i = BN; i < BK; i++) {
                mvarr->moves[mvarr->size++] =
                    (move){index, left_enemy, BP, board[left_enemy], i};
                possible_moves++;
            }
        }

        if ((file != 7) && board[right_enemy] &&
            ((board[right_enemy] > WK) != side)) {
            for (int i = BN; i < BK; i++) {
                mvarr->moves[mvarr->size++] =
                    (move){index, right_enemy, BP, board[right_enemy] > WK, i};
                possible_moves++;
            }
        }
    }
    return possible_moves;
}

int pawn_move(move_array *mvarr, U8 index) {
    int possible_moves = 0;
    int side = board[index] > WK;
    int file = index % 8;
    int rank = index / 8;
    if (!side && rank == 7) {
        possible_moves += promotion(mvarr, index, side, file);
        return possible_moves;
    } else if (side && rank == 1) {
        possible_moves += promotion(mvarr, index, side, file);
        return possible_moves;
    }
    if (!side) {
        if (rank == 8) return 0;
        // printf("rank: %d\n", rank);
        int move_index = index + 8;
        if (!board[move_index]) {
            init_move(&mvarr->moves[mvarr->size++], index, move_index);
            possible_moves++;
        }
        int move_index2 = index + 16;
        if (!board[move_index] && !board[move_index2] && (rank == 1)) {
            init_move(&mvarr->moves[mvarr->size++], index, move_index2);
            possible_moves++;
        }
        int left_enemy = index + 7;
        int right_enemy = index + 9;
        if ((file != 0) && board[left_enemy] &&
            ((board[left_enemy] > WK) != side)) {
            init_move(&mvarr->moves[mvarr->size++], index, left_enemy);
            possible_moves++;
        }

        if ((file != 7) && board[right_enemy] &&
            ((board[right_enemy] > WK) != side)) {
            init_move(&mvarr->moves[mvarr->size++], index, right_enemy);
            possible_moves++;
        }
    } else {
        if (rank < 1) return 0;
        int move_index = index - 8;
        if (!board[move_index]) {
            init_move(&mvarr->moves[mvarr->size++], index, move_index);
            possible_moves++;
        }
        int move_index2 = index - 16;
        if (!board[move_index] && !board[move_index2] && (rank == 6)) {
            init_move(&mvarr->moves[mvarr->size++], index, move_index2);
            possible_moves++;
        }
        int left_enemy = index - 9;
        int right_enemy = index - 7;
        if ((file != 0) && board[left_enemy] &&
            ((board[left_enemy] > WK) != side)) {
            init_move(&mvarr->moves[mvarr->size++], index, left_enemy);
            possible_moves++;
        }

        if ((file != 7) && board[right_enemy] &&
            ((board[right_enemy] > WK) != side)) {
            init_move(&mvarr->moves[mvarr->size++], index, right_enemy);
            possible_moves++;
        }
    }

    return possible_moves;
}

void update_castle_status(move *m, bool make) {
    if (make) {
        if (m->start_square == piece_list_main[WR].squares[0]) {
            castle_rights_white |= 0b10;
        } else if (m->start_square == piece_list_main[WR].squares[0]) {
            castle_rights_white |= 0b1;
        } else if (m->piece_move == WK) {
            castle_rights_white |= 0b11;
        }
        if (m->start_square == piece_list_main[BR].squares[0]) {
            castle_rights_black |= 0b10;
        } else if (m->start_square == piece_list_main[BR].squares[0]) {
            castle_rights_black |= 0b1;
        } else if (m->piece_move == BK) {
            castle_rights_black |= 0b11;
        }
    }
}

int castle_move() {}

int castle_undo_move() {}

int generate_all_moves(move_array *mv_arr) {
    int side = ply % 2;
    int start = side ? 7 : 1;
    int end = side ? 13 : 7;
    int possible_moves = 0;
    for (int i = start; i < end; i++) {
        for (int j = 0; j < piece_list_main[i].size; j++) {
            U8 sq = piece_list_main[i].squares[j];
            int move = 0;
            switch (i) {
                case WP:
                case BP: move += pawn_move(mv_arr, sq); break;
                case WN:
                case BN: move += knight_move(mv_arr, sq); break;
                case WB:
                case BB: move += bishop_move(mv_arr, sq); break;
                case WR:
                case BR: move += rook_move(mv_arr, sq); break;
                case WQ:
                case BQ: move += queen_move(mv_arr, sq); break;
                case WK:
                case BK: move += king_move(mv_arr, sq); break;
                default: break;
            }
            possible_moves += move;
        }
    }
    return possible_moves;
}

void test_individual() {
    int sq = index_to_number("H8");
    board[sq] = WN;
    show_board(board);
    printf("\nPossible knight moves: %d\n",
           knight_move(&all_unchecked_moves, sq));
}

int main() {
    init_board_from_fen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w");
    move m;
    init_move(&m, index_to_number("E2"), index_to_number("E4"));
    make_move(&m);
    move m2;
    init_move(&m2, index_to_number("E7"), index_to_number("E5"));
    make_move(&m2);
    show_board(board);

    
    // printf("\nall possible moves: %d\n",
    //        generate_all_moves(&all_unchecked_moves));

    printf("\nerror? %d\n", fingers_cross());
    return 0;
}