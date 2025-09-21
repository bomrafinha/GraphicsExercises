#include "activities/ActivityFactory.h"
#include <memory>

int main(int argc, char* argv[]) {
    
    // Para trocar de exercício, você só mexe nesta linha:
    std::unique_ptr<App> exercicio = createWork01();

    // Roda o exercício escolhido
    exercicio->run();

    return 0;
}