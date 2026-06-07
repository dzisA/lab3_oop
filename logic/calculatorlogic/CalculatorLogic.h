#ifndef CALCULATORLOGIC_H
#define CALCULATORLOGIC_H


#include <string>
#include "../expression/expressionBuilder.h"
#include "../algorithm/DijkstraAlgorithm.h"
#include "../calculation/calculation.h"

class CalculatorLogic {
public:
    CalculatorLogic() {}
    void appendDigit(const std::string& digit);
    void appendOperator(const std::string& op);
    void appendParenthesis(const std::string& paren);
    void applySqrt();
    void applyReciprocal();
    void calculate();
    void clear();
    void deleteLast();
    std::string getDisplayText() const;
    std::string formatDouble(double val) const;
    bool hasError() const;

private:
    ExpressionBuilder builder;
    DijkstraAlgorithm algorithm;
    Calculation calculation;
    std::string errorMessage;
};


#endif // CALCULATORLOGIC_H
