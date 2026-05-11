#include <raylib.h>

#include "networkingMain.h"


bool initProgram(){
    return true;
}

bool updateProgram(){

    float deltaTime = GetFrameTime();
    if (deltaTime > 1.f / 5) { deltaTime = 1/5.f; }

    ClearBackground({0, 0, 0, 255});

    DrawFPS(10, 10);

    return true;
}

void closeProgram(){

}