#pragma once

#include "Lexer.hpp"
#include "Expression.hpp"

#include <vector>
#include <memory>

class Parser {
private:
    std::vector<Token> tokens;
    size_t index = 0;

    Token Peek() const;
    Token Consume();
    std::unique_ptr<Expression> ParseFactor();
    std::unique_ptr<Expression> ParseTerm();

public:
    Parser(std::vector<Token> t);
    std::unique_ptr<Expression> ParseExpression();
};