#ifndef CALCULATION_H
#define CALCULATION_H



#include <vector>
#include <memory>
#include <stack>
#include "../tokens/tokens.h"

class Calculation {
public:
    double evaluate(const std::vector<std::shared_ptr<Token>>& PolishNotation);

private:
    std::stack<double> stack;
    void handleNumber(std::shared_ptr<NumberToken> token);
    void handleBinaryOperator(std::shared_ptr<BinaryOperatorToken> token);
    void handleUnaryOperator(std::shared_ptr<UnaryOperatorToken> token);
    double add(double a, double b) const;
    double subtract(double a, double b) const;
    double multiply(double a, double b) const;
    double divide(double a, double b) const;
    double squareRoot(double a) const;
    double reciprocal(double a) const;
};

#endif // CALCULATION_H
