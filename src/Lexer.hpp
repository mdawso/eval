#pragma once

#include <string>
#include <vector>

enum class TokenType { NUMBER, PLUS, MINUS, MUL, DIV, LPAREN, RPAREN, END };

struct Token {
    TokenType type;
    double value = 0.0;
};

std::vector<Token> Tokenise(const std::string& input);