#ifndef WORK01_H
#define WORK01_H

#include "../../../core/App.h"
#include "Sun.h"
#include "Fence.h"
#include "House.h"
#include "Tree.h" // Incluído
#include <memory>
#include <vector>

class Work01 : public App {
private:
    Point sru_size;
    
    std::unique_ptr<Sun> sun;
    std::unique_ptr<Fence> fence;
    std::vector<House> houses;
    std::vector<Tree> trees; // Vetor para as árvores

public:
    Work01();
    void onRender() override;
};

#endif