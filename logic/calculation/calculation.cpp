#include "calculation.h"


#include <cmath>
#include <stdexcept>


double Calculation::evaluate(const std::vector<std::shared_ptr<Token>>& PolishNotation) {
    while (!stack.empty())
        stack.pop();
    for (const auto& token : PolishNotation) {
        if (!token->isOperator()) {
            auto numToken = std::static_pointer_cast<NumberToken>(token);
            handleNumber(numToken);
        }
        else {
            auto opToken = std::static_pointer_cast<OperatorToken>(token);
            if (!opToken->isUnary() && !opToken->isParenthesis()) {
                auto binToken = std::static_pointer_cast<BinaryOperatorToken>(token);
                handleBinaryOperator(binToken);
            }
            else if (opToken->isUnary()) {
                auto unToken = std::static_pointer_cast<UnaryOperatorToken>(token);
                handleUnaryOperator(unToken);
            }
            else if (opToken->isParenthesis()) {
                throw std::runtime_error("Unexpected parenthesis in PolishNotation");
            }
        }
    }
    if (stack.size() != 1) {
        throw std::runtime_error("Invalid expression");
    }
    return stack.top();
}


void Calculation::handleNumber(std::shared_ptr<NumberToken> token) {
    double value = token->getNumberFromString();
    stack.push(value);
}

void Calculation::handleBinaryOperator(std::shared_ptr<BinaryOperatorToken> token) {
    if (stack.size() < 2) {
        throw std::runtime_error("Not enough operands");
    }
    double b = stack.top(); stack.pop();
    double a = stack.top(); stack.pop();
    std::string op = token->getValue();
    double result = 0;
    if (op == "+")
        result = add(a, b);
    else if (op == "-")
        result = subtract(a, b);
    else if (op == "*")
        result = multiply(a, b);
    else if (op == "/")
        result = divide(a, b);
    else {
        throw std::runtime_error("Unknown operator: " + op);
    }

    stack.push(result);
}

void Calculation::handleUnaryOperator(std::shared_ptr<UnaryOperatorToken> token) {
    if (stack.empty()) {
        throw std::runtime_error("Not enough operands");
    }
    double a = stack.top(); stack.pop();
    std::string op = token->getValue();
    double result = 0;
    if (op == "sqrt")
        result = squareRoot(a);
    else if (op == "1/x")
        result = reciprocal(a);
    else if (op == "-")
        result = -a;
    else {
        throw std::runtime_error("Unknown function: " + op);
    }

    stack.push(result);
}


double Calculation::add(double a, double b) const {
    return a + b;
}

double Calculation::subtract(double a, double b) const {
    return a - b;
}

double Calculation::multiply(double a, double b) const {
    return a * b;
}

double Calculation::divide(double a, double b) const {
    if (std::abs(b) < 1e-9) {
        throw std::runtime_error("Division by zero");
    }
    return a / b;
}

double Calculation::squareRoot(double a) const {
    if (a < 0) {
        throw std::runtime_error("Square root of negative number");
    }
    return std::sqrt(a);
}

double Calculation::reciprocal(double a) const {
    if (std::abs(a) < 1e-9) {
        throw std::runtime_error("Division by zero");
    }
    return 1.0 / a;
}
