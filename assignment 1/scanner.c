/* Scanner
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 */

#include <stdio.h>
#include <stdlib.h>
#if defined(_WIN32) || defined(__MSDOS__)
#include <conio.h>
#endif
#include <ctype.h>
#include <string.h>
#include <limits.h>
#include "reader.h"
#include "charcode.h"
#include "token.h"
#include "error.h"

extern int lineNo;
extern int colNo;
extern int currentChar;

extern CharCode charCodes[];
int state;
int ln, cn;
char str[MAX_IDENT_LEN + 1];
char c;

/***************************************************************/
Token* getToken(void) 
{
  Token *token;
  switch (state)
  {
  case 0:
    if (currentChar == EOF) {
      state = 1;
    } else {
      switch (charCodes[currentChar]) 
      {
        case CHAR_SPACE: 
          state = 2;
          break;
        case CHAR_LETTER: 
          ln = lineNo;
          cn = colNo;
          state = 3;
          break;
        case CHAR_DIGIT: 
          ln = lineNo;
          cn = colNo;
          state = 7; 
          break;
        case CHAR_PLUS:
          ln = lineNo;
          cn = colNo;
          state = 9;
          break;
        case CHAR_MINUS:
          ln = lineNo;
          cn = colNo;
          state = 10;
          break;
        case CHAR_TIMES:
          ln = lineNo;
          cn = colNo;
          state = 11;
          break;
        case CHAR_SLASH:
          ln = lineNo;
          cn = colNo;
          state = 12;
          break;
        case CHAR_LT:
          ln = lineNo;
          cn = colNo;
          state = 13;
          break;
        case CHAR_GT:
          ln = lineNo;
          cn = colNo;
          state = 16; 
          break;
        case CHAR_EQ:
          ln = lineNo;
          cn = colNo;
          state = 19; 
          break;
        case CHAR_EXCLAMATION:
          ln = lineNo;
          cn = colNo;
          state = 20;
          break;
        case CHAR_COMMA:
          ln = lineNo;
          cn = colNo;
          state = 23; 
          break;
        case CHAR_PERIOD:
          ln = lineNo;
          cn = colNo;
          state = 24; 
          break;
        case CHAR_SEMICOLON:
          ln = lineNo;
          cn = colNo;
          state = 27;
          break;
        case CHAR_COLON:
          ln = lineNo;
          cn = colNo;
          state = 28;
          break;
        case CHAR_SINGLEQUOTE: 
          ln = lineNo;
          cn = colNo;
          state = 31;
          break;
        case CHAR_LPAR:
          ln = lineNo;
          cn = colNo;
          state = 35;
          break;
        case CHAR_RPAR:
          ln = lineNo;
          cn = colNo;
          state = 42;
          break;
        default: 
          ln = lineNo;
          cn = colNo;
          state = 43;
          break;
      }
    }
    return getToken();

  case 1:
    return makeToken(TK_EOF, lineNo, colNo);

  case 2:
    while (currentChar != EOF && charCodes[currentChar] == CHAR_SPACE) {
      readChar();
    }
    state = 0;
    return getToken();

  case 3: {
    int idx = 0;
    while (currentChar != EOF && 
           (charCodes[currentChar] == CHAR_LETTER || charCodes[currentChar] == CHAR_DIGIT)) {
      if (idx < MAX_IDENT_LEN) {
        str[idx++] = currentChar;
      } else {
        idx++;
      }
      readChar();
    }
    if (idx > MAX_IDENT_LEN) {
      error(ERR_IDENTTOOLONG, ln, cn);
      str[MAX_IDENT_LEN] = '\0';
    } else {
      str[idx] = '\0';
    }
    state = 4;
    return getToken();
  }

  case 4: {
    TokenType type = checkKeyword(str);
    if (type == TK_NONE) {
      state = 5;
    } else {
      state = 6;
    }
    return getToken();
  }

  case 5: {
    token = makeToken(TK_IDENT, ln, cn);
    strcpy(token->string, str);
    state = 0;
    return token;
  }

  case 6: {
    token = makeToken(checkKeyword(str), ln, cn);
    state = 0;
    return token;
  }

  case 7: {
    int idx = 0;
    char numStr[100];
    while (currentChar != EOF && charCodes[currentChar] == CHAR_DIGIT) {
      if (idx < 90) {
        numStr[idx++] = currentChar;
      }
      readChar();
    }
    numStr[idx] = '\0';

    int start = 0;
    while (numStr[start] == '0' && start < idx - 1) {
      start++;
    }
    char *sigDigits = numStr + start;
    int sigLen = strlen(sigDigits);

    char maxIntStr[20];
    sprintf(maxIntStr, "%d", INT_MAX);
    int maxLen = strlen(maxIntStr);

    int isTooLong = 0;
    if (sigLen > maxLen) {
      isTooLong = 1;
    } else if (sigLen == maxLen) {
      if (strcmp(sigDigits, maxIntStr) > 0) {
        isTooLong = 1;
      }
    }

    if (isTooLong) {
      error(ERR_NUMBERTOOLONG, ln, cn);
    }

    token = makeToken(TK_NUMBER, ln, cn);
    strncpy(token->string, numStr, MAX_IDENT_LEN);
    token->string[MAX_IDENT_LEN] = '\0';
    token->value = atoi(numStr);
    state = 0;
    return token;
  }

  case 9:
    readChar();
    state = 0;
    return makeToken(SB_PLUS, ln, cn);

  case 10:
    readChar();
    state = 0;
    return makeToken(SB_MINUS, ln, cn);

  case 11:
    readChar();
    state = 0;
    return makeToken(SB_TIMES, ln, cn);

  case 12:
    readChar();
    state = 0;
    return makeToken(SB_SLASH, ln, cn);

  case 13:
    readChar();
    if (currentChar != EOF && charCodes[currentChar] == CHAR_EQ) {
      state = 14;
    } else {
      state = 15;
    }
    return getToken();

  case 14:
    readChar();
    state = 0;
    return makeToken(SB_LE, ln, cn);

  case 15:
    state = 0;
    return makeToken(SB_LT, ln, cn);

  case 16:
    readChar();
    if (currentChar != EOF && charCodes[currentChar] == CHAR_EQ) {
      state = 17;
    } else {
      state = 18;
    }
    return getToken();

  case 17:
    readChar();
    state = 0;
    return makeToken(SB_GE, ln, cn);

  case 18:
    state = 0;
    return makeToken(SB_GT, ln, cn);

  case 19:
    readChar();
    state = 0;
    return makeToken(SB_EQ, ln, cn);

  case 20:
    readChar();
    if (currentChar != EOF && charCodes[currentChar] == CHAR_EQ) {
      state = 21;
    } else {
      state = 22;
    }
    return getToken();

  case 21:
    readChar();
    state = 0;
    return makeToken(SB_NEQ, ln, cn);

  case 22:
    token = makeToken(TK_NONE, ln, cn);
    error(ERR_INVALIDSYMBOL, ln, cn);
    state = 0;
    return token;

  case 23:
    readChar();
    state = 0;
    return makeToken(SB_COMMA, ln, cn);

  case 24:
    readChar();
    if (currentChar != EOF && charCodes[currentChar] == CHAR_RPAR) {
      state = 25;
    } else {
      state = 26;
    }
    return getToken();

  case 25:
    readChar();
    state = 0;
    return makeToken(SB_RSEL, ln, cn);

  case 26:
    state = 0;
    return makeToken(SB_PERIOD, ln, cn);

  case 27:
    readChar();
    state = 0;
    return makeToken(SB_SEMICOLON, ln, cn);

  case 28:
    readChar();
    if (currentChar != EOF && charCodes[currentChar] == CHAR_EQ) {
      state = 29;
    } else {
      state = 30;
    }
    return getToken();

  case 29:
    readChar();
    state = 0;
    return makeToken(SB_ASSIGN, ln, cn);

  case 30:
    state = 0;
    return makeToken(SB_COLON, ln, cn);

  case 31:
    readChar();
    if (currentChar == EOF) {
      state = 34;
    } else if (isprint(currentChar)) {
      state = 32;
    } else {
      state = 34;
    }
    return getToken();

  case 32:
    c = currentChar;
    readChar();
    if (currentChar != EOF && charCodes[currentChar] == CHAR_SINGLEQUOTE) {
      state = 33;
    } else {
      state = 34;
    }
    return getToken();

  case 33:
    token = makeToken(TK_CHAR, ln, cn);
    token->string[0] = c;
    token->string[1] = '\0';
    readChar();
    state = 0;
    return token;

  case 34:
    error(ERR_INVALIDCHARCONSTANT, ln, cn);
    if (currentChar != EOF && charCodes[currentChar] == CHAR_SINGLEQUOTE) {
      readChar();
    }
    state = 0;
    return makeToken(TK_NONE, ln, cn);

  case 35:
    readChar();
    if (currentChar == EOF) {
      state = 41;
    } else {
      switch (charCodes[currentChar]) {
      case CHAR_PERIOD:
        state = 36;
        break;
      case CHAR_TIMES:
        state = 37;
        break;
      default:
        state = 41;
        break;
      }
    }
    return getToken();

  case 36:
    readChar();
    state = 0;
    return makeToken(SB_LSEL, ln, cn);

  case 37:
    readChar();
    state = 38;
    return getToken();

  case 38:
    while (currentChar != EOF && charCodes[currentChar] != CHAR_TIMES) {
      readChar();
    }
    if (currentChar == EOF) {
      state = 40;
    } else {
      state = 39;
    }
    return getToken();

  case 39:
    readChar();
    if (currentChar == EOF) {
      state = 40;
    } else if (charCodes[currentChar] == CHAR_RPAR) {
      readChar();
      state = 0;
      return getToken();
    } else if (charCodes[currentChar] == CHAR_TIMES) {
      state = 39;
      return getToken();
    } else {
      state = 38;
      return getToken();
    }

  case 40:
    error(ERR_ENDOFCOMMENT, lineNo, colNo);
    state = 0;
    return makeToken(TK_NONE, lineNo, colNo);

  case 41:
    state = 0;
    return makeToken(SB_LPAR, ln, cn);

  case 42:
    readChar();
    state = 0;
    return makeToken(SB_RPAR, ln, cn);

  case 43:
    token = makeToken(TK_NONE, ln, cn);
    error(ERR_INVALIDSYMBOL, ln, cn);
    readChar();
    state = 0;
    return token;
  }
  return NULL;
}

/******************************************************************/

void printToken(Token *token) {

  printf("%d-%d:", token->lineNo, token->colNo);

  switch (token->tokenType) {
  case TK_NONE: printf("TK_NONE\n"); break;
  case TK_IDENT: printf("TK_IDENT(%s)\n", token->string); break;
  case TK_NUMBER: printf("TK_NUMBER(%s)\n", token->string); break;
  case TK_CHAR: printf("TK_CHAR(\'%s\')\n", token->string); break;
  case TK_EOF: printf("TK_EOF\n"); break;

  case KW_PROGRAM: printf("KW_PROGRAM\n"); break;
  case KW_CONST: printf("KW_CONST\n"); break;
  case KW_TYPE: printf("KW_TYPE\n"); break;
  case KW_VAR: printf("KW_VAR\n"); break;
  case KW_INTEGER: printf("KW_INTEGER\n"); break;
  case KW_CHAR: printf("KW_CHAR\n"); break;
  case KW_ARRAY: printf("KW_ARRAY\n"); break;
  case KW_OF: printf("KW_OF\n"); break;
  case KW_FUNCTION: printf("KW_FUNCTION\n"); break;
  case KW_PROCEDURE: printf("KW_PROCEDURE\n"); break;
  case KW_BEGIN: printf("KW_BEGIN\n"); break;
  case KW_END: printf("KW_END\n"); break;
  case KW_CALL: printf("KW_CALL\n"); break;
  case KW_IF: printf("KW_IF\n"); break;
  case KW_THEN: printf("KW_THEN\n"); break;
  case KW_ELSE: printf("KW_ELSE\n"); break;
  case KW_WHILE: printf("KW_WHILE\n"); break;
  case KW_DO: printf("KW_DO\n"); break;
  case KW_FOR: printf("KW_FOR\n"); break;
  case KW_TO: printf("KW_TO\n"); break;

  case SB_SEMICOLON: printf("SB_SEMICOLON\n"); break;
  case SB_COLON: printf("SB_COLON\n"); break;
  case SB_PERIOD: printf("SB_PERIOD\n"); break;
  case SB_COMMA: printf("SB_COMMA\n"); break;
  case SB_ASSIGN: printf("SB_ASSIGN\n"); break;
  case SB_EQ: printf("SB_EQ\n"); break;
  case SB_NEQ: printf("SB_NEQ\n"); break;
  case SB_LT: printf("SB_LT\n"); break;
  case SB_LE: printf("SB_LE\n"); break;
  case SB_GT: printf("SB_GT\n"); break;
  case SB_GE: printf("SB_GE\n"); break;
  case SB_PLUS: printf("SB_PLUS\n"); break;
  case SB_MINUS: printf("SB_MINUS\n"); break;
  case SB_TIMES: printf("SB_TIMES\n"); break;
  case SB_SLASH: printf("SB_SLASH\n"); break;
  case SB_LPAR: printf("SB_LPAR\n"); break;
  case SB_RPAR: printf("SB_RPAR\n"); break;
  case SB_LSEL: printf("SB_LSEL\n"); break;
  case SB_RSEL: printf("SB_RSEL\n"); break;
  }
}

int scan(char *fileName) {
  Token *token;

  if (openInputStream(fileName) == IO_ERROR)
    return IO_ERROR;

  state = 0;
  token = getToken();
  while (token->tokenType != TK_EOF) {
    printToken(token);
    free(token);
    state = 0;
    token = getToken();
  }

  free(token);
  closeInputStream();
  return IO_SUCCESS;
}

/******************************************************************/

int main(int argc, char *argv[]) {
  if (argc <= 1) {
    printf("scanner: no input file.\n");
    return -1;
  }

  if (scan(argv[1]) == IO_ERROR) {
    printf("Can\'t read input file!\n");
    return -1;
  }

  return 0;
}
