#include <iostream.h>

#include <conio.h>		// For kbhit() and getch() #include <dos.h>	// For delay()
#include <stdlib.h> // For rand()



#define WIDTH 20

#define HEIGHT 20



int gameOver;

int x, y, fruitX, fruitY, score;

int tailX[100], tailY[100];	// Arrays to store snake body int nTail; // Length of the snake
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

Direction dir;



void Setup() { gameOver = 0; dir = STOP;
x = WIDTH / 2;
 
y = HEIGHT / 2;

fruitX = rand() % WIDTH; fruitY = rand() % HEIGHT; score = 0;
nTail = 0;

}



void Draw() { clrscr();
int i, j, k;

for (i = 0; i < WIDTH + 2; i++) cout << "#"; cout << endl;
for (i = 0; i < HEIGHT; i++) {

for (j = 0; j < WIDTH; j++) {

if (j == 0) cout << "#";



if (i == y && j == x)

cout << "O"; // Snake head else if (i == fruitY && j == fruitX)
cout << "*"; // Fruit else {
int print = 0;
 
for (k = 0; k < nTail; k++) {

if (tailX[k] == j && tailY[k] == i) { cout << "o";
print = 1;

}

}

if (!print) cout << " ";
}



if (j == WIDTH - 1) cout << "#";

}

cout << endl;

}



for (i = 0; i < WIDTH + 2; i++)

cout << "#";

cout << "\nScore: " << score << " Length: " << nTail << endl;

}



void Input() { if (kbhit()) {
 
switch (getch()) {

case 72: if (dir != DOWN) dir = UP; break; case 80: if (dir != UP) dir = DOWN; break; case 75: if (dir != RIGHT) dir = LEFT; break; case 77: if (dir != LEFT) dir = RIGHT; break; case 27: gameOver = 1; break; // Exit on ESC
}

}

}



void Logic() { int i;
int prevX = tailX[0], prevY = tailY[0]; int prev2X, prev2Y;
tailX[0] = x; tailY[0] = y;


for (i = 1; i < nTail; i++) { prev2X = tailX[i]; prev2Y = tailY[i]; tailX[i] = prevX; tailY[i] = prevY;
 
prevX = prev2X; prevY = prev2Y;
}

switch (dir) {

case LEFT: x--; break; case RIGHT: x++; break; case UP: y--; break;
case DOWN: y++; break;

}

if (x >= WIDTH || x < 0 || y >= HEIGHT || y < 0)

gameOver = 1;	// End game when snake hits the wall



for (i = 0; i < nTail; i++) {

if (tailX[i] == x && tailY[i] == y)

gameOver = 1;	// Collision with tail ends game

}

if (x == fruitX && y == fruitY) { score += 10;
fruitX = rand() % WIDTH; fruitY = rand() % HEIGHT; nTail++; // Increase snake length
}
 
}

void main() {

int speed = 120; // Adjusts game speed Setup();
while (!gameOver) { Draw();
Input();

Logic(); delay(speed);
}

cout << "\nGame Over! Final Score: " << score << endl; cout<<" Press ENTER to exit	";
while( getch() != 13 ) ;

}
