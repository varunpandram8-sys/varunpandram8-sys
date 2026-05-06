#include <stdio.h>
#include <stdlib.h>


void initializeBoard();
void printBoard();
int checkWin();
int isBoardFull();
int playerMove(int player);
int computerMove();
int findWinningMove(char mark);
void playGame(int mode, int *p1Score, int *p2Score, int *draws);



char board[10];


void initializeBoard() {
    for(int i = 1; i <= 9; i++) {
        board[i] = '0' + i;
    }
}


void printBoard() {
    system("cls");

    printf("\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[1], board[2], board[3]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[4], board[5], board[6]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[7], board[8], board[9]);
    printf("     |     |     \n\n");
}


int checkWin() {
    int wins[8][3] = {
        {1,2,3},{4,5,6},{7,8,9},
        {1,4,7},{2,5,8},{3,6,9},
        {1,5,9},{3,5,7}
    };

    for(int i = 0; i < 8; i++) {
        if(board[wins[i][0]] == board[wins[i][1]] &&
           board[wins[i][1]] == board[wins[i][2]]) {
            return 1;
        }
    }
    return 0;
}


int isBoardFull() {
    for(int i = 1; i <= 9; i++) {
        if(board[i] != 'X' && board[i] != 'O') return 0;
    }
    return 1;
}


int playerMove(int player) {
    int pos;
    printf("Player %d, enter position: ", player);
    scanf("%d", &pos);

    if(pos < 1 || pos > 9 || board[pos] == 'X' || board[pos] == 'O') {
        printf("Invalid move! Try again.\n");
        return playerMove(player);
    }

    return pos;
}


int findWinningMove(char mark) {
    int wins[8][3] = {
        {1,2,3},{4,5,6},{7,8,9},
        {1,4,7},{2,5,8},{3,6,9},
        {1,5,9},{3,5,7}
    };

    for(int i = 0; i < 8; i++) {
        int a = wins[i][0];
        int b = wins[i][1];
        int c = wins[i][2];

        if(board[a] == mark && board[b] == mark && board[c] != 'X' && board[c] != 'O') return c;
        if(board[a] == mark && board[c] == mark && board[b] != 'X' && board[b] != 'O') return b;
        if(board[b] == mark && board[c] == mark && board[a] != 'X' && board[a] != 'O') return a;
    }
    return -1;
}


int computerMove() {
    int move;

    move = findWinningMove('O');
    if(move != -1) return move;

    move = findWinningMove('X');
    if(move != -1) return move;

    if(board[5] != 'X' && board[5] != 'O') return 5;

    for(int i = 1; i <= 9; i++) {
        if(board[i] != 'X' && board[i] != 'O') return i;
    }

    return 1;
}


void playGame(int mode, int *p1Score, int *p2Score, int *draws) 



{
    int player = 1, move;
    char mark;

    initializeBoard();

    while(1) {
        printBoard();

        if(mode == 1)
            printf("[PVP] Player1: %d | Player2: %d | Draws: %d\n\n", *p1Score, *p2Score, *draws);
        else
            printf("[PVC] Player: %d | Computer: %d | Draws: %d\n\n", *p1Score, *p2Score, *draws);

        if(player % 2 != 0) 
        {
            mark = 'X';
            move = playerMove(1);
        } 
        else{
            mark = 'O';
            if(mode == 2) 
            {
                move = computerMove();
                printf("Computer chooses %d\n", move);
            } 
            else{
                move = playerMove(2);
            }
        }

        board[move] = mark;

        if(checkWin())
        {
            printBoard();

            if(player % 2 != 0) {
                printf("Player 1 Wins!\n");
                (*p1Score)++;
            } else {
                if(mode == 2) printf("Computer Wins!\n");
                else printf("Player 2 Wins!\n");
                (*p2Score)++;
            }
            break;
        }

        if(isBoardFull()) 
        {
            printBoard();
            printf("It's a Draw!\n");
            (*draws)++;
            break;
        }

        player++;
    }
}


int main() {
    int mode, choice;

    
    int pvp_p1 = 0, pvp_p2 = 0, pvp_draw = 0;
    int pvc_player = 0, pvc_computer = 0, pvc_draw = 0;

    do {
        printf("=== TIC TAC TOE ===\n");
        printf("1. Player vs Player\n");
        printf("2. Player vs Computer\n");
        printf("Enter your choice: ");
        scanf("%d", &mode);

        if(mode == 1) {
            playGame(1, &pvp_p1, &pvp_p2, &pvp_draw);
            printf("\n[PVP Score] Player1: %d | Player2: %d | Draws: %d\n", pvp_p1, pvp_p2, pvp_draw);
        }
        else if(mode == 2) {
            playGame(2, &pvc_player, &pvc_computer, &pvc_draw);
            printf("\n[PVC Score] Player: %d | Computer: %d | Draws: %d\n", pvc_player, pvc_computer, pvc_draw);
        }
        else {
            printf("Invalid choice!\n");
            continue;
        }

        printf("\nPlay again? (1 = Yes, 0 = No): ");
        scanf("%d", &choice);

        

    } while(choice == 1);

    printf("Thanks for playing!\n");
    return 0;
}