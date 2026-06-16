#include "Lexer.hpp"

#include <cctype>
#include <stdexcept>

std::vector<Token> Tokenise(const std::string& input) {
    std::vector<Token> tokens;
    size_t i = 0;
    
    while (i < input.length()) {
        if (std::isspace(input[i])) {
            i++;
            continue;
        }
        
        if (std::isdigit(input[i]) || input[i] == '.') {
            size_t next_idx;
            try {
                double val = std::stod(input.substr(i), &next_idx);
                tokens.push_back({TokenType::NUMBER, val});
                i += next_idx;
                continue;
            } catch (const std::invalid_argument&) {
                throw std::runtime_error("Invalid numeric literal.");
            }
        }
        
        switch (input[i]) {
            case '+': tokens.push_back({TokenType::PLUS}); break;
            case '-': tokens.push_back({TokenType::MINUS}); break;
            case '*': tokens.push_back({TokenType::MUL}); break;
            case '/': tokens.push_back({TokenType::DIV}); break;
            case '(': tokens.push_back({TokenType::LPAREN}); break;
            case ')': tokens.push_back({TokenType::RPAREN}); break;
            default: throw std::runtime_error("Unknown character");
        }
        i++;
    }
    tokens.push_back({TokenType::END});
    return tokens;
}