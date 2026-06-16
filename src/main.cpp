#include "Lexer.hpp"
#include "Parser.hpp"
#include "Expression.hpp"

#include <iostream>
#include <string>

static double EvaluateString(const std::string& input) {
    std::vector<Token> tokens = Tokenise(input);
    Parser parser(tokens);
    std::unique_ptr<Expression> ast = parser.ParseExpression();
    return ast->Evaluate();
}

int main() {
    while (true) {
        std::string input{};
        std::cout << "> ";
        if (!std::getline(std::cin, input)) break;
        if (input.empty()) continue;
        
        try {
            auto result = EvaluateString(input);
            std::cout << "=> " << result << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    return 0;
}