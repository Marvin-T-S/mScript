/// Compiler.c

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum {INT, STRING, COMMENT} TokenType;

typedef struct
{
  TokenType type;
  int value;
} Token;


// Scanner (Lexical Analysis)
Token *scanner(const char *input, int *count)
{

  Token *tokens = malloc(256 * sizeof(Token));
  if (tokens == NULL)
  {
    exit(EXIT_FAILURE);
  }
  int pos = 0;

  while(*input)
  {
    if (isdigit(*input))
    {
      tokens[pos].type = INT;
      tokens[pos].value = atoi(input);

      while (isdigit(*input))
      {
        input++;
      }
      pos++;
    }
    else
    {
      input++;
    }
  }

  *count = pos;
  return tokens;
}

// Parser (Syntax Analysis)


// Semantic Analysis


// IR Generation


// Optimization


// Code Generation


// Machine Code / Executable


//====================================//

// Main

int main()
{

  char str[] = "Das ist ein Text mit 32 und 53 Zahlen.";

  int tokenCount;

  Token *scannedText = scanner(str, &tokenCount);

  for (int i = 0; i < tokenCount; i++)
    {
      printf("INT: %d\n", scannedText[i].value);
    }

  free(scannedText);

  return 0;
}


