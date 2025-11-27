/**
 * @file client.c
 * @author Matteo Coppola
 * @brief Handles the client side of the game
 * @date 2025-11-23
 */
#include "functions.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
//inet_pton
void error(char *msg);

int main(int argc, char *argv[])
{
    //SETS UP CLIENT
    if (argc != 3)
    {
        fprintf(stderr,"usage %s hostname port\n", argv[0]);
        exit(0);
    }
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }
    struct sockaddr_in serv_addr;
    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(atoi(argv[2]));
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported\n");
    }
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR connecting");
    }

    // Ask the user to input the message
    gamePackage buffer;
    printf("Welcome to the TicTacToe game\n");

    while(1) {
        //GETS COMPUTER'S MOVE
        int playerChoice[2];
        if (read(sockfd, &buffer, sizeof(gamePackage)) < 0) {
            error("ERROR reading from socket");
        }
        if(!(buffer.computerMove[0]==-1)) {
            printf("Computer enter a row, column: %d %d\n", buffer.computerMove[0], buffer.computerMove[1]);
            printBoard(buffer.gameBoard);
            if(buffer.gameOver==COMPUTER_WON) {
                printf("Computer Won!!!\n");
                break;
            } else if(buffer.gameOver==GAME_TIE) {
                printf("It was a tie!!!\n");
                break;
            }
        } else {
            printBoard(buffer.gameBoard);
        }

        //GETS PLAYER'S MOVE
        printf("Player turn...\n");

        do {
           printf("Enter a row, column: ");
            if(!scanf("%d %d", &playerChoice[0], &playerChoice[1])) {
                printf("ONLY INTEGERS\n");
                exit(1);
            }

            //Sends player move
            if (write(sockfd, playerChoice, sizeof(playerChoice)) < 0) {
                error("ERROR writing to socket");
            }

            //Displays player's move if valid
            if (read(sockfd, &buffer, sizeof(gamePackage)) < 0) {
                error("ERROR reading from socket");
            }
            if(buffer.moveState==OUT_OF_BOUNDS) {
                printf("Row and column number must be between 1 and 3\n");
            } else if(buffer.moveState==SPOT_TAKEN) {
                printf("Spot already taken\n");
            }
            
        }while(buffer.moveState!=VALID_MOVE);
        printBoard(buffer.gameBoard);
        if(buffer.gameOver==PLAYER_WON) {
            printf("Player Won!!!\n");
            break;
        } else if(buffer.gameOver==GAME_TIE) {
            printf("It was a tie!!!\n");
            break;
        } 

        printf("Computer turn...\n");
    }
    
    close(sockfd);
    return 0;
}

void error(char *msg)
{
    perror(msg);
    exit(0);
}