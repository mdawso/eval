#include "Parser.hpp"

#include <stdexcept>

Parser::Parser(std::vector<Token> t) : tokens(std::move(t)) {}

Token Parser::Peek() const { 
    return tokens[index]; 
}

Token Parser::Consume() { 
    return tokens[index++]; 
}

std::unique_ptr<Expression> Parser::ParseFactor() {
    Token current = Peek();
    
    if (current.type == TokenType::NUMBER) {
        Consume();
        return std::make_unique<Number>(current.value);
    } 
    else if (current.type == TokenType::LPAREN) {
        Consume();
        auto expr = ParseExpression();
        if (Peek().type != TokenType::RPAREN) {
            throw std::runtime_error("Missing ')'");
        }
        Consume();
        return expr;
    }
    
    throw std::runtime_error("Invalid token");
}

std::unique_ptr<Expression> Parser::ParseTerm() {
    auto expr = ParseFactor();
    
    while (Peek().type == TokenType::MUL || Peek().type == TokenType::DIV) {
        Token op_token = Consume();
        Operator op = (op_token.type == TokenType::MUL) ? Operator::MUL : Operator::DIV;
        auto right = ParseFactor();
        expr = std::make_unique<Application>(std::move(expr), op, std::move(right));
    }
    return expr;
}

std::unique_ptr<Expression> Parser::ParseExpression() {
    auto expr = ParseTerm();
    
    while (Peek().type == TokenType::PLUS || Peek().type == TokenType::MINUS) {
        Token op_token = Consume();
        Operator op = (op_token.type == TokenType::PLUS) ? Operator::ADD : Operator::SUB;
        auto right = ParseTerm();
        expr = std::make_unique<Application>(std::move(expr), op, std::move(right));
    }
    return expr;
}