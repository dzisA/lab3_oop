#ifndef TOKENS_H
#define TOKENS_H

#include <string>

class Token {
public:
    Token(const std::string& v): value(v) {}
    std::string getValue() const;
    virtual bool isOperator() const = 0;
    virtual bool isParenthesis() const;
    virtual ~Token() = default;
protected:
    std::string value;
};

class NumberToken : public Token {
public:
    NumberToken(const std::string& value) : Token(value) {}
    bool isOperator() const override;
    double getNumberFromString() const;
};

class OperatorToken : public Token {
protected:
    int priority;
public:
    OperatorToken(const std::string& v, int prior): Token(v), priority(prior) {}

    bool isOperator() const override;
    int getPriority() const;
    virtual bool isParenthesis() const override;
    virtual bool isUnary() const;
};

class BinaryOperatorToken : public OperatorToken {
public:
    BinaryOperatorToken(const std::string& v, int prior): OperatorToken(v, prior) {}

};

class UnaryOperatorToken : public OperatorToken {
public:
    UnaryOperatorToken(const std::string& value): OperatorToken(value, 4) {}
    bool isUnary() const override;
};

class ParenthesisToken : public OperatorToken {
public:
    ParenthesisToken(const std::string& value): OperatorToken(value, 0) {}
    bool isParenthesis() const override;
    bool isOpen() const;
};
#endif // TOKENS_H
