#include "expressionBuilder.h"
#include "../tokens/tokens.h"

void ExpressionBuilder::addDigit(const std::string& digit) {
    currentInput+=digit;
}

void ExpressionBuilder::addOperation(const std::string& operation) {
    bool isUnaryMinus = false;
    if (operation == "-") {
        if (expression.empty() && currentInput.empty()) {
            isUnaryMinus = true;
        }
        else if (!expression.empty()) {
            auto lastToken = expression.back();
            if (lastToken->isOperator() ||
                (lastToken->isParenthesis() &&
                 std::static_pointer_cast<ParenthesisToken>(lastToken)->isOpen())) {
                isUnaryMinus = true;
            }
        }
        else if (!currentInput.empty()) {
            isUnaryMinus = false;
        }
    }

    if (isUnaryMinus) {
        expression.push_back(std::make_shared<UnaryOperatorToken>("-"));
    } else {
        saveCurrent();
        int priority = 0;
        if (operation == "+" || operation == "-") priority = 1;
        else if (operation == "*" || operation == "/") priority = 2;
        expression.push_back(std::make_shared<BinaryOperatorToken>(operation, priority));
    }
}

void ExpressionBuilder::addBrackets(const std::string& brackets) {
    if (brackets == "(" && !currentInput.empty()) {
        saveCurrent();
        expression.push_back(std::make_shared<BinaryOperatorToken>("*", 2));
    }
    if (brackets == ")")
    saveCurrent();
    expression.push_back(std::make_shared<ParenthesisToken>(brackets));
}

void ExpressionBuilder::addSqrt() {
    saveCurrent();
    expression.push_back(std::make_shared<UnaryOperatorToken>("sqrt"));
}

void ExpressionBuilder::addReverse() {
    saveCurrent();
    expression.push_back(std::make_shared<UnaryOperatorToken>("1/x"));
}

void ExpressionBuilder::deleteLastElem() {
    if(!currentInput.empty()) {
        currentInput.pop_back();
    }
    else if(!expression.empty()) {
        expression.pop_back();
    }
}
void ExpressionBuilder::clearLine() {
    currentInput.clear();
    expression.clear();
}

void ExpressionBuilder::saveCurrent() {
    if (!currentInput.empty()) {
        expression.push_back(std::make_shared<NumberToken>(currentInput));
        currentInput.clear();
    }
}

const std::vector<std::shared_ptr<Token>>& ExpressionBuilder::getExpression() const {
    return expression;
}

std::string ExpressionBuilder::getCurrentInput() const {
    return currentInput;
}

void ExpressionBuilder::setCurrentInput(const std::string& input) {
    currentInput = input;
}

bool ExpressionBuilder::isEmpty() const {
    return expression.empty() && currentInput.empty();
}
