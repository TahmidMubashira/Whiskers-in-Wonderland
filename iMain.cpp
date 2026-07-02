#include "iGraphics.h"
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <string>
using namespace std;

// Constants
#define width 1200
#define height 600
#define cat_width 50
#define cat_height 50
#define MaxObstacles 1
#define obstacles_width 181
#define obstacles_height 144
#define food_width 100
#define food_height 119
#define MaxFoods 1
#define Max_Life 300
#define TotalLevels 4

// Photo arrays
char catnoti[10][70] = { "images/catnoti/frame_00.bmp", "images/catnoti/frame_01.bmp", "images/catnoti/frame_02.bmp", "images/catnoti/frame_03.bmp", "images/catnoti/frame_04.bmp", "images/catnoti/frame_05.bmp", "images/catnoti/frame_06.bmp", "images/catnoti/frame_07.bmp", "images/catnoti/frame_08.bmp", "images/catnoti/frame_09.bmp" };
char str[4][100] = { "frame_0.bmp", "frame_1.bmp", "frame_2.bmp", "frame_3.bmp" };
char catJump[2][15] = { "frame_0.bmp", "frame_1.bmp" };
char button[3][20] = { "images/button1.bmp", "images/button2.bmp", "images/button3.bmp" };
char buttonhover[3][30] = { "images/button1hover.bmp", "images/button2hover.bmp", "images/button3hover.bmp" };
char levels[4][20] = { "images/level1.bmp", "images/level2.bmp", "images/level3.bmp", "images/level4.bmp" };
char cat2[9][50] = { "images/anotherCat/frame_0.bmp", "images/anotherCat/frame_01.bmp", "images/anotherCat/frame_02.bmp", "images/anotherCat/frame_03.bmp", "images/anotherCat/frame_04.bmp", "images/anotherCat/frame_05.bmp", "images/anotherCat/frame_06.bmp", "images/anotherCat/frame_07.bmp", "images/anotherCat/frame_08.bmp" };
char catOrg[9][50] = { "images/catorg/frame_0.bmp", "images/catorg/frame_01.bmp", "images/catorg/frame_02.bmp", "images/catorg/frame_03.bmp", "images/catorg/frame_04.bmp", "images/catorg/frame_05.bmp", "images/catorg/frame_06.bmp", "images/catorg/frame_07.bmp", "images/catorg/frame_08.bmp" };

// Variables
int catX = 40;
int catY = 0;
int i = 0;
int j = 0;
int k = 0;
int l = 0;
float X = 0;
bool jump = false;
bool jumpUp = false;
int catCordinateJump = 0;
int a, b, c, d, e;
int gameState = -2;
bool musicOn = true;
double life = Max_Life;
double foodTimer = 0;
int currentLevel = 0;
int levelBackgrounds[TotalLevels];
double levelDuration = 30000; // Duration of each level in milliseconds (1 minute)
double levelStartTime = 0;
double elapsedTime = 0;
bool buttonHoverState[3] = { false, false, false };

// Functions
void coordination();
void generateObstacles();
void generateFoods();
void moveObstacles();
void moveFoods();
void showObstacles();
void showFoods();
void resetGame();
void health();
void collision();
void gainhealth();
void changeLevel();
void level();
void initializeLevels();
void control();
void control2();
void control3();
void updateElapsedTime();
void ending();

// Homescreen buttons
struct buttonCoordinate {
	int x;
	int y;
} bCoordinate[3];

// Obstacles
struct Obstacles {
	int x;
	int y;
	bool hitObs = false;
} Obs[MaxObstacles];

// Foods
struct Food {
	int x;
	int y;
	bool hitfood = false;
} foods[MaxFoods];

void iDraw() {

	iClear();

	if (gameState == -2)
	{
		iShowBMP(300, 150, catnoti[k]);
		musicOn = false;
		PlaySound(0, 0, 0);
	}

	// Homescreen
	else if (gameState == -1)
	{
		iShowImage(0, 0, width, height, a);
		iShowImage(650, 50, 500, 500, c);
		for (int i = 0; i < 3; i++)
		{
			if (buttonHoverState[i]) 
			{
				iShowBMP2(bCoordinate[i].x, bCoordinate[i].y, buttonhover[i], 0);
			}
			else 
			{
				iShowBMP2(bCoordinate[i].x, bCoordinate[i].y, button[i], 0);
			}
		}
	}

	// Maingame
	else if (gameState == 0)
	{
		double currentTime = glutGet(GLUT_ELAPSED_TIME);
		if (currentTime - levelStartTime > levelDuration) 
		{
			changeLevel();
		}
		level();
	}

	// Instructions
	else if (gameState == 1)
	{
		iShowImage(0, 0, width, height, d);
	}

	// About us
	else if (gameState == 2)
	{
		iShowImage(0, 0, width, height, e);
	}

	// Game over
	else if (gameState == -3)
	{
		iShowBMP2(0, 0, "images/gameOver.bmp", 0);	
	}

	// Level transition
	else if (gameState == 4) 
	{
		ending();
		
	}
}

void iMouseMove(int mx, int my) {
}

void iPassiveMouseMove(int mx, int my) {

	if (gameState == -1)
	{
		for (int i = 0; i < 3; i++)
		{
			if (mx >= bCoordinate[i].x && mx <= bCoordinate[i].x + 450 && my >= bCoordinate[i].y && my <= bCoordinate[i].y + 150) 
			{
				buttonHoverState[i] = true;
			}
			else 
			{
				buttonHoverState[i] = false;
			}
		}
	}
}

void iMouse(int button, int state, int mx, int my) {

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) 
	{
		for (int i = 0; i < 3; i++) 
		{
			if (mx >= bCoordinate[i].x && mx <= bCoordinate[i].x + 450 && my >= bCoordinate[i].y && my <= bCoordinate[i].y + 150) 
			{
				gameState = i;
				if (i == 0)
				{
					if (musicOn) 
					{
						musicOn = false;
						PlaySound(0, 0, 0);
					}
				}
			}
		}
	}

	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) 
	{

	}
}

void iKeyboard(unsigned char key) {

	if (key == ' ') 
	{
		if (gameState == 0) 
		{
			if (!jump) 
			{
				jump = true;
				jumpUp = true;
				PlaySound("sound/jump.wav", NULL, SND_ASYNC);
			}
		}
	}
	if (gameState == -2)
	{
		if (key == 'f')
		{
			gameState = -1;
			musicOn = true;
			PlaySound("sound/menubgm.wav", NULL, SND_ASYNC | SND_LOOP);
		}
	}

}

void iSpecialKeyboard(unsigned char key) {

	if (key == GLUT_KEY_LEFT) 
	{
		gameState = -1;
		musicOn = true;
		PlaySound("sound/menubgm.wav", NULL, SND_ASYNC | SND_LOOP);
	}

	if (key == GLUT_KEY_HOME)
	{
		gameState = -1;
		resetGame();
		musicOn = true;
		PlaySound("sound/menubgm.wav", NULL, SND_ASYNC | SND_LOOP);
	}
}

void level() {

	iShowImage(X, 0, width, height, levelBackgrounds[currentLevel]);
	iShowImage(X + width, 0, width, height, levelBackgrounds[currentLevel]);
	X -= .5;

	if (X <= -width)
		X = 0;

	if (jump) 
	{
		if (jumpUp) 
		{
			iShowBMP2(catX, catY + catCordinateJump, catJump[0], 0);
		}
		else 
		{
			iShowBMP2(catX, catY + catCordinateJump, catJump[1], 0);
		}
	}
	if (!jump) 
	{
		iShowBMP2(catX, catY, str[i], 0);
	}

	iShowBMP2(800, 300, levels[currentLevel], 0);
	showObstacles();
	showFoods();
	health();
	gainhealth();
}

void coordination() {

	int sum = 0;
	for (int i = 2; i >= 0; i--)
	{
		bCoordinate[i].x = 50;
		bCoordinate[i].y = sum;
		sum += 150;
	}
}

void control() {

	i++;
	if (i >= 4)
	{
		i = 0;
	}
	if (jump) 
	{
		if (jumpUp) 
		{
			catCordinateJump += 20;
			if (catCordinateJump >= 300) 
			{
				jumpUp = false;
			}
		}
		else 
		{
			catCordinateJump -= 20;
			if (catCordinateJump < 0) 
			{
				jump = false;
				catCordinateJump = 0;
			}
		}
	}
	moveObstacles();
	moveFoods();
}

void control2() {

	j++;
	if (j >= 9)
	{
		j = 0;
	}
}

void control3() {

	k++;
	if (k >= 10) 
	{
		k = 0;
	}
}

void generateObstacles() {

	for (int i = 0; i < MaxObstacles; i++)
	{
		Obs[i].x = 50;
		Obs[i].y = 50;
	}
}

void generateFoods() {

	for (int i = 0; i < MaxFoods; i++) 
	{
		foods[i].x = 30;
		foods[i].y = 30;
		foods[i].hitfood = false;
	}
}

void moveObstacles() {

	for (int i = 0; i < MaxObstacles; i++) 
	{
		Obs[i].x -= 10;
		if (Obs[i].x < 0) 
		{
			Obs[i].x = width;
		}
	}
}

void moveFoods() {

	foodTimer++;
	if (foodTimer >= 5) 
	{
		for (int i = 0; i < MaxFoods; i++) 
		{
			foods[i].x -= 5;
			if (foods[i].x < 0) 
			{
				foods[i].x = 30;
				foods[i].y = 30;
				foods[i].hitfood = false;
			}
		}
		foodTimer = 0;
	}
}

void showObstacles() {

	for (int i = 0; i < MaxObstacles; i++)
	{
		iShowBMP2(Obs[i].x, Obs[i].y, "images/Log.bmp", 0);
	}
}

void showFoods() {

	for (int i = 0; i < MaxFoods; i++) 
	{
		iShowBMP2(foods[i].x, foods[i].y, "images/food.bmp", 0);
	}
}

void collision() {

	for (int i = 0; i < MaxObstacles; i++) 
	{
		if (!jump && catX + cat_width > Obs[i].x && catX < Obs[i].x + obstacles_width && catY + cat_height > Obs[i].y && catY < Obs[i].y + obstacles_height)
		{
			if (!Obs[i].hitObs) 
			{
				life -= 50;
				Obs[i].hitObs = true;
				PlaySound("sound/obs.wav", NULL, SND_ASYNC);
			}
		}
		else if (Obs[i].x + obstacles_width < catX || Obs[i].x > catX + cat_width) 
		{
			Obs[i].hitObs = false;
		}
	}
}

void gainhealth() {

	for (int i = 0; i < MaxFoods; i++) 
	{
		if (catX + cat_width > foods[i].x && catX < foods[i].x + food_width && catY + cat_height > foods[i].y && catY < foods[i].y + food_height) 
		{
			if (!foods[i].hitfood)
			{
				life += 50;
				foods[i].hitfood = true;
				foods[i].x = width + rand() % 500;
				foods[i].y = 30;
				foods[i].hitfood = false;
				PlaySound("sound/food.wav", NULL, SND_ASYNC);
			}
			else if (foods[i].x + food_width < catX || foods[i].x > catX + cat_width || foods[i].y + food_height < catY || foods[i].y > catY + cat_height) 
			{
				foods[i].hitfood = false;
			}
		}
	}
}

void health() {

	collision();
	gainhealth();

	if (life >= Max_Life) 
	{
		life = Max_Life;
		iShowBMP2(0, 300, "images/hearts/3.bmp", 0);
	}
	else if (life >= 250 && life < Max_Life)
	{
		iShowBMP2(0, 300, "images/hearts/2.5.bmp", 0);
	}
	else if (life >= 200 && life < 250) 
	{
		iShowBMP2(0, 300, "images/hearts/2.bmp", 0);
	}
	else if (life >= 150 && life < 200)
	{
		iShowBMP2(0, 300, "images/hearts/1.5.bmp", 0);
	}
	else if (life >= 100 && life < 150)
	{
		iShowBMP2(0, 300, "images/hearts/1.bmp", 0);
	}
	else if (life >= 50 && life < 100) 
	{
		iShowBMP2(0, 300, "images/hearts/0.5.bmp", 0);
	}
	else if (life > 0 && life < 50) 
	{
		iShowBMP2(0, 300, "images/hearts/void.bmp", 0);
	}
	else if (life <= 0) 
	{
		life = 0;
		iShowBMP2(0, 300, "images/hearts/void.bmp", 0);
		gameState = -3;
		PlaySound("sound/gameover.wav", NULL, SND_ASYNC);
	}
}

void resetGame() {

	life = Max_Life;
	jumpUp = false;
	currentLevel = 0;
	elapsedTime = 0;
	levelStartTime = glutGet(GLUT_ELAPSED_TIME);
	showObstacles();
	showFoods();
}

void changeLevel() {

	currentLevel++;
	if (currentLevel >= TotalLevels) 
	{
		gameState = 4; 
		PlaySound("sound/endmusic.wav", NULL, SND_ASYNC);
	}
	levelStartTime = glutGet(GLUT_ELAPSED_TIME); 
	elapsedTime = 0;
}
void initializeLevels() {

	levelBackgrounds[0] = iLoadImage("./images/summer.jpg");
	levelBackgrounds[1] = iLoadImage("./images/autumn.jpg");
	levelBackgrounds[2] = iLoadImage("./images/winter.jpg");
	levelBackgrounds[3] = iLoadImage("./images/spring.jpg");
}

void updateElapsedTime() 
{
	double currentTime = glutGet(GLUT_ELAPSED_TIME);
	elapsedTime = currentTime - levelStartTime;
	if (elapsedTime >= levelDuration) 
	{
		changeLevel();
	}
}

void ending() {

	iShowImage(0, 0, width, height, b);
	iShowBMP2(200, 50, "images/endlogo.bmp", 0);
	iShowBMP2(425, 50, catOrg[j], 0);
	iShowBMP2(550, 50, cat2[j], 0);
	
	
}

int main() {

	coordination();
	srand(time(0));

	iSetTimer(40, control);
	iSetTimer(40, moveObstacles);
	iSetTimer(3000, moveFoods);
	iSetTimer(100, updateElapsedTime);
	iSetTimer(80, control2);
	iSetTimer(80, control3);

	iInitialize(width, height, "Whiskers in Wonderland");
	a = iLoadImage("./images/menubg.jpg");
	b = iLoadImage("./images/ending.jpg");
	c = iLoadImage("./images/logo.png");
	d = iLoadImage("./images/instruct.jpg");
	e = iLoadImage("./images/members.jpg");

	initializeLevels();
	resetGame();

	PlaySound("sound/menubgm.wav", NULL, SND_LOOP | SND_ASYNC);

	for (int i = 0; i < 3; i++)
	{
		buttonHoverState[i] = false;
	}

	iStart();
	return 0;
}