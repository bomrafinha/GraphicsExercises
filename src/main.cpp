#include "activities/ActivityFactory.h"
#include <memory>
#include <iostream>

int main(int argc, char* argv[]) {
    std::unique_ptr<App> exercicio;
    if (argc >= 2) {
       exercicio = createWork01(argv[1]);
    } else {
        exercicio = createWork01("/home/rafinha/Projetos/GraphicsExercises/app/cercas.csv");
    }
    exercicio->run();

    return 0;
}