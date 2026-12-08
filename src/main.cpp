#include <iostream>
#include <conio.h>
#include <thread>
#include <chrono>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
char blocks[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}}, //I
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}}, //O
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}}, //T
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}}, //S
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}}, //Z
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}}, //J
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}  //L
};
bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
void draw(){
    system("cls");

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) cout<<board[i][j];
}

// Kiểm tra ma trận sau khi xoay
bool canPlace(const char shape[4][4], int newX, int newY) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (shape[i][j] != ' ') {
                int xt = newX + j;
                int yt = newY + i;

                if (xt < 1 || xt >= W - 1 ||
                    yt < 1 || yt >= H - 1)
                    return false;

                if (board[yt][xt] != ' ')
                    return false;
            }
        }
    }
    return true;
}

void rotateBlock() {
    char rotated[4][4];

    // Xoay ma trận
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            rotated[j][3 - i] = blocks[b][i][j];
        }
    }

    int newX = x;

    // Thử xoay tại vị trí hiện tại
    if (canPlace(rotated, x, y)) {
        // Giu nguyen vi tri
    }
    // Dịch sang trái nếu va chạm
    else if (canPlace(rotated, x - 1, y)) {
        newX = x - 1;
    }
    // Dịch sang phải nếu va chạm
    else if (canPlace(rotated, x + 1, y)) {
        newX = x + 1;
    }
    // Không xoay
    else {
        return;
    }

    // Cập nhật ma trận
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            blocks[b][i][j] = rotated[i][j];
        }
    }

    x = newX;
}

int main()
{
    srand(time(0));
    x = 5; y = 0; b = rand() % 7;
    initBoard();
    while (1){
        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'w') rotateBlock(); // xoay khối
            if (c == 'q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            // TODO: removeLine (Trương)
            x = 5; y = 0; b = rand() % 7;
        }
        block2Board();
        draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    return 0;
}