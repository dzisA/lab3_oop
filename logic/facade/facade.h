#ifndef FACADE_H
#define FACADE_H


#include <string>
#include <map>
#include <memory>
#include "../calculatorlogic/CalculatorLogic.h"
#include "../command/command.h"

class Facade {
public:
    Facade() {
        setupCommands();
    };
    void pressButton(const std::string& button);
    std::string getDisplay() const;

private:
    CalculatorLogic logic;
    std::map<std::string, std::unique_ptr<Command>> commands;
    void setupCommands();
};


#endif // FACADE_H
