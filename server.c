/**
 * @file server.c
 * @author Matteo Coppola
 * @brief Handles the server side of the game
 * @date 2025-11-23
 */
#include "functions.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <ifaddrs.h>
//for ip address
#include <arpa/inet.h>
//inet_ntoa
#define BUF_SIZE 256

void error(char *msg);
void printNameAndIP();
int main(int argc, char *argv[])
{
    srand(time(NULL));
    //SETS UP SERVER
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }
    printNameAndIP();
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }
    struct sockaddr_in serv_addr;
    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(argv[1]));
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        error("ERROR on binding");
    }
    if (listen(sockfd, 3)<0){
        close(sockfd);
        error("Listen failed");
    }
    while(1)
    {
        printf("Waiting for the new player to connect...\n");
        
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            error("ERROR on accept");
        } else {
            printf("The player is connected...\n");
        }
        gamePackage mainPackage;
        initializeBoard(mainPackage.gameBoard);
        mainPackage.gameOver=0;
        
        while(!mainPackage.gameOver) {
            //GETS PLAYERS INPUT
            int playerMove[2];
            printBoard(mainPackage.gameBoard);
            printf("Player turn...\n");
            if ((send(newsockfd, &mainPackage, sizeof(gamePackage), 0))<0) {
                error("ERROR writing to socket");
            }
            if (recv(newsockfd, playerMove, sizeof(playerMove), 0) < 0) {
                error("ERROR reading from socket");
            }
            mainPackage.moveState=checkMove(playerMove, mainPackage.gameBoard);
            
            //RUNS IF MOVE WAS VALID
            if(mainPackage.moveState==VALID_MOVE) {
                mainPackage.gameBoard[playerMove[0]-1][playerMove[1]-1]='X';
                mainPackage.gameOver=checkIfOver(mainPackage.gameBoard);
                if ((send(newsockfd, &mainPackage, sizeof(gamePackage), 0))<0) {
                    error("ERROR writing to socket");
                }
                printf("Player enter: %d %d\n", playerMove[0], playerMove[1]);
                printBoard(mainPackage.gameBoard);
                
                //CHECKS IF PLAYER WON
                if(mainPackage.gameOver!=0) {
                    if(mainPackage.gameOver==PLAYER_WON) {
                        printf("Player Won!!!\n");
                        break;
                    } else if(mainPackage.gameOver==GAME_TIE) {
                        printf("It was a tie!!!\n");
                        break;
                    }
                }

                //Handles computers move
                printf("Computer turn...\n");
                do {
                    mainPackage.computerMove[0]=rand()%3+1;
                    mainPackage.computerMove[1]=rand()%3+1;
                }while(checkMove(mainPackage.computerMove, mainPackage.gameBoard)!=VALID_MOVE);
                printf("Computer enter a row, column: %d %d\n", mainPackage.computerMove[0], mainPackage.computerMove[1]);
                mainPackage.gameBoard[mainPackage.computerMove[0]-1][mainPackage.computerMove[1]-1]='O';
                //CHECKS IF COMPUTER WON
                if((mainPackage.gameOver=checkIfOver(mainPackage.gameBoard))!=0) {
                    if ((send(newsockfd, &mainPackage, sizeof(gamePackage), 0))<0) {
                        error("ERROR writing to socket");
                    }
                    printBoard(mainPackage.gameBoard);
                    if(mainPackage.gameOver==COMPUTER_WON) {
                        printf("Computer Won!!!\n");
                        break;
                    } else if(mainPackage.gameOver==GAME_TIE) {
                        printf("It was a tie!!!\n");
                        break;
                    }
                }
            }
        }
        
        close(newsockfd);
    }
    return 0;
}

void error(char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

void printNameAndIP()
{
    char name[256];
    gethostname(name, 256);
    printf("I am %s\n", name);
    //@refrence: https://stackoverflow.com/questions/20800319/how-do-i-get-my-ip-address-in-c-on-linux
    struct ifaddrs *addrs, *tmp;
    getifaddrs(&addrs);
    tmp = addrs;
    while (tmp)
    {
    if (tmp->ifa_addr && tmp->ifa_addr->sa_family == AF_INET)
    {
    struct sockaddr_in *pAddr = (struct sockaddr_in *)tmp->ifa_addr;
    printf("%s: %s\n", tmp->ifa_name, inet_ntoa(pAddr->sin_addr));
    }
    tmp = tmp->ifa_next;
    }
    freeifaddrs(addrs);
}