#include <stdio.h>

char board[3][3]; // plateau du jeu

// Initialise le plateau avec des espaces
void initboard() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j] = ' ';
}

// Affiche le plateau
void printboard() {
    for(int i=0;i<3;i++) {
        for(int j=0;j<3;j++) {
            printf("%c", board[i][j]);
            if(j<2) printf("|");
        }
        printf("\n");
        if(i<2) printf("-----\n");
    }
}

// Vérifie si un joueur a gagné
int checkwin() {
    // Vérifie lignes et colonnes
    for(int i=0;i<3;i++) {
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2] && board[i][0]!=' ')
            return 1; // un joueur gagne
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i] && board[0][i]!=' ')
            return 1;
    }
    // Vérifie diagonales
    if(board[0][0]==board[1][1] && board[1][1]==board[2][2] && board[0][0]!=' ')
        return 1;
    if(board[0][2]==board[1][1] && board[1][1]==board[2][0] && board[0][2]!=' ')
        return 1;
    return 0; // personne ne gagne
}

// Boucle principale du jeu
void play() {
    int turn = 0; // 0 = joueur X, 1 = joueur O
    int moves = 0;
    int row, col;
    while(1) {
        printboard();
        printf("Player %c, enter row and column (0-2): ", turn==0?'X':'O');
        scanf("%d %d", &row, &col);
        if(row<0 || row>2 || col<0 || col>2 || board[row][col]!=' ') {
            printf("Invalid move! Try again.\n");
            continue;
        }
        board[row][col] = (turn==0)?'X':'O';
        moves++;
        if(checkwin()) {
            printboard();
            printf("Player %c wins!\n", (turn==0)?'X':'O');
            break;
        }
        if(moves==9) {
            printboard();
            printf("It's a draw!\n");
            break;
        }
        turn = 1-turn; // change de joueur
    }
}

int main() {
    initboard();
    play();
    return 0;
}
