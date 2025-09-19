#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
void readWordPuzzle(const int Size, char puzzle[][Size]);

char* readWord(int* wordSize);
//

void printWordPuzzle(const int Size, char puzzle[][Size]);
//

void printWord(char* word, const int wordSize);
//

void search(const int Size, char puzzle[][Size], const int wordSize,
            char* word);

bool inBounds(int row, int col, const int Size);
void printoutput(int dir, char* word, const int wordSize, int row, int col);

int main(void) {
  const int Size = 20;
  char puzzle[Size][Size];
  readWordPuzzle(Size, puzzle);
  int wordSize = 0;
  char* word = readWord(&wordSize);
  printWordPuzzle(Size, puzzle);
  printf("The word you are looking for is\n");
  printWord(word, wordSize);
  printf("\n");
  printf("Do you want to search? (Y or N)\n");
  char isSearch;
  scanf(" %c", &isSearch);
  if (isSearch == 'Y' || isSearch == 'y') {
    search(Size, puzzle, wordSize, word);
  }
  free(word);
  return 0;
}
void search(const int Size, char puzzle[][Size], const int wordSize,
            char* word) {
  // Check north east sotuh west and all that
  for (int i = 0; i < Size; i++) {
    for (int j = 0; j < Size; j++) {
      // Check in all directions for the word
      if (puzzle[i][j] == word[0]) {
        for (int d = 0; d < 8; d++) {
          // printf("WE ARE INT %d: %d, %d\n", i*j, i, j);
          int count = 1;
          if (d == 0) {
            int nw = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row - 1][col - 1] == word[count]) {
                nw++;
                count++;
              }
              row--;
              col--;
            }
            if (nw == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }
          } else if (d == 1) {
            int n = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row - 1][col] == word[count]) {
                n++;
                count++;
              }
              row--;
            }
            if (n == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }

          } else if (d == 2) {
            int ne = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row - 1][col + 1] == word[count]) {
                ne++;
                count++;
              }
              row--;
              col++;
            }
            if (ne == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }

          } else if (d == 3) {
            int e = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row][col + 1] == word[count]) {
                e++;
                count++;
              }
              col++;
            }
            if (e == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }

          } else if (d == 4) {
            int se = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row + 1][col + 1] == word[count]) {
                se++;
                count++;
              }
              row--;
              col++;
            }
            if (se == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }

          } else if (d == 5) {
            int s = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row + 1][col] == word[count]) {
                s++;
                count++;
              }
              row++;
            }
            if (s == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }

          } else if (d == 6) {
            int sw = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row + 1][col - 1] == word[count]) {
                sw++;
                count++;
              }
              row++;
              col--;
            }
            if (sw == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }

          } else if (d == 7) {
            int w = 1;
            int row = i;
            int col = j;
            for (int x = 0; x < wordSize; x++) {
              if (inBounds(row, col, Size) &&
                  puzzle[row][col - 1] == word[count]) {
                w++;
                count++;
              }
              col--;
            }
            if (w == wordSize) {
              printoutput(d, word, wordSize, i, j);
              return;
            }
          }
        }
      }
    }
  }
  for (int x = 0; x < wordSize; x++) {
    printf("%c", word[x]);
  }
  printf(" cannot be found!");
}

void printoutput(int dir, char* word, const int wordSize, int row, int col) {
  if (dir == 0) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the north-west direction.",
           row + 1, col + 1);  // change to 1 index (from array index to actual
                               // number of array)
  }
  if (dir == 1) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the north direction.",
           row + 1, col + 1);
  }
  if (dir == 2) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the north-east direction.",
           row + 1, col + 1);
  }
  if (dir == 3) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the east direction.",
           row + 1, col + 1);
  }
  if (dir == 4) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the south-east direction.",
           row + 1, col + 1);
  }
  if (dir == 5) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the south direction.",
           row + 1, col + 1);
  }
  if (dir == 6) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the south-west direction.",
           row + 1, col + 1);
  }
  if (dir == 7) {  // north west
    for (int x = 0; x < wordSize; x++) {
      printf("%c", word[x]);
    }
    printf(" can be found at row, col = (%d, %d) in the west direction.",
           row + 1, col + 1);
  }
}

char* readWord(int* wordSize) {
  printf("How many characters are there in the word?\n");
  scanf("%d", wordSize);

  char* word = (char*)malloc((*wordSize) * sizeof(char));

  printf("What is the word that you are looking for?\n");
  scanf("%s", word);

  return word;
}
void readWordPuzzle(const int Size, char puzzle[][Size]) {
  printf("Please enter the word puzzle:\n");
  for (int i = 0; i < Size; i++) {
    for (int j = 0; j < Size; j++) {
      scanf("%c ", &puzzle[i][j]);
    }
  }
}
bool inBounds(int row, int col, const int Size) {
  return (row < Size && row >= 0 && col < Size && col >= 0);
}
void printWordPuzzle(const int Size, char puzzle[][Size]) {
  printf("The word puzzle entered is\n");
  for (int i = 0; i < Size; i++) {
    for (int j = 0; j < Size; j++) {
      printf("%c ", puzzle[i][j]);
    }
    printf("\n");
  }
}
void printWord(char* word, const int wordSize) {
  for (int i = 0; i < wordSize; i++) {
    printf("%c", word[i]);
  }
}
