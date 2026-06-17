/// Compiler.c

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum
{
  TYPE_INT,
  TYPE_STRING,
  IDENTIFIER,
  ALLOCATOR,
  OP_PLUS,
  OP_MINUS,
  OP_MULT,
  OP_DIV,
  CF_EQL,
  CF_GREATER,
  CF_LESS,
  CF_GREATER_EQL,
  CF_LESS_EQL,
  CF_NOT_EQL,
  B_TRUE,
  B_FALSE,
  B_NONE,
  BO_NOT,
  BO_AND,
  BO_OR,
} TokenType;

typedef struct
{
  TokenType type;
  char lexem[64];
} Token;


// Scanner Helpers:
void addToken(Token *tokens, int *pos, TokenType type, const char *lexeme)
{
  tokens[*pos].type = type;
  strcpy(tokens[*pos].lexem, lexeme);
  (*pos)++;
}

void readWhile(const char **input, char *buffer, int (*condition)(int))
{
  int i = 0;

  while (**input && condition(**input))
  {
    buffer[i++] = **input;
    (*input)++;
  }

  buffer[i] = '\0';

}

void readString(const char **input, char *buffer)
{
  int i = 0;
  /*
  if (**input == '"')
  {
    buffer[i++] = *((*input)++);
  }
  */
  (*input)++;
  while (**input && **input != '"')
  {
    buffer[i++] = **input;
    (*input)++;
  }
  (*input)++;
  /*
  if (**input == '"')
  {
    buffer[i++] = *((*input)++);
  }
  */
  buffer[i] = '\0';
}


int isIdentifierChar(int c)
{
  return isalpha(c) || isdigit(c) || c == '_';
}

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
    if (isalpha(*input) || *input == '_')
    {
      char buffer[64];

      readWhile(&input, buffer, isIdentifierChar);
      addToken(tokens, &pos, IDENTIFIER, buffer);
    }
    else if (isdigit(*input))
    {
      char buffer[64];

      readWhile(&input, buffer, isdigit);
      addToken(tokens, &pos, TYPE_INT, buffer);
    }
    else switch (*input)
    {
      case '=':
        tokens[pos].type = ALLOCATOR;
        input++;
        pos++;
        break;

      case '"':
        char buffer[64];
        readString(&input, buffer);
        addToken(tokens, &pos, TYPE_STRING, buffer);
        break;

      case '+':
        tokens[pos].type = OP_PLUS;
        input++;
        pos++;
        break;

      case '-':
        tokens[pos].type = OP_MINUS;
        input++;
        pos++;
        break;

      case '*':
        tokens[pos].type = OP_MULT;
        input++;
        pos++;
        break;

      case '/':
        tokens[pos].type = OP_DIV;
        input++;
        pos++;
        break;

      default:
        input++;
        break;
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

// Helper
const char *tokenTypeToString(TokenType type)
{
  switch (type)
    {
    case TYPE_INT:        return "TYPE_INT";
    case TYPE_STRING:     return "TYPE_STRING";
    case IDENTIFIER: return "IDENTIFIER";
    case ALLOCATOR:  return "ALLOCATOR";
    case OP_PLUS:    return "OP_PLUS";
    case OP_MINUS:   return "OP_MINUS";
    case OP_MULT:    return "OP_MULT";
    case OP_DIV:     return "OP_DIV";
    default:         return "UNKNOWN";
    }
}

// Main

int main()
{

  char str[] = "Das = \"ist 43 + = ein / * - \" Text44 mit + = 32 * / und - 53 Zahlen.";

  int tokenCount;

  Token *scannedText = scanner(str, &tokenCount);

  for (int i = 0; i < tokenCount; i++)
  {
    printf("Type: %-10s | Lexme: %s\n",
           tokenTypeToString(scannedText[i].type),
           scannedText[i].lexem);
  }

  free(scannedText);

  return 0;
}
