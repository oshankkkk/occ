#include <stdio.h>
#include "model.h"

typedef struct {
	int id;
	TokenType tokentype;
	int linenum;
	int colnum;
}Token;

int lexer(FILE *fp){
	char buffer[2048];

	size_t readcount=fread(buffer, 1,sizeof(buffer)-1, fp);

	buffer[readcount]='\0';

	int pointer=0;

	if (readcount){
		while(pointer<readcount){
			char character=buffer[pointer]; 

			char next=buffer[pointer++]; 

			Token token={.id=pointer};
			if (character == '(') {
				token.tokentype = LEFT_PAREN;
			} else if (character == ')') {
				token.tokentype = RIGHT_PAREN;
			} else if (character == '{') {
				token.tokentype = LEFT_BRACE;
			} else if (character == '}') {
				token.tokentype = RIGHT_BRACE;
			} else if (character == '[') {
				token.tokentype = LEFT_BRACKET;
			} else if (character == ']') {
				token.tokentype = RIGHT_BRACKET;
			} else if (character == ',') {
				token.tokentype = COMMA;
			} else if (character == '.') {
				token.tokentype = DOT;
			} else if (character == ';') {
				token.tokentype = SEMICOLON;
			} else if (character == ':') {
				token.tokentype = COLON;
			} else if (character == '+') {
				if (next == '=') {
					token.tokentype = PLUS_ASSIGN;
				} else {
					token.tokentype = PLUS;
				}
			} else if (character == '-') {
				if (next == '=') {
					token.tokentype = MINUS_ASSIGN;
				} else {
					token.tokentype = MINUS;
				}
			} else if (character == '*') {
				if (next == '=') {
					token.tokentype = STAR_ASSIGN;
				} else {
					token.tokentype = STAR;
				}
			} else if (character == '/') {
				if (next == '=') {
					token.tokentype = SLASH_ASSIGN;
				} else {
					token.tokentype = SLASH;
				}
			} else if (character == '%') {
				token.tokentype = MOD;
			} else if (character == '=') {
				if (next == '=') {
					token.tokentype = EQUAL_EQUAL;
				} else {
					token.tokentype = ASSIGN;
				}
			} else if (character == '!') {
				if (next == '=') {
					token.tokentype = NOT_EQUAL;
				} else {
					token.tokentype = NOT;
				}
			} else if (character == '<') {
				if (next == '=') {
					token.tokentype = LESS_EQUAL;
				} else {
					token.tokentype = LESS;
				}
			} else if (character == '>') {
				if (next == '=') {
					token.tokentype = GREATER_EQUAL;
				} else {
					token.tokentype = GREATER;
				}
			} else if (character == '\'') {

				token.tokentype = SINGLE_QUOTES;
			} else if (character == '"') {
				token.tokentype = DOUBLE_QUOTES;
			} else if (character == '"') {
				token.tokentype = DOUBLE_QUOTES;
			} else {
				token.tokentype =IDENTIFIER;
			}
			pointer++;
		}
	}
	return 0;
}

/// auto, double, int, struct, break, else, long, switch, char, extern,
/// return, union, const, float, short, unsigned, continue, for, signed, void,
/// default, goto, sizeof, volatile, do, static, while.

// ignore whitespace and escape chars
//else if more than that, keep adding characters and comparing until a token is found, or a whitespace is met

