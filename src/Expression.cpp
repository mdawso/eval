#include "Expression.hpp"

#include <cmath>
#include <stdexcept>

Number::Number(double val) : value(val) {}

double Number::Evaluate() const {
    return value;
}

Application::Application(std::unique_ptr<Expression> left, Operator operation, std::unique_ptr<Expression> right)
    : lhs(std::move(left)), op(operation), rhs(std::move(right)) {}

double Application::Evaluate() const {
    double left_val = lhs->Evaluate();
    double right_val = rhs->Evaluate();

    switch (op) {
        case Operator::ADD: return left_val + right_val;
        case Operator::SUB: return left_val - right_val;
        case Operator::MUL: return left_val * right_val;
        case Operator::DIV: 
            if (std::abs(right_val) < 1e-9) { 
                throw std::runtime_error("Division by zero.");
            }
            return left_val / right_val;
    }
    return 0.0;
}