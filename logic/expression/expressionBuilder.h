#ifndef EXPRESSIONBUILDER_H
#define EXPRESSIONBUILDER_H

#include <string>
#include <vector>
#include <memory>
#include "../tokens/tokens.h"



class ExpressionBuilder {
public:
    ExpressionBuilder() {};
    void addDigit(const std::string& digit);
    void addOperation(const std::string& operation);
    void addBrackets(const std::string& brackets);
    void addSqrt();
    void addReverse();
    void deleteLastElem();
    void clearLine();
    void saveCurrent();

    const std::vector<std::shared_ptr<Token>>& getExpression() const;
    std::string getCurrentInput() const;
    void setCurrentInput(const std::string& input);
    bool isEmpty() const;

private:
    std::vector<std::shared_ptr<Token>> expression;
    std::string currentInput;
};

#endif // EXPRESSIONBILDER_H
