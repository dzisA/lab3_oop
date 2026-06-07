#include "tokens.h"

std::string Token::getValue() const {
    return value;
}

bool Token::isParenthesis() const {
    return false;
}
bool NumberToken::isOperator() const  {
    return false;
}

double NumberToken::getNumberFromString() const {
    return std::stod(value);
}

bool OperatorToken::isOperator() const  {
    return true;
}

int OperatorToken::getPriority() const {
    return priority;
}

bool OperatorToken::isParenthesis() const {
    return false;
}

bool OperatorToken::isUnary() const {
    return false;
}

bool UnaryOperatorToken::isUnary() const {
    return true;
}

bool ParenthesisToken::isParenthesis() const  {
    return true;
}

bool ParenthesisToken::isOpen()  const {
    return value == "(";
}


