#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include "../calculatorlogic/CalculatorLogic.h"

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
};

class DigitCommand : public Command {
public:
    DigitCommand(CalculatorLogic& log, const std::string& d):logic(log), digit(d) {}

    void execute() override {
        logic.appendDigit(digit);
    }
private:
    CalculatorLogic& logic;
    std::string digit;
};

class OperatorCommand : public Command {
public:
    OperatorCommand(CalculatorLogic& log, const std::string& o):logic(log), op(o) {}

    void execute() override {
        logic.appendOperator(op);
    }
private:
    CalculatorLogic& logic;
    std::string op;
};

class ParenthesisCommand : public Command {
public:
    ParenthesisCommand(CalculatorLogic& log, const std::string& p):logic(log), paren(p) {}

    void execute() override {
        logic.appendParenthesis(paren);
    }
private:
    CalculatorLogic& logic;
    std::string paren;
};

class SqrtCommand : public Command {
public:
    SqrtCommand(CalculatorLogic& log): logic(log) {}

    void execute() override {
        logic.applySqrt();
    }
private:
    CalculatorLogic& logic;
};

class ReciprocalCommand : public Command {
public:
    ReciprocalCommand(CalculatorLogic& log): logic(log) {}

    void execute() override {
        logic.applyReciprocal();
    }
private:
    CalculatorLogic& logic;
};

class CalculateCommand : public Command {
public:
    CalculateCommand(CalculatorLogic& log): logic(log) {}

    void execute() override {
        logic.calculate();
    }
private:
    CalculatorLogic& logic;
};

class ClearCommand : public Command {
public:
    ClearCommand(CalculatorLogic& log): logic(log) {}

    void execute() override {
        logic.clear();
    }
private:
    CalculatorLogic& logic;
};

class DeleteCommand : public Command {
public:
    DeleteCommand(CalculatorLogic& log): logic(log) {}

    void execute() override {
        logic.deleteLast();
    }
private:
    CalculatorLogic& logic;
};


#endif // COMMAND_H
