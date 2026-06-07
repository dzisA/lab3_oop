#include "facade.h"

void Facade::setupCommands() {
    commands["0"] = std::make_unique<DigitCommand>(logic, "0");
    commands["1"] = std::make_unique<DigitCommand>(logic, "1");
    commands["2"] = std::make_unique<DigitCommand>(logic, "2");
    commands["3"] = std::make_unique<DigitCommand>(logic, "3");
    commands["4"] = std::make_unique<DigitCommand>(logic, "4");
    commands["5"] = std::make_unique<DigitCommand>(logic, "5");
    commands["6"] = std::make_unique<DigitCommand>(logic, "6");
    commands["7"] = std::make_unique<DigitCommand>(logic, "7");
    commands["8"] = std::make_unique<DigitCommand>(logic, "8");
    commands["9"] = std::make_unique<DigitCommand>(logic, "9");
    commands["."] = std::make_unique<DigitCommand>(logic, ".");
    commands["00"] = std::make_unique<DigitCommand>(logic, "00");

    commands["+"] = std::make_unique<OperatorCommand>(logic, "+");
    commands["-"] = std::make_unique<OperatorCommand>(logic, "-");
    commands["*"] = std::make_unique<OperatorCommand>(logic, "*");
    commands["/"] = std::make_unique<OperatorCommand>(logic, "/");

    commands["("] = std::make_unique<ParenthesisCommand>(logic, "(");
    commands[")"] = std::make_unique<ParenthesisCommand>(logic, ")");

    commands["sqrt"] = std::make_unique<SqrtCommand>(logic);
    commands["1/x"] = std::make_unique<ReciprocalCommand>(logic);

    commands["="] = std::make_unique<CalculateCommand>(logic);
    commands["C"] = std::make_unique<ClearCommand>(logic);
    commands["Del"] = std::make_unique<DeleteCommand>(logic);
}

void Facade::pressButton(const std::string& button) {
    auto iterator = commands.find(button);
    if (iterator != commands.end())
        iterator->second->execute();
}

std::string Facade::getDisplay() const {
    return logic.getDisplayText();
}
