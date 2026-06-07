#ifndef DIJKSTRAALGORITHM_H
#define DIJKSTRAALGORITHM_H


#include <vector>
#include <memory>
#include "../tokens/tokens.h"

class DijkstraAlgorithm {
public:
    std::vector<std::shared_ptr<Token>> Sequence(const std::vector<std::shared_ptr<Token>>& sequence);
};

#endif // DIJKSTRAALGORITHM_H
