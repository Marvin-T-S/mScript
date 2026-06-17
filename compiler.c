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
  CF_GREATER,
  CF_LESS,
  B_TRUE,
  B_FALSE,
  B_NONE,
  BO_NOT,
  BO_AND,
  BO_OR,
} TokenType;

/*------------------------------------*/

// Helper Structs:
typedef struct
{
  const char *word;
  TokenType type;
} Keyword;

typedef struct
{
  TokenType type;
  char lexem[64];
} Token;


static const TokenType charTokenTable[256] = {
  ['='] = ALLOCATOR,
  ['+'] = OP_PLUS,
  ['-'] = OP_MINUS,
  ['*'] = OP_MULT,
  ['/'] = OP_DIV,
  ['<'] = CF_LESS,
  ['>'] = CF_GREATER,
};

static const Keyword keywordTokenTable[] = {
  {"true", B_TRUE},
  {"false", B_FALSE},
  {"none", B_NONE},
  {"and", BO_AND},
  {"or", BO_OR},
  {"not", BO_NOT},
};

#define KEYWORD_COUNT (sizeof(keywordTokenTable)/sizeof(keywordTokenTable[0]))

TokenType lookupKeyword(const char *word)
{
  for (size_t i = 0; i < KEYWORD_COUNT; i++)
  {
    if (strcmp(word, keywordTokenTable[i].word) == 0)
    {
      return keywordTokenTable[i].type;
    }
  }
  return IDENTIFIER;
}

/*------------------------------------*/

// Scanner Helpers:
void addToken(Token *tokens, int *pos, TokenType type, const char *lexeme)
{
  tokens[*pos].type = type;
  if (type == IDENTIFIER ||
      type == TYPE_STRING ||
      type == TYPE_INT)
  {
    strcpy(tokens[*pos].lexem, lexeme);
  } else
  {
    tokens[*pos].lexem[0] = '\0';
  }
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

/*------------------------------------*/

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
      TokenType type = lookupKeyword(buffer);
      addToken(tokens, &pos, type, buffer);
      continue;
    }
    if (isdigit(*input))
    {
      char buffer[64];

      readWhile(&input, buffer, isdigit);
      addToken(tokens, &pos, TYPE_INT, buffer);
      continue;
    }
    if (*input == '"')
    {
      char buffer[64];
      readString(&input, buffer);
      addToken(tokens, &pos, TYPE_STRING, buffer);
      continue;
    }
    else
    {

      TokenType type = charTokenTable[(unsigned char)*input];

      if (type)
      {
        tokens[pos].type = type;
        tokens[pos].lexem[0] = '\0';
        pos++;
      }

    }
    input++;
  }
  *count = pos;
  return tokens;
}

/*------------------------------------*/

// Parser (Syntax Analysis)

/*------------------------------------*/

// Semantic Analysis

/*------------------------------------*/

// IR Generation

/*------------------------------------*/

// Optimization

/*------------------------------------*/

// Code Generation

/*------------------------------------*/

// Machine Code / Executable

/*------------------------------------*/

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
    case CF_LESS:    return "CF_LESS";
    case CF_GREATER: return "CF_GREATER";
    case B_TRUE:     return "B_TRUE";
    case B_FALSE:    return "B_FALSE";
    case B_NONE:     return "B_NONE";
    case BO_AND:     return "BO_AND";
    case BO_OR:      return "BO_OR";
    case BO_NOT:     return "BO_NOT";
    default:         return "UNKNOWN";
    }
}

// Main

int main()
{

  char str[] = "Das and not or none true false = \"ist not 43 + = ein / > < * - \" Text44 mit + < > = 32 * / und - 53 Zahlen.";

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
