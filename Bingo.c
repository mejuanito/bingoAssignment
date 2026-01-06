//Megan 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5

// prototypes
void FillBingoCard(int PlayerBingoCard[5][5]);
void printBingoCard(int PlayerBingoCard[5][5]);
int pickNumber(int drawnNumbers[75], int *drawnCount);
int checkDrawnNumberBingoCard(int PlayerBingoCard[SIZE][SIZE], int number);
int checkBingoRow(int PlayerBingoCard[5][5]);
int checkBingoCol(int PlayerBingoCard[5][5]);
int checkBingoDiag(int PlayerBingoCard[5][5]);
int checkBingoRowAndCol(int PlayerBingoCard[5][5]);
void printBingoCardFile(int PlayerBingoCard[5][5], FILE *file);

void FillBingoCard(int PlayerBingoCard[5][5])
{
    int start, end;
    for (int col = 0; col < SIZE; col++)
    {
        start = col * 15 + 1;
        end = start + 14;

        for (int row = 0; row < SIZE; row++)
        {
            if (row == 2 && col == 2)
            {
                PlayerBingoCard[row][col] = 0; // Free space
            }
            else
            {
                PlayerBingoCard[row][col] = rand() % (end - start + 1) + start;
                int j = 0;
                while (j < row)
                {
                    if (PlayerBingoCard[row][col] == PlayerBingoCard[j][col])
                    {
                        PlayerBingoCard[row][col] = rand() % (end - start + 1) + start;
                        j = 0;
                    }
                    else
                    {
                        j++;
                    }
                }
            }
        }
    }
}

void printBingoCard(int PlayerBingoCard[5][5])
{
    printf("    B       I       N       G       O\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (PlayerBingoCard[i][j] == 0)
                printf("|   X   ");
            else
                printf("|  %2d   ", PlayerBingoCard[i][j]);
        }
        printf("|\n");
        printf("-----------------------------------------\n\n");
    }
}

int pickNumber(int drawnNumbers[75], int *drawnCount)
{
    int number;
    int i = *drawnCount;
    int j = 0;
    char letter;
    drawnNumbers[i] = rand() % 75 + 1;

    while (j < i)
    {
        if (drawnNumbers[i] == drawnNumbers[j])
        {
            drawnNumbers[i] = rand() % 75 + 1;
            j = 0;
        }
        else
        {
            j++;
        }
    }

    number = drawnNumbers[i];
    (*drawnCount)++;

    if (number <= 15)
        letter = 'B';
    else if (number <= 30)
        letter = 'I';
    else if (number <= 45)
        letter = 'N';
    else if (number <= 60)
        letter = 'G';
    else
        letter = 'O';

    printf("The next number is %c%d\n\n", letter, number);
    return number;
}

int checkDrawnNumberBingoCard(int PlayerBingoCard[5][5], int number)
{
    int win = 0;
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            if (PlayerBingoCard[row][col] == number)
            {
                PlayerBingoCard[row][col] = 0; // Mark number as drawn
                win = 1;                      // Used to check if the function returned true doesn't control loop
            }
        }
    }
    return win;
}

int checkBingoRow(int PlayerBingoCard[5][5])
{
    int win = 0;
    for (int row = 0; row < SIZE; row++)
    {
        int count = 0;
        for (int col = 0; col < SIZE; col++)
            if (PlayerBingoCard[row][col] == 0)
                count++;

        if (count == SIZE)
        {
            printf("You filled out a row - BINGO!!!\n");
            win = 1; // Used to check if the function returned true
        }
    }
    return win;
}

int checkBingoCol(int PlayerBingoCard[5][5])
{
    int win = 0;
    for (int col = 0; col < SIZE; col++)
    {
        int count = 0;
        for (int row = 0; row < SIZE; row++)
            if (PlayerBingoCard[row][col] == 0)
                count++;

        if (count == SIZE)
        {
            printf("You filled out a column - BINGO!!!\n");
            win = 1; // Used to check if the function returned true
        }
    }
    return win;
}

int checkBingoDiag(int PlayerBingoCard[5][5])
{
    int win = 0;
    int countDiag1 = 0, countDiag2 = 0;
    for (int i = 0; i < SIZE; i++)
    {
        if (PlayerBingoCard[i][i] == 0)
            countDiag1++;
        if (PlayerBingoCard[i][SIZE - 1 - i] == 0)
            countDiag2++;
    }
    if (countDiag1 == SIZE || countDiag2 == SIZE)
    {
        printf("You filled out a diagonal - BINGO!!!\n");
        win = 1; // Used to check if the function returned true
    }
    return win;
}

int checkBingoRowAndCol(int PlayerBingoCard[5][5])
{
    int win = 0;
    for (int row = 0; row < SIZE; row++)
    {
        int rowCount = 0;
        for (int col = 0; col < SIZE; col++)
            if (PlayerBingoCard[row][col] == 0)
                rowCount++;

        if (rowCount == SIZE)
        {
            for (int col = 0; col < SIZE; col++)
            {
                int colCount = 0;
                for (int r = 0; r < SIZE; r++)
                    if (PlayerBingoCard[r][col] == 0)
                        colCount++;

                if (colCount == SIZE)
                {
                    printf("You filled out a row and a column - BINGO!!!\n");
                    win = 1; // Used to check if the function returned true
                }
            }
        }
    }
    return win;
}

void printBingoCardFile(int PlayerBingoCard[5][5], FILE *file)
{
    fprintf(file, "    B       I       N       G       O\n");
    fprintf(file, "-----------------------------------------\n");
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (PlayerBingoCard[i][j] == 0)
                fprintf(file, "|   X   ");
            else
                fprintf(file, "|  %2d   ", PlayerBingoCard[i][j]);
        }
        fprintf(file, "|\n");
        fprintf(file, "-----------------------------------------\n\n");
    }
}

int main()
{
    srand(time(0));

    int drawnNumbers[75] = {0};
    int PlayerBingoCard[5][5] = {};
    int drawnCount = 0;
    char response;

    FillBingoCard(PlayerBingoCard);
    printBingoCard(PlayerBingoCard);

    FILE *file = fopen("BINGO.card", "w+");
    if (!file)
    {
        exit(1);
    }

    printBingoCardFile(PlayerBingoCard, file);

    while (!checkBingoRow(PlayerBingoCard) && !checkBingoCol(PlayerBingoCard) && !checkBingoDiag(PlayerBingoCard) && !checkBingoRowAndCol(PlayerBingoCard) && drawnCount < 75)
    {
        int num = pickNumber(drawnNumbers, &drawnCount);

        printf("Do you have it? (Y/N) ");
        scanf(" %c", &response);
        printf("\n");

        if (response != 'Y' && response != 'y')
        {
            printBingoCard(PlayerBingoCard);
        }
        else
        {
            if (!checkDrawnNumberBingoCard(PlayerBingoCard, num))
            {
                printf("That value is not on your BINGO card - are you trying to cheat??\n");
            }
            else
            {
                printBingoCard(PlayerBingoCard);
            }
        }
    }

    printBingoCardFile(PlayerBingoCard, file);

    // Write drawn numbers in rows of 10
    for (int i = 0; i < drawnCount; i++)
    {
        fprintf(file, "%2d\t", drawnNumbers[i]);
        if ((i + 1) % 10 == 0)
            fprintf(file, "\n");
    }
    if (drawnCount % 10 != 0)
        fprintf(file, "\n");

    fclose(file);
    return 0;
}
