//Sebastian Franco
//COSC 1337
//This will be my first game for a school project!

#include "raylib.h"

int main(){

	//Create Game Window
	InitWindow(800, 450, "Platformer Game");

	//Run at 60 frames per second
	SetTargetFPS(60);


//Main game loop
while (!WindowShouldClose()) {
	BeginDrawing();
	ClearBackground(SKYBLUE) ;
		DrawText("ReBloom!", 250, 200, 30, GREEN);
	EndDrawing();

}

//Close the window when finished
CloseWindow();

return 0;
}	