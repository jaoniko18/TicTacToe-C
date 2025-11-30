#include <stdio.h>
#include "game.h"

void init_board(char board[BOARD_SIZE][BOARD_SIZE])
{
    /* TODO: set all cells to EMPTY */
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE])
{
    int r, c;
    printf("\n");
    for (r = 0; r < BOARD_SIZE; r++)
    {
        for (c = 0; c < BOARD_SIZE; c++)
        {
            char cell = board[r][c];
            if (cell == EMPTY)
            {
                cell = ' ';
            }
            printf(" %c ", cell);
            if (c < BOARD_SIZE - 1)
            {
                printf("|");
            }
        }
        printf("\n");
        if (r < BOARD_SIZE - 1)
        {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int is_move_valid(char board[BOARD_SIZE][BOARD_SIZE], int row, int col)
{
    /* TODO: check bounds and that cell is EMPTY */
    if (row >= BOARD_SIZE || row < 0 || col >= BOARD_SIZE || col < 0)
    {
        return -1;
    }
    else
    {
        if (board[row][col] != EMPTY)
            return -1;
    }
    return 0;
}

void apply_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col, char player)
{
    /* TODO: assume move is valid and place player's symbol */
    board[row][col] = player;
}

int is_board_full(char board[BOARD_SIZE][BOARD_SIZE])
{
    /* TODO: return 1 if no EMPTY cells, else 0 */
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == EMPTY)
                return 0;
        }
    }
    return 1;
}

char check_winner(char board[BOARD_SIZE][BOARD_SIZE])
{
    /* rows */
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] != EMPTY &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return board[i][0];
        }
    }

    /* columns */
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[0][j] != EMPTY &&
            board[0][j] == board[1][j] &&
            board[1][j] == board[2][j])
        {
            return board[0][j];
        }
    }

    /* main diagonal */
    if (board[0][0] != EMPTY &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return board[0][0];
    }

    /* anti-diagonal */
    if (board[0][2] != EMPTY &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return board[0][2];
    }

    /* no winner */
    return EMPTY;
}
