#include <bits/stdc++.h>
#include <windows.h>
#include <unistd.h>
#include <conio.h>
using namespace std;
bool gameOver;
const int width = 40;
const int height = 15;
int x, y, fruitX, fruitY, score;

enum eDirection {STOP = 0, LEFT, RIGHT, UP, DOWN};
eDirection dir;

int tailX[100];
int tailY[100];
int ntail;

void Setup() {
    gameOver = false;
    dir = STOP;
    x = width/2;
    y = height/2;
    srand(time(0));
    do {
        fruitX = rand()%(width-2)+1;
        fruitY = rand()%(height-2)+1;
    } while (x == fruitX && y == fruitY);
    score = 0;
    ntail = 0;
}

void Draw() {
    system("cls");
    for (int i=0; i<height; i++) {
        for (int j=0; j<width; j++) {
            if (i == 0 || i == height-1) cout << "#";
            else if (j == 0 || j == width-1) cout << "#";
            else if (i == y && j == x) {
                cout << "O";
            }
            else if (i == fruitY && j == fruitX) {
                cout << "F";
            }
            else {
                bool printTail = false;
                for (int k=0; k<ntail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        cout << 'o';
                        printTail = true;
                        break;
                    }
                }
                if (!printTail) cout << " ";
            }
        }
        cout << endl;
    }
    cout << "Score: " << score << endl;
}

void Input() {
    if (_kbhit()) {
        switch(_getch()) {
            case 'a':
                dir = LEFT;
                break;
            case 'w':
                dir = UP;
                break;
            case 's':
                dir = DOWN;
                break;
            case 'd':
                dir = RIGHT;
                break;
            case 'x':
                gameOver = true;
                break;
        }
    }
}

void Logic() {
    int prevX = x;
    int prevY = y;

    for (int i=ntail-1; i>0 ;i--) {
        tailX[i] = tailX[i-1];
        tailY[i] = tailY[i-1];
    }
    if (ntail > 0) {
        tailX[0] = prevX;
        tailY[0] = prevY;
    }
    switch (dir) {
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        default:
            break;        
    }
    if (x == 0 || x == width-1 || y == 0 || y == height-1) {
        gameOver = true;
        cout << "Game Over" << endl;
    }

    for (int i=0; i<ntail; i++) {
        if (x == tailX[i] && y == tailY[i]) {
            gameOver = true;
        }
    }

    if (x == fruitX && y == fruitY) {
        score += 10;
        do {
            fruitX = rand()%(width-2)+1;
            fruitY = rand()%(height-2)+1;
        } while (x == fruitX && y == fruitY);
        ntail++;

    }
}

int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(100);
    }
    return 0;
}