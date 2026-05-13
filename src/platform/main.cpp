#include <raylib.h>
#include <imgui.h>
#include <rlImGui.h>

#include <networkingMain.h>

int main(void){

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 450, "I am a Window grr!");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

	rlImGuiSetup(true);

	
	if(!initProgram()) return 0;
	

	while(!WindowShouldClose()){

		BeginDrawing();
		ClearBackground(BLACK);

		rlImGuiBegin();
		if (!updateProgram()){

			CloseWindow();
		}

		rlImGuiEnd();

		EndDrawing();
	}

    CloseWindow();
    closeProgram();
}