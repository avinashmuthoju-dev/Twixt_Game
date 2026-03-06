#ifndef BOARD_H
#define BOARD_H
#define boardsize 25
extern char board[boardsize][boardsize];
extern int choice;
void create_board();
void print_board();
int valid_check(int r,int c);

#endif
