#include "minmax.h"
#include <limits.h>

/* Helper to switch player */
static char other_player(char p)
{
    if (p == PLAYER_HUMAN)
        return PLAYER_AI;
    else
        return PLAYER_HUMAN;
}

/* You decide scoring convention
   e.g. +10 AI wins, -10 human wins, 0 draw.
*/
int minimax(char board[BOARD_SIZE][BOARD_SIZE],
            char maximizing_player,
            char current_player)
{
    /* TODO:
       1. Check winner using check_winner().
       2. If terminal state: return score.
       3. If current_player == maximizing_player:
            - try all valid moves
            - recursively call minimax(...)
            - keep the maximum score
          else (minimizing player):
            - keep the minimum score
       4. Undo moves after trying (set back to EMPTY).
    */
    char winner = check_winner(board);
    int maxScore = INT_MIN;
    int minScore = INT_MAX;
    int currScore = 0;
    if (winner == PLAYER_AI)
        return 10;
    if (winner == PLAYER_HUMAN)
        return -10;
    if (winner == EMPTY && is_board_full(board) == 1)
    {
        return 0;
    }
    else
    {
        if (current_player == maximizing_player)
        {
            for (int row = 0; row < BOARD_SIZE; row++)
            {
                for (int column = 0; column < BOARD_SIZE; column++)
                {
                    if (is_move_valid(board, row, column) == 0)
                    {
                        apply_move(board, row, column, current_player);
                        currScore = minimax(board, maximizing_player, other_player(current_player));
                        maxScore = max(currScore, maxScore);
                        board[row][column] = EMPTY;
                    }
                }
            }
            return maxScore;
        }
        // minimazing
        else
        {
            for (int row = 0; row < BOARD_SIZE; row++)
            {
                for (int column = 0; column < BOARD_SIZE; column++)
                {
                    if (is_move_valid(board, row, column) == 0)
                    {
                        apply_move(board, row, column, current_player);
                        currScore = minimax(board, maximizing_player, other_player(current_player));
                        minScore = min(currScore, minScore);
                        board[row][column] = EMPTY;
                    }
                }
            }
            return minScore;
        }
    }
}

int max(int a, int b)
{
    if (a >= b)
        return a;
    else
        return b;
}
int min(int a, int b)
{
    if (a <= b)
        return a;
    else
        return b;
}

void find_best_move(char board[BOARD_SIZE][BOARD_SIZE],
                    char ai_player,
                    int *best_row,
                    int *best_col)
{
    /* TODO:
       Loop on all cells:
         - if move valid:
             - play move
             - call minimax(...)
             - undo move
             - keep best score and corresponding row/col
       Write result into *best_row and *best_col.
    */
    int score = 0;
    int curCol;
    int curRow;
    int maxScore = INT_MIN;
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int column = 0; column < BOARD_SIZE; column++)
        {
            if (is_move_valid(board, row, column) == 0)
            {
                apply_move(board, row, column, ai_player);
                score = minimax(board, ai_player, other_player(ai_player));
                board[row][column] = EMPTY;
                if (maxScore <= score)
                {
                    maxScore = score;
                    curRow = row;
                    curCol = column;
                }
            }
        }
    }
    *best_col = curCol;
    *best_row = curRow;
}
