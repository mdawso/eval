#pragma once

#include <memory>

enum class Operator {
    ADD, SUB, MUL, DIV
};

class Expression {
public:
    virtual ~Expression() = default; 
    virtual double Evaluate() const = 0;
};

class Number : public Expression {
private:
    double value;
public:
    Number(double val);
    double Evaluate() const override;
};

class Application : public Expression {
private:
    std::unique_ptr<Expression> lhs;
    std::unique_ptr<Expression> rhs;
    Operator op;

public:
    Application(std::unique_ptr<Expression> left, Operator operation, std::unique_ptr<Expression> right);
    double Evaluate() const override;
};