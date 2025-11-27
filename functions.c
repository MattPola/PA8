/**
 * @file functions.c
 * @author Matteo Coppola
 * @brief Definition file for functions
 * @date 2025-11-23
 */
#include "functions.h"

void initializeBoard(char gameBoard[][3])
{
    for(int i=0; i<3; i++) {
        for(int x=0; x<3; x++) {
            gameBoard[i][x]='*';
        }
    }
}

void printBoard(char gameBoard[][3])
{
    printf("    1   2   3\n");
    printf("1   %c   %c   %c\n", gameBoard[0][0], gameBoard[0][1], gameBoard[0][2]);
    printf("2   %c   %c   %c\n", gameBoard[1][0], gameBoard[1][1], gameBoard[1][2]);
    printf("3   %c   %c   %c\n", gameBoard[2][0], gameBoard[2][1], gameBoard[2][2]);
}

int checkMove(int choice[2], char gameBoard[][3])
{
    if(!((choice[0]>=1 && choice[0]<=3) && (choice[1]>=1 && choice[1]<=3))) {
        return OUT_OF_BOUNDS;
    }
    if(gameBoard[choice[0]-1][choice[1]-1]!='*') {
        return SPOT_TAKEN;
    }
    return VALID_MOVE;
}

int checkIfOver(char gameBoard[][3])
{
    int playerCount=0, comCount=0, totalCount=0, boardFull=0;
    //Checks each row for a win
    for(int x=0; x<3; x++) {
        for(int y=0; y<3; y++) {
            if(gameBoard[x][y]=='X') {
                playerCount++;
                totalCount++;
            } else if(gameBoard[x][y]=='O') {
                comCount++;
                totalCount++;
            }
            if(playerCount==3) {
                return PLAYER_WON;
            } else if(comCount==3) {
                return COMPUTER_WON;
            }
        }
        playerCount=0;
        comCount=0;
    }
    if(totalCount==9) {
        boardFull=1;
    }

    //Checks each column for a win
    for(int x=0; x<3; x++) {
        for(int y=0; y<3; y++) {
            if(gameBoard[y][x]=='X') {
                playerCount++;
            } else if(gameBoard[y][x]=='O') {
                comCount++;
            }
            if(playerCount==3) {
                return PLAYER_WON;
            } else if(comCount==3) {
                return COMPUTER_WON;
            }
        }
        playerCount=0;
        comCount=0;
    }


    //Checks for diagonal wins
    for(int i=0; i<3; i++) {
        if(gameBoard[i][i]=='X') {
            playerCount++;
        } else if(gameBoard[i][i]=='O') {
            comCount++;
        }
        if(playerCount==3) {
            return PLAYER_WON;
        } else if(comCount==3) {
            return COMPUTER_WON;
        }
    }
    playerCount=0;
    comCount=0;

    for(int i=0; i<3; i++) {
        if(gameBoard[i][2-i]=='X') {
            playerCount++;
        } else if(gameBoard[i][2-i]=='O') {
            comCount++;
        }
        if(playerCount==3) {
            return PLAYER_WON;
        } else if(comCount==3) {
            return COMPUTER_WON;
        }
    }
    if(boardFull) {
        return GAME_TIE;
    }
    return 0;
}