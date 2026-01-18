#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Define constants
#define BOARD_SIZE 100
#define PLAYER_COUNT 2

// Create global arrays so we don't have to fight with pointers in the functions
int board[BOARD_SIZE + 1]; // Stores (Snakes/Ladders)
bool mines[BOARD_SIZE + 1]; // Stores mine locations

// Player structure
typedef struct {
    char name[30];
    int position;
    bool skipTurn;
    bool isAI;

} Player;

void initializeBoard();

void drawBoard(Player players[]);

char* checkSquare(Player *p);

int main()
{
    srand(time(NULL));
    initializeBoard();

    Player players[PLAYER_COUNT];
    int choice;

    printf("Welcome to Snakes & Ladders by Hurraira Bhatti!\n");
    printf("1. Play against AI\n2. Play against a Friend\nEnter choice: ");
    scanf("%d", &choice);
    getchar();

    printf("Player 1 Enter Name: ");
    fgets(players[0].name, 50, stdin);
    players[0].name[strcspn(players[0].name, "\n")] = 0;
    players[0].position = 1;
    players[0].skipTurn = false;
    players[0].isAI = false;

    if (choice == 2) {
        printf("Player 2 Enter Name: ");
        fgets(players[1].name, 50, stdin);
        players[1].name[strcspn(players[1].name, "\n")] = 0;
        players[1].isAI = false;
    } else {
        strcpy(players[1].name, "Hurraira Bhatti (AI)");
        players[1].isAI = true;
    }
    players[1].position = 1;
    players[1].skipTurn = false;

    bool gameOver = false;
    char lastAction[200] = "Game Started! Good luck.";

    while (!gameOver) {
        for (int i = 0; i < PLAYER_COUNT; i++) {
            Player *p = &players[i];
            drawBoard(players);
            printf("Last Action: %s\n", lastAction);

            if (p->skipTurn) {
                printf("\n>>> %s is skipping this turn...\n", p->name);
                p->skipTurn = false;
                printf("Press Enter to continue...");
                getchar();
                sprintf(lastAction, "%s skipped their turn.", p->name);
                continue;
            }

            if (p->isAI) {
                printf("\n[%s] is rolling...\n", p->name);
                sleep(0);
            } else {
                printf("\n[%s]'s turn. Press Enter to roll...", p->name);
                getchar();
            }

            int roll = (rand() % 6) + 1;
            p->position += roll;
            if (p->position > BOARD_SIZE) p->position = BOARD_SIZE;

            sprintf(lastAction, "%s rolled a %d and moved to %d", p->name, roll, p->position);
            char *effect = checkSquare(p);
            if (strlen(effect) > 0) {
                strcat(lastAction, " | ");
                strcat(lastAction, effect);
            }

            if (p->position >= BOARD_SIZE) {
                drawBoard(players);
                printf("\n*** %s WINS THE GAME! ***\n", p->name);
                gameOver = true;
                break;
            }
        }
    }
    return 0;

}

void initializeBoard() {
    for (int i = 0; i <= BOARD_SIZE; i++) {
        board[i] = 0;
        mines[i] = false;
    }
    // Snakes (Head -> Tail)
    board[99] = 8; board[50] = 28; board[67] = 54; board[25] = 15;
    // Ladders (Base -> Top)
    board[2] = 14; board[30] = 50; board[65] = 86;
    // Mines
    mines[24] = true; mines[85] = true; mines[48] = true; mines[77] = true;
}

void drawBoard(Player players[]) {
    printf("Player 1: %s -> 😄\n", players[0].name);
    printf("Player 2: %s -> 😊\n", players[1].name);
    printf("----------------------- SNAKES & LADDERS -----------------------\n");

    for (int i = 9; i >= 0; i--) {
        for (int j = 0; j < 10; j++) {
            int currentSquare;
            if (i % 2 == 1) currentSquare = (i * 10) + (10 - j);
            else currentSquare = (i * 10) + (j + 1);

            char content[30] = ""; // Increased buffer for safety

            // 1. Determine square content
            if (players[0].position == currentSquare && players[1].position == currentSquare) {
                strcpy(content, "😄😊");
            } else if (players[0].position == currentSquare) {
                strcpy(content, "😄");
            } else if (players[1].position == currentSquare) {
                strcpy(content, "😊");
            } else if (board[currentSquare] != 0) {
                if (board[currentSquare] < currentSquare) sprintf(content, "🐍%d", board[currentSquare]);
                else sprintf(content, "🪜%d", board[currentSquare]);
            } else if (mines[currentSquare]) {
                strcpy(content, "💣");
            } else {
                sprintf(content, "%d", currentSquare);
            }

            // 2. Print with specific padding logic
            printf("[%s]", content);

            // Manual padding based on content length for perfect alignment
            // Note: Emojis aren't single-byte, so we check for them or handle standard digit widths
            int len = strlen(content);
            if (len < 2) printf("  ");      // Single digits (1-9)
            else if (len < 4) printf(" ");  // Double digits (10-99) or symbols

            printf("\t");
        }
        printf("\n\n");
    }
    printf("----------------------------------------------------------------\n");
}

char* checkSquare(Player *p) {
    int pos = p->position;
    static char msg[100];
    msg[0] = '\0'; // To clear string buffer so function can return empty string if no conditions are met

    if (board[pos] != 0) {
        int oldPos = pos;
        p->position = board[pos];
        if (p->position < oldPos)
            sprintf(msg, "🐍 SNAKE BITE! %s falls to %d", p->name, p->position);
        else
            sprintf(msg, "🪜 LADDER! %s climbs to %d", p->name, p->position);
    } else if (mines[pos]) {
        p->skipTurn = true;
        sprintf(msg, "💣 BOOM! %s hit a mine! Next turn skipped.", p->name);
    }
    return msg;
}