#include<bits/stdc++.h>
#include<conio.h>
#include<windows.h>
using namespace std;

const int WIDTH = 30;
const int HEIGHT = 20;

struct snakenode{
    int x,y;
    snakenode* next;
    snakenode(int x,int y){
        this->x=x;
        this->y=y;
        next=NULL;
    }
};

class snake{
    public:
    snakenode* head;
    int length=1;
    snake(int startx,int starty){
        head=new snakenode(startx,starty);
    }
    void movehead(int dx,int dy){
        snakenode* newhead=new snakenode(head->x+dx,head->y+dy);
        newhead->next=head;
        head=newhead;
        length++;
    }
    void removetail(){
        snakenode* temp=head;
        if(temp->next==NULL){
            delete head;
            head=NULL;
            length--;
            return;
        }
        while(temp->next->next!=NULL){
            temp=temp->next;
        }
        delete temp->next;
        temp->next=NULL;
        length--;
    }
    bool occupies(int x, int y, bool skipHead = false) {
        snakenode* temp = head;
        if (skipHead) temp = temp->next;
        while (temp != NULL) {
            if (temp->x == x && temp->y == y) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    bool checkWallCollision(int width, int height) {
        if (head->x < 0 || head->x >= width || head->y < 0 || head->y >= height) {
            return true;
        }
        return false;
    }
    void wrapAround(int width, int height) {
        if (head->x < 0) head->x = width - 1;
        else if (head->x >= width) head->x = 0;

        if (head->y < 0) head->y = height - 1;
        else if (head->y >= height) head->y = 0;
    }
    ~snake() {
        snakenode* current = head;
        while (current != NULL) {
            snakenode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

void handleInput(int &dx, int &dy) {
    if (_kbhit()) {
        char key = _getch();
        switch (tolower(key)) {
            case 'w': if (dy != 1) { dx = 0; dy = -1; } break;
            case 's': if (dy != -1) { dx = 0; dy = 1; } break;
            case 'a': if (dx != 1) { dx = -1; dy = 0; } break;
            case 'd': if (dx != -1) { dx = 1; dy = 0; } break;
        }
    }
}


int foodX, foodY;

void spawnFood(snake &s) {
    do {
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
    } while (s.occupies(foodX, foodY)); 
}

void draw(snake &s, int score) {
    system("cls");

    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << "\n";

    for (int y = 0; y < HEIGHT; y++) {
        cout << "#";
        for (int x = 0; x < WIDTH; x++) {
            if (x == s.head->x && y == s.head->y)
                cout << "O";
            else if (s.occupies(x, y, true))
                cout << "o";
            else if (x == foodX && y == foodY)
                cout << "F";
            else
                cout << " ";
        }
        cout << "#\n";
    }

    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << "\n";

    cout << "Score: " << score << "   (W/A/S/D to move)\n";
}

int main(){
    srand((unsigned)time(0));

    int choice;
    cout << "Welcome to the game!\n";
    cout << "Enter the difficulty level\n1.Easy\n2.Hard\n";
    cin >> choice;
    if (choice != 1 && choice != 2) {
        cout << "Invalid choice. Defaulting to Easy mode.\n";
        choice = 1;
    }

    snake s(WIDTH / 2, HEIGHT / 2);
    bool gameOver = false;
    int dx = 0, dy = 0;
    int score = 0;

    spawnFood(s);

    while (!gameOver) {
        handleInput(dx, dy);

        if (dx != 0 || dy != 0) {
            s.movehead(dx, dy);

           
            if (choice == 1) {
                s.wrapAround(WIDTH, HEIGHT);
            } else {
                if (s.checkWallCollision(WIDTH, HEIGHT)) {
                    gameOver = true;
                }
            }

            // Step 3b: self-collision check (skip head itself)
            if (!gameOver && s.occupies(s.head->x, s.head->y, true)) {
                gameOver = true;
            }

            // Step 4: food check
            if (!gameOver) {
                if (s.head->x == foodX && s.head->y == foodY) {
                    score += 10;
                    spawnFood(s);       
                } else {
                    s.removetail();     
                }
            }
        }

        if (!gameOver) draw(s, score);

        Sleep(150);
    }

    cout << "\nGame Over! Final Score: " << score << "\n";
    return 0;
}