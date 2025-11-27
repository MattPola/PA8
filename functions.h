/**
 * @file functions.h
 * @author Matteo Coppola
 * @brief Declaration file for functions
 * @date 2025-11-23
 */
#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <time.h>
#define VALID_MOVE 1
#define OUT_OF_BOUNDS -1
#define SPOT_TAKEN -2
#define GAME_TIE 2
#define PLAYER_WON 3
#define COMPUTER_WON 4

typedef struct {
    int moveState, gameOver;
    int computerMove[2];
    char gameBoard[3][3];
} gamePackage;

void initializeBoard(char gameBoard[][3]);
void printBoard(char gameBoard[][3]);
int checkMove(int choice[2], char gameBoard[][3]);
int checkIfOver(char gameBoard[][3]);

#endif