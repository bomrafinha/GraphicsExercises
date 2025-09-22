#ifndef WORK01_H
#define WORK01_H

#include "../../../core/App.h"
#include "Sun.h"
#include "Fence.h"
#include "House.h"
#include "Tree.h"
#include <memory>
#include <vector>

class Work01 : public App {
private:
    Point sru_size;
    
    // Vetores para guardar as instâncias finais dos objetos desenháveis
    std::vector<Sun> suns;
    std::vector<Fence> fences;
    std::vector<House> houses;
    std::vector<Tree> trees;

public:
    // O construtor agora é o responsável por carregar e processar a cena.
    Work01(const std::string& csvFilePath);
    void onRender() override;
};

#endif