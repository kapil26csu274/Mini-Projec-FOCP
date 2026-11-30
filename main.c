#include <stdio.h>

/* Display the 3x3 game board */
void displayBoard(char board[3][3])
{
    int i;

    printf("\n");
    for (i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);

        if (i < 2)
            printf("---+---+---\n");
    }
}

/* Check rows, columns and diagonals for a winner */
int checkWinner(char board[3][3], char player)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return 1;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return 1;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return 1;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return 1;

    return 0;
}

/* Clear the rest of an invalid input line */
void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Keep reading until the line is cleared */
    }
}

int main(void)
{
    char board[3][3];
    char player, again;
    int row, col, moves;
    int i, j, inputResult, gameOver;

    printf("=================================\n");
    printf("          TIC-TAC-TOE\n");
    printf("=================================\n");
    printf("Two Player Game: X and O\n");
    printf("Enter row and column numbers from 1 to 3.\n");

    do
    {
        /* Set all cells to empty */
        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 3; j++)
            {
                board[i][j] = ' ';
            }
        }

        player = 'X';
        moves = 0;
        gameOver = 0;

        while (moves < 9 && gameOver == 0)
        {
            displayBoard(board);

            printf("\nPlayer %c, enter row and column: ", player);
            inputResult = scanf("%d %d", &row, &col);

            if (inputResult != 2)
            {
                printf("Invalid input! Enter two numbers.\n");
                clearInput();
                continue;
            }

            if (row < 1 || row > 3 || col < 1 || col > 3)
            {
                printf("Invalid position! Use numbers from 1 to 3.\n");
                continue;
            }

            if (board[row - 1][col - 1] != ' ')
            {
                printf("This position is already occupied!\n");
                continue;
            }

            board[row - 1][col - 1] = player;
            moves++;

            if (checkWinner(board, player))
            {
                displayBoard(board);
                printf("\nPlayer %c wins!\n", player);
                gameOver = 1;
            }
            else if (moves == 9)
            {
                displayBoard(board);
                printf("\nThe game is a draw!\n");
                gameOver = 1;
            }
            else
            {
                if (player == 'X')
                    player = 'O';
                else
                    player = 'X';
            }
        }

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &again);

    } while (again == 'y' || again == 'Y');

    printf("\nThank you for playing!\n");

    return 0;
}
