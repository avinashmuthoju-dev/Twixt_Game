#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "board.h"
#include "links.h"
#include "game.h"

int main(){
    create_board();
    print_board();
    printf("Enter -1 -1 to exit the game\n");
    while(1){
        int r,c;
        if(choice == 1)
            printf("RED move (r c): ");
        else
            printf("BLUE move (r c): ");
        if(scanf("%d %d", &r, &c) != 2) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }
        if(r==-1 && c==-1){
            printf("Game Over\n");
            break;
        }
        if(!valid_check(r, c)) continue;
        int row=r+1;
        int col=c+1;
        if(choice==1){
            board[row][col]='R';
            new_links(row,col,'R');
        }
        else{
            board[row][col]='B';
            new_links(row,col,'B');
        }
        print_board();
        if(red_wins()){
            printf("RED wins!\n");
            break;
        }
        if(blue_wins()){
            printf("BLUE wins!\n");
            break;
        }
        choice=!choice;
    }
    return 0;
}
