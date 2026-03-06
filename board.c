#include <stdio.h>
#include "board.h"
#include "links.h"
char board[boardsize][boardsize];
int choice=1;
void create_board(){
    board[0][0]=' ';
    for(int i=1;i<boardsize;i++) 
        board[0][i]=i-1;
    for(int j=1;j<boardsize;j++) 
        board[j][0]=j-1;
    for(int i=1;i<boardsize;i++){   
        for(int j=1;j<boardsize;j++)
            board[i][j]='*';
    }
    board[1][1]=' ';
    board[1][boardsize-1]=' ';
    board[boardsize-1][boardsize-1]=' ';
    board[boardsize-1][1]=' ';
}
void print_board() {
    for(int i=0;i<boardsize;i++) {
        if(i==2|| i==boardsize-1){
            printf("       ");
            printf("\033[31m");
            for(int j=0;j<(boardsize - 3)*3;j++) printf("-");
            printf("\033[0m\n");}        
        for(int k=0;k<boardsize;k++) {
            if((k==2 || k==boardsize- 1) && i>1 && i<boardsize-1) printf("\033[34m|\033[0m "); 
            if(((k==2)&&(i==1 || i==boardsize-1))||(i==0&&(k==2||k==boardsize- 1)))  printf("  ");
            if(i==0&&k==0) printf("   ");
            else if(i==0)  printf("%2d ",board[i][k]);
            else if(k==0)  printf("%2d  ",board[i][k]);
            else{
                if(board[i][k]=='R'&&check_redlink(i,k))   printf("\033[31m%c\033[0m  ",board[i][k]);   
                else if(board[i][k]=='B'&&check_bluelink(i,k))  printf("\033[34m%c\033[0m  ",board[i][k]);
                else   printf("%c  ",board[i][k]);}
        }
        printf("\n");
    }
    printf("\n");
}

int valid_check(int r,int c){
    if(r<0||r>=boardsize-1 || c<0 || c>=boardsize-1){
        printf("Invalid Coordinates\n");
        return 0;}
    int row=r+1;
    int col=c+1;
    if((row==1 && col==1)||(row==1 && col==boardsize-1)|| 
        (row==boardsize-1 && col==1)||(row==boardsize-1 && col==boardsize-1)){
        printf("Can't place here\n");
        return 0;}
    if(board[row][col]!='*'){
        printf("Position occupied!\n");
        return 0;}
    if(choice==1 &&(col==1 || col==boardsize-1)){
        printf("RED can't play on this edge\n");
        return 0;}
    if (choice==0 && (row==1 || row ==boardsize- 1)){
        printf("BLUE can't play on this edge\n");
        return 0;}
    return 1;
}
