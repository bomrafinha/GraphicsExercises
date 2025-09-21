#ifndef WORK01_H
#define WORK01_H

#include "../../../core/App.h"
#include "Fence.h"
#include "Sun.h"
#include <memory>
class Work01 : public App {
private:
    Point sru_size;
    std::unique_ptr<Sun> sun; 
    std::unique_ptr<Fence> fence; 

public:
    Work01();
    void onRender() override;
};
#endif