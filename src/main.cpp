#include <iostream>
#include <memory>
#include "block.hpp"

// ===== Đọc phím đa nền tảng =====
// coPhimNhan(): trả về true nếu đang có phím chờ đọc (không chặn).
// docPhim():    đọc 1 phím (1 byte) đã nhấn.
// batCheDoRaw(): chuẩn bị terminal để đọc phím ngay, gọi 1 lần đầu main().
#ifdef _WIN32
#include <conio.h>
#include <thread>
#include <chrono>
#include <windows.h>

// Windows: console đã đọc phím ngay, không cần làm gì.
void batCheDoRaw()
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}
bool coPhimNhan() { return _kbhit() != 0; }
char docPhim() { return (char)_getch(); }

#else
#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>

static struct termios termiosCu; // cài đặt terminal ban đầu
static bool daLuuTermios = false;

// Trả terminal về như cũ (có lại ECHO, chờ Enter...).
void khoiPhucTerminal()
{
    if (daLuuTermios)
        tcsetattr(STDIN_FILENO, TCSANOW, &termiosCu);
}
// Linux/macOS: tắt ICANON (không chờ Enter) và ECHO (không in phím ra màn hình).
// Đăng ký khoiPhucTerminal() bằng atexit() để terminal được trả lại
// cả khi thoát game bằng phím q (return từ main) hay exit().
void batCheDoRaw()
{
    if (tcgetattr(STDIN_FILENO, &termiosCu) != 0)
        return; // không phải terminal
    daLuuTermios = true;
    atexit(khoiPhucTerminal);
    struct termios moi = termiosCu;
    moi.c_lflag &= ~(ICANON | ECHO);
    moi.c_cc[VMIN] = 1;
    moi.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &moi);
}
// Kiểm tra STDIN có dữ liệu chưa bằng select() với timeout 0 (không chặn).
bool coPhimNhan()
{
    fd_set tap;
    FD_ZERO(&tap);
    FD_SET(STDIN_FILENO, &tap);
    struct timeval cho = {0, 0};
    return select(STDIN_FILENO + 1, &tap, NULL, NULL, &cho) > 0;
}
char docPhim()
{
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) != 1)
        return 0;
    return c;
}
#endif
// ===== Hết phần đọc phím =====

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y;
std::unique_ptr<Block> block;

bool canMove(int dx, int dy)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (block->shape()[i][j] != ' ')
            {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1)
                    return false;
                if (board[yt][xt] != ' ')
                    return false;
            }
    return true;
}
void block2Board()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (block->shape()[i][j] != ' ')
                board[y + i][x + j] = block->shape()[i][j];
}
void boardDelBlock()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (block->shape()[i][j] != ' ')
                board[y + i][x + j] = ' ';
}
void initBoard()
{
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1)
                board[i][j] = '#';
            else
                board[i][j] = ' ';
}
void draw(int tocDo)
{
    cout << "\033[H"; // đưa con trỏ về góc trên trái (Phần 2)
    cout << "=== TETRIS ===" << endl;
    cout << "a/d: trai/phai, x: xuong, q: thoat" << endl;
    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++)
        {
            if (board[i][j] == '#')
                cout << "##"; // viền
            else if (board[i][j] == ' ')
                cout << "  "; // ô trống
            else
                cout << "[]"; // ô khối
        }
        cout << "Cap do: " << (500 - tocDo) / 30 + 1 << endl;
}
int removeLine()
{
    int cnt = 0;
    for (int i = H - 2; i > 0; i--)
    {
        bool full = true;
        for (int j = 1; j < W - 1; j++)
            if (board[i][j] == ' ')
            {
                full = false;
                break;
            }
        if (!full)
            continue;
        // dich cac hang ben tren xuong, khong lay hang 0 vi la vien
        for (int ii = i; ii > 1; ii--)
            for (int j = 1; j < W - 1; j++)
                board[ii][j] = board[ii - 1][j];
        for (int j = 1; j < W - 1; j++)
            board[1][j] = ' ';
        cnt++;
        i++;
    }
    return cnt;
}

// Ma trận shape đặt tại (newX, newY) có hợp lệ không (không tràn biên, không đè khối khác).
// Gọi sau boardDelBlock() nên khối hiện tại không tự va chạm với chính nó.
bool canPlace(const Block::Shape& shape, int newX, int newY)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (shape[i][j] != ' ')
            {
                int xt = newX + j;
                int yt = newY + i;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1)
                    return false;
                if (board[yt][xt] != ' ')
                    return false;
            }
    return true;
}

// Xoay khối hiện tại. Thử: tại chỗ -> trái/phải 1 ô -> trái/phải 2 ô (wall kick) -> bỏ qua.
// Dịch 2 ô cần cho khối I: nằm dọc sát tường phải thì phải lùi 2 ô mới xoay ngang được.
bool rotateBlock()
{
    const Block::Shape originalShape = block->shape();
    block->rotate();

    const int kicks[] = {0, -1, 1, -2, 2};
    for (int k = 0; k < 5; k++)
    {
        int nx = x + kicks[k];
        if (canPlace(block->shape(), nx, y))
        {
            x = nx;
            return true;
        }
    }
    block->restoreShape(originalShape);
    return false; // va chạm hết các trường hợp: giữ nguyên khối
}
// ===== Hết phần xoay khối =====
int main()
{
    batCheDoRaw();
    srand(time(0));
    x = 5;
    y = 0;
    block = createBlock(rand() % 7);
    initBoard();
    int tocDo = 500;
    cout << "\033[2J"; // xóa màn hình 1 lần đầu
    while (1)
    {
        boardDelBlock();
        // Đọc và xử lý hết các phím đang chờ trong nhịp này để bấm nhanh không bị mất phím.
        char c = 0;
        while (coPhimNhan())
        {
            c = docPhim();
            if (c == 'a' && canMove(-1, 0))
                x--;
            if (c == 'd' && canMove(1, 0))
                x++;
            if (c == 'x' && canMove(0, 1))
                y++;
            if (c == 'w' || c == 'W' || c == 'u' || c == 'U')
                rotateBlock(); // [XOAY KHỐI] cả khi bật Caps Lock
            if (c == 'q')
                break;
        }
        if (c == 'q')
            break; // thoát vòng lặp game
        if (canMove(0, 1))
            y++;
        else
        {
            block2Board();
            int soHangXoa = removeLine();
            tocDo -= 30 * soHangXoa;
            if (tocDo < 100)
                tocDo = 100;
            block = createBlock(rand() % 7);
            x = 5;
            y = 0;
        }
        block2Board();
        draw(tocDo);
        std::this_thread::sleep_for(std::chrono::milliseconds(tocDo));
    }
    return 0;
}