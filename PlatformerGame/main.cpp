//Sebastian Franco
//COSC 1337
//This will be my first game for a school project!

#include "raylib.h"
#include <cmath>

//Draw Repeating Terrain Texture
void DrawTiledTexture(Texture2D texture, Rectangle area)
{
    for (float x = 0; x < area.width; x += texture.width)
    {
        for (float y = 0; y < area.height; y += texture.height)
        {
            float tileWidth = texture.width;
            float tileHeight = texture.height;

            if (x + tileWidth > area.width)
                tileWidth = area.width - x;

            if (y + tileHeight > area.height)
                tileHeight = area.height - y;

            Rectangle source = {
                0, 0, tileWidth, tileHeight
            };

            Vector2 position = {
                area.x + x, area.y + y
            };

            DrawTextureRec(texture, source, position, WHITE);
        }
    }
}

//Background Scrolling Variables
float backgroundSpeed = 0.25f;
float backgroundOffset = 0.0f;

int main() {

	//Create Game Window
	InitWindow(800, 450, "Platformer Game");

	//Initialize Audio Deviced
	InitAudioDevice();

	//Run at 60 frames per second
	SetTargetFPS(60);

	//World Variables
	int screenWidth = 800;
	int screenHeight = 450;
	int worldWidth = 16000;
	int worldHeight = 450;	

	//Load Character Sprite Sheet
	Texture2D eden = LoadTexture("assets/characters/Eden_Spritesheet.png");
	SetTextureFilter(eden, TEXTURE_FILTER_POINT);

	//Load Enemy Sprite Sheet
	Texture2D enemyTexture = LoadTexture(
		"assets/enemies/Corrupted_Sprout.png");

	SetTextureFilter(enemyTexture, TEXTURE_FILTER_POINT);

	//Load Verdant Blade Image
	Image bladeImage = LoadImage("assets/weapons/Verdant_Blade.png");

	//Resize Image
	ImageResizeNN(&bladeImage, 32, 64);

	//Convert Image into Texture
	Texture2D verdantBlade = LoadTextureFromImage(bladeImage);

	//Load Terrain Textures
	Texture2D groundTexture = LoadTexture("assets/terrain/Ground.png");
	Texture2D platformTexture = LoadTexture("assets/terrain/Platform.png");

	//Load Forest Background Image
	Texture2D forestBackground = LoadTexture(
		"assets/backgrounds/Withered_Woods.png");
	SetTextureFilter(forestBackground, TEXTURE_FILTER_POINT);

	//Maintain Pixel Art Quality
	SetTextureFilter(groundTexture, TEXTURE_FILTER_POINT);
	SetTextureFilter(platformTexture, TEXTURE_FILTER_POINT);

	//Unload Image from Memory
	UnloadImage(bladeImage);

	//Maintain Pixel Art Quality
	SetTextureFilter(verdantBlade, TEXTURE_FILTER_POINT);

	//Load Background Music
	Music backgroundMusic = LoadMusicStream(
		"assets/music/WitheredWoods.wav");

	backgroundMusic.looping = true;

	//Set Music Volume
	SetMusicVolume(backgroundMusic, 0.5f);

	//Play Background Music
	PlayMusicStream(backgroundMusic);

	//Asset Loading Test
	TraceLog(LOG_INFO, "Working Directory: %s", GetWorkingDirectory());

	TraceLog(LOG_INFO, "Weapon Loaded: %i",
		IsTextureValid(verdantBlade));

	TraceLog(LOG_INFO, "Music Loaded: %i",
		IsMusicValid(backgroundMusic));

	TraceLog(LOG_INFO, "Audio Device Ready: %i",
		IsAudioDeviceReady());

	TraceLog(LOG_INFO, "Weapon Dimensions: %i x %i",
		verdantBlade.width, verdantBlade.height);
	
	//Animation Variables
	int currentFrame = 0;
	int frameCounter = 0;
	int frameSpeed = 10;
	int idleFrames = 4;
	int walkFrames = 8;
	int animationRow = 0; // Row in the sprite sheet for the current animation
	int totalFrames = 4; // Total number of frames in the sprite sheet

	bool isMoving = false; // Track if the player is moving
	bool facingRight = true; // Track the direction the player is facing

	//Landing Animation Variables
	bool wasGrounded = true;
	bool isLanding = false;
	int landingFrame = 0;
	int landingCounter = 0;
	int landingSpeed = 4;
	int landingFrames = 3;

	//Attack Animation Variables
	int attackFrames = 4;
	int attackFrameSpeed = 4;

	//Player VariablesDD
	float playerx = 100;
	float playery = 360;
	int playerWidth = 40;
	int playerHeight = 40;
	int playerSpeed = 4;

	//Enemy Animation Variables
	int enemyFrame = 0;
	int enemyFrameCounter = 0;
	int enemyFrameSpeed = 10;
	int enemyFrameWidth = 64;
	int enemyFrameHeight = 64;
	int enemyTotalFrames = 4;

	//Side-Scrolling Camera
	Camera2D camera = {};

	//Sets the camera at the player's position 
	camera.target = Vector2{ playerx, playery };
	camera.offset = Vector2{ 400, 225 };
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;

	//Variables for ground
	int groundY = 400;
	int groundHeight = 50;

	//Ground Segment Array
	const int groundCount = 8;

	Rectangle ground[groundCount] = {
		{0, 400, 3200, 50},
		{3300, 400, 2100, 50},
		{5520, 400, 2680, 50},
		{8330, 400, 1370, 50},
		{9840, 400, 1360, 50},
		{11350, 400, 1350, 50},
		{12860, 400, 1140, 50},
		{14170, 400, 1830, 50}
	};

	//Variables for jumping and gravity
	float velocityY = 0;
	float gravity = 0.40f;
	float jumpStrength = -9.0f;
	bool isGrounded = true;

	//Floating Platform Array
	const int platformCount = 50;

	Rectangle platforms[platformCount] = {

		//The Awakening (8 Platforms)
		{230, 330, 120, 20},
		{400, 270, 120, 20},
		{700, 330, 120, 20},
		{950, 280, 120, 20},
		{1300, 320, 120, 20},
		{1550, 270, 120, 20},
		{1950, 320, 120, 20},
		{2250, 260, 120, 20},

		//The Withered Path (12 Platforms)
		{2450, 320, 120, 20},
		{2700, 270, 120, 20},
		{2950, 280, 100, 20},
		{3200, 340, 100, 20},
		{3500, 280, 120, 20},
		{3850, 250, 120, 20},
		{4100, 320, 100, 20},
		{4460, 280, 120, 20},
		{4750, 250, 100, 20},
		{5410, 340, 100, 20},
		{5750, 270, 120, 20},
		{6050, 280, 120, 20},

		//The Leaf Rapier (2 Platforms)
		{6750, 320, 120, 20},
		{6950, 270, 120, 20},

		//The Corrupted Woods (12 Platforms)
		{7250, 280, 100, 20},
		{7650, 320, 120, 20},
		{7900, 250, 100, 20},
		{8220, 335, 90, 20},
		{8500, 270, 120, 20},
		{8800, 250, 100, 20},
		{9150, 280, 120, 20},
		{9500, 260, 100, 20},
		{9720, 335, 100, 20},
		{10000, 250, 100, 20},
		{10400, 320, 100, 20},
		{10900, 260, 120, 20},

		//The Deep Woods (14 Platforms)
		{11230, 335, 90, 20},
		{11550, 250, 100, 20},
		{11700, 200, 100, 20},
		{11950, 260, 100, 20},
		{12200, 280, 100, 20},
		{12400, 245, 90, 20},
		{12735, 335, 90, 20},
		{13000, 260, 100, 20},
		{13350, 245, 100, 20},
		{13500, 185, 90, 20},
		{13750, 250, 100, 20},
		{14040, 335, 90, 20},
		{14600, 320, 100, 20},
		{14900, 260, 100, 20},

		//The Ancient Tree (2 Platforms)
		{15350, 300, 120, 20},
		{15550, 270, 100, 20}
	};

	//Terrain Array
	const int terrainCount = 40;

	Rectangle terrain[terrainCount] = {

		//The Awakening
		{500, 370, 100, 30},
		{850, 350, 150, 50},
		{1150, 360, 100, 40},
		{1450, 340, 150, 60},
		{1800, 350, 100, 50},
		{2150, 330, 150, 70},

		//The Withered Path
		{2500, 350, 150, 50},
		{2800, 330, 120, 70},
		{3000, 350, 100, 50},
		{3450, 350, 150, 50},
		{3800, 320, 150, 80},
		{4200, 340, 150, 60},
		{4600, 320, 150, 80},
		{5000, 330, 150, 70},
		{5650, 340, 150, 60},
		{6000, 350, 150, 50},

		//The Leaf Rapier
		{6850, 350, 150, 50},

		//The Corrupted Woods
		{7200, 350, 100, 50},
		{7800, 320, 150, 80},
		{8450, 340, 150, 60},
		{8700, 320, 100, 80},
		{9100, 350, 150, 50},
		{9450, 330, 150, 70},
		{9950, 320, 150, 80},
		{10200, 350, 100, 50},
		{10800, 330, 150, 70},
		{11000, 350, 100, 50},

		//The Deep Woods
		{11450, 350, 100, 50},
		{11550, 320, 100, 80},
		{11900, 330, 150, 70},
		{12200, 350, 100, 50},
		{12300, 315, 150, 85},
		{12500, 340, 100, 60},
		{12950, 330, 150, 70},
		{13300, 315, 150, 85},
		{13600, 350, 100, 50},
		{13700, 320, 150, 80},
		{14800, 330, 150, 70},

		//The Ancient Tree
		{15300, 370, 150, 30},
		{15650, 350, 350, 50}
	};

	//Weapon Variables
	bool hasWeapon = false;

	Rectangle weapon = {
		6400, 360, 20, 40
	};

	//Weapon Floating Variables
	float floatTimer = 0.0f;
	float floatSpeed = 2.0f;
	float floatHeight = 5.0f;
	float floatOffset = 0.0f;

	//Attack Variables
	bool isAttacking = false;
	int attackTimer = 0;
	int attackDuration = attackFrames * attackFrameSpeed;
	int attackCooldown = 0;
	int attackCooldownDuration = 24;

	//Enemy Variables
	const int enemyCount = 10;

	Rectangle enemies[enemyCount] = {

		//The Corrupted Woods
		{7500, 360, 40, 40},
		{8070, 360, 40, 40},
		{8950, 360, 40, 40},
		{9300, 360, 40, 40},
		{10500, 360, 40, 40},
		{11100, 360, 40, 40},

		//The Deep Woods
		{11780, 360, 40, 40},
		{12100, 360, 40, 40},
		{13150, 360, 40, 40},
		{14500, 360, 40, 40}
	};

	//Original Enemy Positions
	float enemySpawnX[enemyCount] = {
		7500, 8070, 8950, 9300, 10500,
		11100, 11780, 12100, 13150, 14500
	};

	//Track if enemies are alive
	bool enemyAlive[enemyCount] = {
		true, true, true, true, true,
		true, true, true, true, true
	};

	//Enemy Movement Variables
	float enemySpeed = 1.0f;

	int enemyDirection[enemyCount] = {
		1, 1, 1, 1, 1,
		1, 1, 1, 1, 1
	};

	//Enemy Patrol Boundaries
	float enemyMinX[enemyCount] = {
		7350, 7950, 8800, 9250, 10350,
		11100, 11650, 12050, 13100, 14200
	};

	float enemyMaxX[enemyCount] = {
		7650, 8160, 9060, 9410, 10760,
		11160, 11860, 12160, 13260, 14760
	};
	

	//Forest Restoration Variables
	bool forestRestored = false;
	bool levelComplete = false;

	//Ancient Tree
	Rectangle ancientTree = {
	float(worldWidth - 150), 150, 80, 200
	};


	//Attack Hitbox
	Rectangle attackBox = { 0, 0, 45, 30 };

	//Checkpoint Variables
	float spawnX = 100;
	float spawnY = 360;

	//MAIN GAME LOOP
	while (!WindowShouldClose()) {

		//Update Background Music
		UpdateMusicStream(backgroundMusic);

		//Update Weapon Floating Animation
		floatTimer += GetFrameTime();
		floatOffset = sinf(floatTimer * floatSpeed) * floatHeight;

		//Remember previous vertical position
		float previousY = playery;
		float previousX = playerx;
		wasGrounded = isGrounded;

		//Player Movement
		isMoving = false;


		if (IsKeyDown(KEY_D) && !levelComplete)
		{
			playerx += playerSpeed;
			facingRight = true;
			isMoving = true;
		}

		if (IsKeyDown(KEY_A) && !levelComplete)
		{
			playerx -= playerSpeed;
			facingRight = false;
			isMoving = true;
		}

		//Prevent player from leaving the world
		if (playerx < 0)
		{
			playerx = 0;
		}

		if (playerx + playerWidth > worldWidth)
		{
			playerx = worldWidth - playerWidth;
		}

		//HORIZONTAL COLLISION DETECTION
		for (int i = 0; i < terrainCount; i++)
		{
			//Check if player overlaps the solid terrain
			if (playerx + playerWidth > terrain[i].x &&
				playerx < terrain[i].x + terrain[i].width &&
				playery + playerHeight > terrain[i].y &&
				playery < terrain[i].y + terrain[i].height)
			{
				//Hit the left side of the terrain
				if (previousX + playerWidth <= terrain[i].x)
				{
					playerx = terrain[i].x - playerWidth;
				}

				//Hit the right side of the terrain
				else if (previousX >= terrain[i].x + terrain[i].width)
				{
					playerx = terrain[i].x + terrain[i].width;
				}
			}
		}

		//Jumping
		if (IsKeyPressed(KEY_K) && 
			isGrounded && !levelComplete)
		{
			velocityY = jumpStrength;

		}

		//Gravity
		velocityY += gravity;
		playery += velocityY;

		isGrounded = false;

		//VERTICAL COLLISION DETECTION

		//FLOATING PLATFORM COLLISION DETECTION
		for (int i = 0; i < platformCount; i++)
		{
			if (velocityY >= 0 &&
				previousY + playerHeight <= platforms[i].y &&
				playery + playerHeight >= platforms[i].y &&
				playerx + playerWidth > platforms[i].x &&
				playerx < platforms[i].x + platforms[i].width)
			{
				playery = platforms[i].y - playerHeight;
				velocityY = 0;
				isGrounded = true;
			}
		}

		//VERTICAL TERRAIN COLLISION DETECTION
		for (int i = 0; i < terrainCount; i++)
		{
			//Check horizontal overlap
			if (playerx + playerWidth > terrain[i].x &&
				playerx < terrain[i].x + terrain[i].width)
			{
				//Land on top of the terrain
				if (velocityY >= 0 &&
					previousY + playerHeight <= terrain[i].y &&
					playery + playerHeight >= terrain[i].y)
				{
					playery = terrain[i].y - playerHeight;
					velocityY = 0;
					isGrounded = true;
				}

				//Hit the bottom of the terrain
				else if (velocityY < 0 &&
					previousY >= terrain[i].y + terrain[i].height &&
					playery <= terrain[i].y + terrain[i].height)
				{
					playery = terrain[i].y + terrain[i].height;
					velocityY = 0;
				}
			}
		}

		//GROUND SEGMENT COLLISION DETECTION
		for (int i = 0; i < groundCount; i++)
		{
			if (velocityY >= 0 &&
				previousY + playerHeight <= ground[i].y &&
				playery + playerHeight >= ground[i].y &&
				playerx + playerWidth > ground[i].x &&
				playerx < ground[i].x + ground[i].width)
			{
				playery = ground[i].y - playerHeight;
				velocityY = 0;
				isGrounded = true;
			}
		}

		//WEAPON ACQUISITION

		//Create a rectangle representing Eden
		Rectangle player = {
			playerx,
			playery,
			float(playerWidth),
			float(playerHeight)
		};

		//Check if Eden touches the weapon
		if (hasWeapon == false &&
			CheckCollisionRecs(player, weapon))
		{
			hasWeapon = true;

			//Activate Checkpoint
			spawnX = weapon.x + 50;
			spawnY = 360;
		}

		//EDEN'S ATTACK

		//Reduce attack cooldown
		if (attackCooldown > 0)
		{
			attackCooldown--;
		}

		//Start an attack
		if (hasWeapon == true &&
			IsKeyPressed(KEY_J) &&
			isAttacking == false &&
			attackCooldown == 0 &&
			!levelComplete)
		{
			isAttacking = true;
			attackTimer = 0;
			attackCooldown = attackCooldownDuration;
		}

		//Update attack duration
		if (isAttacking)
		{
			attackTimer++;

			if (attackTimer > attackDuration)
			{
				isAttacking = false;
			}
		}

		//Position Attack Hitbox
		if (isAttacking)
		{
			attackBox.y = playery + 5;

			//Attack to the right
			if (facingRight)
			{
				attackBox.x = playerx + playerWidth;
			}

			//Attack to the left
			else
			{
				attackBox.x = playerx - attackBox.width;
			}
		}

		//ENEMY MOVEMENT
		for (int i = 0; i < enemyCount; i++)
		{
			if (enemyAlive[i] == true)
			{
				//Move the enemy
				enemies[i].x += enemySpeed * enemyDirection[i];

				//Check the left boundary
				if (enemies[i].x <= enemyMinX[i])
				{
					enemies[i].x = enemyMinX[i];
					enemyDirection[i] = 1;
				}

				//Check the right boundary
				else if (enemies[i].x >= enemyMaxX[i])
				{
					enemies[i].x = enemyMaxX[i];
					enemyDirection[i] = -1;
				}
			}
		}

		//COMBAT DETECTION
		if (isAttacking &&
			attackTimer > attackFrameSpeed * 2 &&
			attackTimer <= attackFrameSpeed * 3)
		{
			for (int i = 0; i < enemyCount; i++)
			{
				if (enemyAlive[i] == true &&
					CheckCollisionRecs(attackBox, enemies[i]))
				{
					enemyAlive[i] = false;
				}
			}
		}

		//PLAYER DAMAGE AND RESPAWNING
		bool shouldRespawn = false;

		//Check if Eden falls into a pit
		if (playery > screenHeight)
		{
			shouldRespawn = true;
		}

		//Check if Eden touches an enemy
		for (int i = 0; i < enemyCount; i++)
		{
			if (enemyAlive[i] == true &&
				CheckCollisionRecs(player, enemies[i]))
			{
				shouldRespawn = true;
				break;
			}
		}

		//Respawn Eden
		if (shouldRespawn)
		{
			//Return Eden to checkpoint
			playerx = spawnX;
			playery = spawnY;

			//Reset player physics
			velocityY = 0;
			isGrounded = true;
			wasGrounded = true;

			//Reset attack
			isAttacking = false;
			attackTimer = 0;
			attackCooldown = 0;

			//Reset animations
			isLanding = false;
			currentFrame = 0;
			frameCounter = 0;
			facingRight = true;
			isMoving = false;

			//Update player hitbox
			player.x = playerx;
			player.y = playery;
		}

		//CHECK IF ALL ENEMIES ARE DEFEATED
		bool allEnemiesDefeated = true;

		for (int i = 0; i < enemyCount; i++)
		{
			if (enemyAlive[i] == true)
			{
				allEnemiesDefeated = false;
				break;
			}
		}

		//FOREST RESTORATION

		//Interaction area surrounding the tree
		Rectangle restorationArea = {
			ancientTree.x - 50,
			ancientTree.y,
			ancientTree.width + 100,
			ancientTree.height
		};

		//Check if Eden can restore the forest
		if (hasWeapon == true &&
			allEnemiesDefeated == true &&
			forestRestored == false &&
			CheckCollisionRecs(player, restorationArea) &&
			IsKeyPressed(KEY_E))
		{
			forestRestored = true;
			levelComplete = true;
		}

		//RESTART LEVEL
		if (IsKeyPressed(KEY_R))
		{
			//Reset Forest Restoration
			forestRestored = false;
			levelComplete = false;

			//Reset checkpoint
			spawnX = 100;
			spawnY = 360;

			//Reset Eden
			playerx = spawnX;
			playery = spawnY;
			velocityY = 0;
			isGrounded = true;
			wasGrounded = true;

			//Reset weapon and attack
			hasWeapon = false;
			isAttacking = false;
			attackTimer = 0;
			attackCooldown = 0;

			//Reset animations
			isLanding = false;
			currentFrame = 0;
			frameCounter = 0;
			facingRight = true;
			isMoving = false;

			//Update player hitbox
			player.x = playerx;
			player.y = playery;

			//Reset all enemies
			for (int i = 0; i < enemyCount; i++)
			{
				enemyAlive[i] = true;
				enemies[i].x = enemySpawnX[i];
				enemyDirection[i] = 1;
			}
		}

		//Detect when Eden lands
		if (wasGrounded == false && isGrounded == true)
		{
			isLanding = true;
			landingFrame = 0;
			landingCounter = 0;
		}

		//Cancel landing animation if airborne
		if (isGrounded == false)
		{
			isLanding = false;
		}

		//EDEN'S ANIMATIONS

		//Attack Animation
		if (isAttacking)
		{
			animationRow = 192;

			currentFrame = (attackTimer - 1) / attackFrameSpeed;

			if (currentFrame >= attackFrames)
			{
				currentFrame = attackFrames - 1;
			}

			frameCounter = 0;
			isLanding = false;
		}

		//Landing Animation
		else if (isLanding)
		{
			animationRow = 128;
			currentFrame = 5 + landingFrame;

			landingCounter++;

			if (landingCounter >= landingSpeed)
			{
				landingCounter = 0;
				landingFrame++;

				if (landingFrame >= landingFrames)
				{
					isLanding = false;
					frameCounter = 0;
				}
			}
		}

		//Grounded Animations
		else if (isGrounded)
		{
			//Running Animation
			if (isMoving)
			{
				if (animationRow != 64)
				{
					currentFrame = 0;
					frameCounter = 0;
				}

				animationRow = 64;
				frameSpeed = 4;
				totalFrames = walkFrames;
			}

			//Idle Animation
			else
			{
				if (animationRow != 0)
				{
					currentFrame = 0;
					frameCounter = 0;
				}

				animationRow = 0;
				frameSpeed = 10;
				totalFrames = idleFrames;
			}

			frameCounter++;

			if (frameCounter >= frameSpeed)
			{
				frameCounter = 0;
				currentFrame++;

				if (currentFrame >= totalFrames)
				{
					currentFrame = 0;
				}
			}
		}

		//Jumping and Falling Animation
		else
		{
			animationRow = 128;
			frameCounter = 0;

			//Beginning of jump
			if (velocityY < -7.0f)
			{
				currentFrame = 0;
			}

			//Taking off
			else if (velocityY < -4.0f)
			{
				currentFrame = 1;
			}

			//Rising
			else if (velocityY < -1.0f)
			{
				currentFrame = 2;
			}

			//Peak of jump
			else if (velocityY < 1.0f)
			{
				currentFrame = 3;
			}

			//Falling
			else
			{
				currentFrame = 4;
			}
		}

		//CAMERA POSITIONING
		camera.target.x = playerx + playerWidth / 2;
		camera.target.y = screenHeight / 2;

		//Prevent camera from leaving the left side
		if (camera.target.x < screenWidth / 2)
		{
			camera.target.x = screenWidth / 2;
		}

		//Prevent camera from leaving the right side
		if (camera.target.x > worldWidth - screenWidth / 2)
		{
			camera.target.x = worldWidth - screenWidth / 2;
		}


		//BEGIN DRAWING THE GAME

		BeginDrawing();

		//Forest Background
		if (forestRestored)
		{
			ClearBackground(SKYBLUE);
		}
		else
		{
			ClearBackground(LIGHTGRAY);
		}

		//BEGIN SIDE-SCROLLING CAMERA
		//Calculate Background Scrolling
		backgroundOffset = fmodf(
			(camera.target.x - screenWidth / 2) * backgroundSpeed,
			float(screenWidth));

		//Background Source Rectangle
		Rectangle backgroundSource = {
			0, 0,
			float(forestBackground.width),
			float(forestBackground.height)
		};

		//Draw Repeating Background
		for (int i = 0; i < 2; i++)
		{
			Rectangle backgroundDestination = {
				i * float(screenWidth) - backgroundOffset,
				0,
				float(screenWidth),
				float(screenHeight)
			};

			DrawTexturePro(forestBackground,
				backgroundSource,
				backgroundDestination,
				Vector2{ 0, 0 },
				0.0f, WHITE);
		}
		BeginMode2D(camera);

		//Draw Ground
		for (int i = 0; i < groundCount; i++)
		{
			DrawTiledTexture(groundTexture, ground[i]);
		}

		//Draw Floating Platforms
		for (int i = 0; i < platformCount; i++)
		{
			DrawTiledTexture(platformTexture, platforms[i]);
		}

		//Draw Terrain
		for (int i = 0; i < terrainCount; i++)
		{
			DrawTiledTexture(groundTexture, terrain[i]);
		}
		
		//Draw Verdant Blade
		if (hasWeapon == false)
		{
			DrawTexture(verdantBlade,
				weapon.x - 6,
				weapon.y - 44 + floatOffset,
				WHITE);
		}

		//Draw Enemies
		for (int i = 0; i < enemyCount; i++)
		{
			if (enemyAlive[i] == true)
			{
				Rectangle enemySource = {
					float(enemyFrame * enemyFrameWidth),
					0,
					float(enemyFrameWidth),
					float(enemyFrameHeight)
				};

				//Draw Corrupted Sprout
				DrawTextureRec(enemyTexture, enemySource,
					Vector2{
						enemies[i].x - 12,
						enemies[i].y - 22
					}, WHITE);
			}
		}

		//Draw Eden's Animation Frames
		Rectangle frame = {
			float(currentFrame * 64),
			float(animationRow),
			64,
			64
		};

		//Flip Eden when facing left
		if (facingRight == false)
		{
			frame.width = -64;
		}

		//Draw Ancient Tree
		DrawRectangleRec(ancientTree, BROWN);

		//Draw restored leaves
		if (forestRestored)
		{
			DrawCircle(
				ancientTree.x + ancientTree.width / 2,
				ancientTree.y,
				65,
				GREEN
			);
		}

		//Display restoration prompt
		if (hasWeapon == true &&
			allEnemiesDefeated == true &&
			forestRestored == false &&
			CheckCollisionRecs(player, restorationArea))
		{
			DrawText("Press E to Restore",
				ancientTree.x - 65,
				ancientTree.y - 85,
				20, DARKGREEN);
		}

		//Draw Eden
		DrawTextureRec(eden, frame,
			Vector2{ playerx - 12, playery - 21 }, WHITE);
		//Draw Attack Hitbox
		//if (isAttacking)
		//{
			//DrawRectangleRec(attackBox, YELLOW);
		//}

		//Display player's collision box for testing
		DrawRectangleLines((int)playerx, (int)playery,
			(int)playerWidth, (int)playerHeight, RED);

		//End Side-Scrolling Camera
		EndMode2D();


		//Draw Game Title
		DrawText("ReBloom!", 10, 10, 30, GREEN);

		//Draw Level Name
		DrawText("The Beginning - The Withered Woods", 10, 45, 20, DARKGREEN);

		//Display Player Coordinates for Testing
		DrawText(TextFormat("Player X: %.0f", playerx), 10, 70, 20, BLACK);
		DrawText(TextFormat("Player Y: %.0f", playery), 10, 90, 20, BLACK);
		
		//LEVEL COMPLETION SCREEN
		if (levelComplete)
		{
			DrawRectangle(0, 0, screenWidth,
				screenHeight, Fade(BLACK, 0.65f));

			DrawText("ReBloom!",
				screenWidth / 2 -
				MeasureText("ReBloom!", 60) / 2,
				130, 60, LIME);

			DrawText("Life returns to the forest.",
				screenWidth / 2 -
				MeasureText("Life returns to the forest.", 24) / 2,
				210, 24, WHITE);

			DrawText("Press R to Play Again",
				screenWidth / 2 -
				MeasureText("Press R to Play Again", 20) / 2,
				300, 20, WHITE);
		}
		
		
		EndDrawing();

	} //End of main game loop

	//Unload Textures
	UnloadTexture(eden);
	UnloadTexture(verdantBlade);
	UnloadTexture(groundTexture);
	UnloadTexture(platformTexture);
	UnloadTexture(forestBackground);
	UnloadTexture(enemyTexture);

	//Unload Background Music
	UnloadMusicStream(backgroundMusic);

	//Close Audio System
	CloseAudioDevice();

	//Close the window when finished
	CloseWindow();

	return 0;
}