#include "CalculatorLogic.h"

void CalculatorLogic::appendDigit(const std::string& digit) {
    if (hasError())
        clear();
    builder.addDigit(digit);
}

void CalculatorLogic::appendOperator(const std::string& op) {
    if (hasError())
        clear();
    builder.addOperation(op);
}

void CalculatorLogic::appendParenthesis(const std::string& paren) {
    if (hasError())
        clear();
    builder.addBrackets(paren);
}

void CalculatorLogic::applySqrt() {
    bool checking = true;
    if (hasError())
        clear();
    builder.saveCurrent();

    if (builder.isEmpty())
        checking = false;
    if(checking == true) {
        try {
            auto PolishNotation = algorithm.Sequence(builder.getExpression());
            double currentValue = calculation.evaluate(PolishNotation);

            if (currentValue < 0) {
                throw std::runtime_error("Square  of negative number");
            }
            double result = std::sqrt(currentValue);

            clear();
            builder.setCurrentInput(formatDouble(result));

        } catch (const std::exception& e) {
            errorMessage = e.what();
        }
    }
}

void CalculatorLogic::applyReciprocal() {
    bool checking = true;
    if (hasError())
        clear();
    builder.saveCurrent();
    if (builder.isEmpty())
        checking = false;
    if(checking == true) {
        try {
            auto PolishNotation = algorithm.Sequence(builder.getExpression());
            double currentValue = calculation.evaluate(PolishNotation);
            if (std::abs(currentValue) < 1e-9) {
                throw std::runtime_error("Division by zero");
            }
            double result = 1.0 / currentValue;
            clear();
            builder.setCurrentInput(formatDouble(result));

        } catch (const std::exception& e) {
            errorMessage = e.what();
        }
    }
}

std::string CalculatorLogic::formatDouble(double val) const {
    std::string str = std::to_string(val);
    str.erase(str.find_last_not_of('0') + 1, std::string::npos);
    if (!str.empty() && str.back() == '.') {
        str.pop_back();
    }
    return str;
}

void CalculatorLogic::calculate() {
    bool checking = true;
    if(hasError()) {
        clear();
        checking = false;
    }
    if(checking == true) {
        builder.saveCurrent();
        if(builder.isEmpty())
            checking = false;
        if(checking == true) {
            try {
                auto polishNotation = algorithm.Sequence(builder.getExpression());
                double result = calculation.evaluate(polishNotation);
                clear();
                builder.setCurrentInput(std::to_string(result));
            }
            catch(const std::exception& e) {
                errorMessage = e.what();
            }
        }
    }
}

void CalculatorLogic::clear() {
    builder.clearLine();
    errorMessage.clear();
}

void CalculatorLogic::deleteLast() {
    bool checking = true;
    if(hasError()) {
        clear();
        checking = false;
    }
    if(checking == true) {
        if(!builder.getCurrentInput().empty() && builder.getExpression().empty())
            clear();
        else {
            builder.deleteLastElem();
        }
    }
}

std::string CalculatorLogic::getDisplayText() const {
    bool checking = true;
    std::string text;
    if (hasError()) {
        text =  "Error: " + errorMessage;
        checking = false;
    }
    if(checking == true) {
    for (const auto& token : builder.getExpression())
        text += token->getValue() + " ";
    }
    text += builder.getCurrentInput();
    if (text.empty() || text == " ") {
        text =  "0";
    }

    return text;
}

bool CalculatorLogic::hasError() const {
    return !errorMessage.empty();
}
