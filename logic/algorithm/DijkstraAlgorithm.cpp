#include "DijkstraAlgorithm.h"
#include <stack>

std::vector<std::shared_ptr<Token>> DijkstraAlgorithm::Sequence(const std::vector<std::shared_ptr<Token>>& sequence) {
    std::vector<std::shared_ptr<Token>> result;
    std::stack<std::shared_ptr<OperatorToken>> stack;
    for(const auto& token: sequence) {
        if(!token->isOperator())
            result.push_back(token);
        else {
            auto Token = std::static_pointer_cast<OperatorToken>(token);
            if(Token->isUnary())
                stack.push(Token);
            else if(Token->isParenthesis() && std::static_pointer_cast<ParenthesisToken>(Token)->isOpen())
                stack.push(Token);
            else if(Token->isParenthesis() && !std::static_pointer_cast<ParenthesisToken>(Token)->isOpen()) {
                while(!stack.empty() && !stack.top()->isParenthesis()) {
                    result.push_back(stack.top());
                    stack.pop();
                }
                if(!stack.empty() && stack.top()->isParenthesis())
                    stack.pop();
                else
                    throw std::runtime_error("Incorrect parentheses");
            }
            else {
                int priority = Token->getPriority();
                while (!stack.empty() && !stack.top()->isParenthesis() &&  stack.top()->getPriority() >= priority) {
                    result.push_back(stack.top());
                    stack.pop();
                }
                stack.push(Token);
            }
        }
    }
    while (!stack.empty()) {
        if (stack.top()->isParenthesis())
            throw std::runtime_error("Incorrect parentheses");
        result.push_back(stack.top());
        stack.pop();
    }
    return result;
}

