#include <graphics.h>
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <time.h>

#define PACMAN_RADIUS 7
#define FOOD_RADIUS 2
#define GHOST_RADIUS 7
#define PACMAN_SPEED 5
#define GHOST_SPEED 3
#define GHOST_COUNT 3

int i;

int pacmanX = 40, pacmanY = 115;
int score = 0;
int lives = 3;

int food[85][2] = {
{30, 110},{80,110},{130,110}, {180, 110},{230,110},{280,110},{330,110},{380,110}, {430, 110},{480,110},{530,110},{580,110},
{30, 150},{80,150},{130,150}, {180, 150},{230,150},{280,150},{330,150},{380,150}, {430, 150},{480,150},{530,150},{580,150},
{30, 190},{80,190},{130,190}, {180, 190},{230,190},{280,190},{330,190},{380,190}, {430, 190},{480,190},{530,190},{580,190},
{30, 230},{80,230},           {180, 230},{230,230},{280,230},{330,230},{380,230}, {430, 230},          {530,230},{580,230},
{30, 270},{80,270},{130,270}, {180, 270},{230,270},{280,270},{330,270},{380,270}, {430, 270},{480,270},{530,270},{580,270},
{30, 310},{80,310},{130,310}, {180, 310},{230,310},{280,310},{330,310},{380,310}, {430, 310},{480,310},{530,310},{580,310},
{30, 350},{80,350},{130,350}, {180, 350},{230,350},{280,350},{330,350},{380,350}, {430, 350},{480,350},{530,350},{580,350}};
int foodEaten[85] = {0};

int ghostX[GHOST_COUNT] = {300, 200, 100};
int ghostY[GHOST_COUNT] = {300, 150, 350};

int isWall(int x, int y, int radius)
{
    int dx, dy;
    for (dx = -radius; dx <= radius; dx++)
    {
	for (dy = -radius; dy <= radius; dy++)
	{
	    if (getpixel(x + dx, y + dy) == BLUE)
		return 1;
	}
    }
    return 0;
}

void drawMaze()
{
    setcolor(BLUE);
    rectangle(10, 90, 600, 370);
    rectangle(20, 100, 590, 360);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(15, 95, BLUE);
    floodfill(15, 150, BLUE);
    floodfill(595, 150, BLUE);
    floodfill(300, 365, BLUE);
    rectangle(200, 130, 400, 140);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(201, 131, BLUE);
    rectangle(150, 100, 160, 140);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(151, 101, BLUE);
    rectangle(50, 130, 110, 140);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(51, 131, BLUE);
    rectangle(50, 140, 60, 210);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(51, 141, BLUE);
    rectangle(50, 250, 60, 330);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(51, 251, BLUE);
    rectangle(60, 320, 110, 330);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(61, 321, BLUE);
    rectangle(160, 320, 150, 360);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(151, 321, BLUE);
    rectangle(200, 320, 400, 330);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(201, 321, BLUE);
    rectangle(440, 320, 450, 360);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(441, 321, BLUE);
    rectangle(550, 320, 490, 330);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(491, 321, BLUE);
    rectangle(550, 250, 540, 330);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(541, 251, BLUE);
    rectangle(550, 130, 540, 210);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(541, 131, BLUE);
    rectangle(490, 130, 550, 140);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(491, 131, BLUE);
    rectangle(440, 100, 450, 140);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(441, 101, BLUE);
    rectangle(200, 280, 400, 290);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(201, 281, BLUE);
    rectangle(390, 200, 400, 290);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(391, 201, BLUE);
    rectangle(200, 210, 210, 290);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(201, 211, BLUE);
    rectangle(200, 200, 280, 210);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(201, 201, BLUE);
    rectangle(320, 200, 400, 210);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(321, 201, BLUE);
    rectangle(250, 240, 350, 250);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(251, 241, BLUE);
    rectangle(90, 170, 100, 290);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(91, 171, BLUE);
    rectangle(100, 225, 160, 235);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(101, 226, BLUE);
    rectangle(500, 170, 510, 290);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(501, 171, BLUE);
    rectangle(510, 225, 440, 235);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(441, 226, BLUE);
    rectangle(140, 165, 460, 175);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(141, 166, BLUE);
    rectangle(150, 290, 160, 270);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(151, 271, BLUE);
    rectangle(440, 290, 450, 270);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(441, 271, BLUE);
}

void drawPacman(int x, int y)
{
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    pieslice(x, y, 30, 330, PACMAN_RADIUS);
}

void erasePacman(int x, int y)
{
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    pieslice(x, y, 0, 360, PACMAN_RADIUS);
}

void drawGhost(int x, int y, int color)
{
    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    circle(x, y, GHOST_RADIUS);
    floodfill(x, y, color);
}

void eraseGhost(int x, int y)
{
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    circle(x, y, GHOST_RADIUS);
    floodfill(x, y, BLACK);
}

void drawAllGhosts()
{
    for (i = 0; i < GHOST_COUNT; i++)
    {
        drawGhost(ghostX[i], ghostY[i], RED + i);
    }
}

void eraseAllGhosts()
{
    for (i = 0; i < GHOST_COUNT; i++)
    {
	eraseGhost(ghostX[i], ghostY[i]);
    }
}

void drawFood()
{
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    for (i = 0; i < 85; i++)
    {
        if (!foodEaten[i])
        {
            circle(food[i][0], food[i][1], FOOD_RADIUS);
	    floodfill(food[i][0], food[i][1], WHITE);
        }
    }
}

void clearHUD()
{
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 405, getmaxx(), 480);
}

void updateHUD()
{
    char str[64];
    clearHUD();
    setcolor(GREEN);
    sprintf(str, "Score:%d   Lives:%d", score, lives);
    outtextxy(10, 420, str);
}

void checkFood()
{
    for (i = 0; i < 85; i++)
    {
        if (!foodEaten[i] &&
	    abs(pacmanX - food[i][0]) < 8 &&
            abs(pacmanY - food[i][1]) < 8)
        {
            foodEaten[i] = 1;
            score += 10;
            updateHUD();
        }
    }
}

int allFoodEaten()
{
    for (i = 0; i < 85; i++)
	if (!foodEaten[i])
            return 0;
    return 1;
}

void resetPacman()
{
    erasePacman(pacmanX, pacmanY);
    pacmanX = 40;
    pacmanY = 115;
    drawPacman(pacmanX, pacmanY);
}

int foodAtPos(int x, int y)
{
    for (i = 0; i < 85; i++)
    {
        if (!foodEaten[i] &&
            abs(x - food[i][0]) <= FOOD_RADIUS + 1 &&
            abs(y - food[i][1]) <= FOOD_RADIUS + 1)
            return 1;
    }
    return 0;
}

void moveGhostsSmart()
{
    int newX, newY, tryDir, attempts;
    int tx,ty;
    eraseAllGhosts();
    drawFood();

    for (i = 0; i < GHOST_COUNT; i++)
    {
        newX = ghostX[i];
        newY = ghostY[i];

        if (i == 0)
        {
	    int targetX = ghostX[i];
            int targetY = ghostY[i];

            if (ghostX[i] < pacmanX) targetX += GHOST_SPEED;
            else if (ghostX[i] > pacmanX) targetX -= GHOST_SPEED;

            if (!isWall(targetX, ghostY[i], GHOST_RADIUS))
                newX = targetX;

            if (ghostY[i] < pacmanY) targetY += GHOST_SPEED;
            else if (ghostY[i] > pacmanY) targetY -= GHOST_SPEED;

            if (!isWall(newX, targetY, GHOST_RADIUS))
		newY = targetY;
        }
        else
        {
            int dirs[4] = {0,1,2,3};
            for (attempts = 3; attempts > 0; attempts--)
            {
                int r = rand() % (attempts + 1);
                int tmp = dirs[r]; dirs[r] = dirs[attempts]; dirs[attempts] = tmp;
            }
            for (attempts = 0; attempts < 4; attempts++)
            {
                tryDir = dirs[attempts];
		tx = ghostX[i], ty = ghostY[i];
                switch (tryDir)
                {
                case 0: tx += GHOST_SPEED; break;
                case 1: tx -= GHOST_SPEED; break;
                case 2: ty += GHOST_SPEED; break;
                case 3: ty -= GHOST_SPEED; break;
                }
                if (!isWall(tx, ty, GHOST_RADIUS))
                {
                    newX = tx;
                    newY = ty;
                    break;
		}
            }
        }
        ghostX[i] = newX;
        ghostY[i] = newY;
    }
    drawAllGhosts();
}

int checkCollision()
{
    for (i = 0; i < GHOST_COUNT; i++)
    {
	if (abs(pacmanX - ghostX[i]) < (PACMAN_RADIUS + GHOST_RADIUS - 2) &&
            abs(pacmanY - ghostY[i]) < (PACMAN_RADIUS + GHOST_RADIUS - 2))
        {
            return 1;
        }
    }
    return 0;
}

// Updated centered win/lose screens
int showGameOver()
{
    int midX, midY;
    cleardevice();
    midX = getmaxx() / 2;
    midY = getmaxy() / 2;
    setcolor(RED);
    settextstyle(3, 0, 6);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(midX, midY, "YOU LOSE!");
    getch();
    return 1;
}

int showWinScreen()
{
    int midX, midY;
    cleardevice();
    midX = getmaxx() / 2;
    midY = getmaxy() / 2;
    setcolor(LIGHTGREEN);
    settextstyle(3, 0, 6);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(midX, midY, "YOU WIN!");
    getch();
    return 1;
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");
    srand(time(NULL));

    drawMaze();
    drawFood();
    updateHUD();
    drawPacman(pacmanX, pacmanY);
    drawAllGhosts();

    while (1)
    {
	int tempX = pacmanX, tempY = pacmanY;

        if (kbhit())
        {
            char ch = getch();
            if (ch == 0)
                ch = getch();

            switch (ch)
	    {
	    case 72: tempY -= PACMAN_SPEED; break;
	    case 80: tempY += PACMAN_SPEED; break;
	    case 75: tempX -= PACMAN_SPEED; break;
	    case 77: tempX += PACMAN_SPEED; break;
            case 27: closegraph(); return 0;
            }

            if (!isWall(tempX, tempY, PACMAN_RADIUS))
            {
                erasePacman(pacmanX, pacmanY);
                pacmanX = tempX;
                pacmanY = tempY;
                drawPacman(pacmanX, pacmanY);
                drawFood();
            }

            checkFood();

            if (checkCollision())
            {
                lives--;
                updateHUD();
                if (lives == 0)
                {
                    showGameOver();
                    break;
                }
                else
                {
                    resetPacman();
                }
            }

            if (allFoodEaten())
            {
                showWinScreen();
                break;
            }
        }

        delay(100);
        moveGhostsSmart();

        if (checkCollision())
        {
            lives--;
            updateHUD();
            if (lives == 0)
            {
                showGameOver();
                break;
            }
            else
            {
                resetPacman();
            }
        }

        if (allFoodEaten())
        {
            showWinScreen();
            break;
        }
    }

    getch();
    closegraph();
    return 0;
}
