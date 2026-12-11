#include <iostream>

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

int x, y, b;
// char cur[4][4]; // khối đang rơi (bản sao của mẫu, xoay không làm hỏng mẫu)
char blocks[][4][4] = {
    {{' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '},
     {' ', 'I', ' ', ' '}}, // I
    {{' ', ' ', ' ', ' '},
     {' ', 'O', 'O', ' '},
     {' ', 'O', 'O', ' '},
     {' ', ' ', ' ', ' '}}, // O
    {{' ', ' ', ' ', ' '},
     {' ', 'T', ' ', ' '},
     {'T', 'T', 'T', ' '},
     {' ', ' ', ' ', ' '}}, // T
    {{' ', ' ', ' ', ' '},
     {' ', 'S', 'S', ' '},
     {'S', 'S', ' ', ' '},
     {' ', ' ', ' ', ' '}}, // S
    {{' ', ' ', ' ', ' '},
     {'Z', 'Z', ' ', ' '},
     {' ', 'Z', 'Z', ' '},
     {' ', ' ', ' ', ' '}}, // Z
    {{' ', ' ', ' ', ' '},
     {'J', ' ', ' ', ' '},
     {'J', 'J', 'J', ' '},
     {' ', ' ', ' ', ' '}}, // J
    {{' ', ' ', ' ', ' '},
     {' ', ' ', 'L', ' '},
     {'L', 'L', 'L', ' '},
     {' ', ' ', ' ', ' '}} // L
};

bool canMove(int dx, int dy)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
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
            if (blocks[b][i][j] != ' ')
                board[y + i][x + j] = blocks[b][i][j];
}
void boardDelBlock()
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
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
const char *getColor(char c)
{
    switch (c)
    {
    case 'I':
        return "\033[36m"; // cyan
    case 'O':
        return "\033[33m"; // vàng
    case 'T':
        return "\033[35m"; // tím
    case 'S':
        return "\033[32m"; // xanh lá
    case 'Z':
        return "\033[31m"; // đỏ
    case 'J':
        return "\033[34m"; // xanh dương
    case 'L':
        return "\033[37m"; // trắng
    default:
        return "";
    }
}
void draw(int tocDo)
{
    cout << "\033[H"; // đưa con trỏ về góc trên trái (Phần 2)
    cout << "=== TETRIS ===" << endl;
    cout << "a/d: trai/phai, x: xuong, q: thoat, p: tam dung" << endl;
    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++)
        {
            if (board[i][j] == '#')
                cout << "##"; // viền
            else if (board[i][j] == ' ')
                cout << "  "; // ô trống
            else
                cout << getColor(board[i][j]) << "[]" << "\033[0m"; // ô khối có màu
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

// ===== [XOAY KHỐI] =====

// Bản gốc của các khối. rotateBlock() xoay thẳng trên blocks[b] (để canMove,
// block2Board, boardDelBlock tự dùng hướng mới), nên phải khôi phục mẫu gốc
// trước khi sinh khối mới, nếu không khối sau sẽ xuất hiện theo hướng đã xoay.
static char blocksGoc[7][4][4];
static bool daLuuMauGoc = false;

// Lưu bản gốc 1 lần, gọi trước lần xoay đầu tiên (lúc đó blocks chưa bị đổi).
void luuMauGoc()
{
    if (daLuuMauGoc)
        return;
    memcpy(blocksGoc, blocks, sizeof(blocksGoc));
    daLuuMauGoc = true;
}
// Trả mọi khối về hướng ban đầu. Gọi ngay trước khi sinh khối mới.
void khoiPhucMau()
{
    if (daLuuMauGoc)
        memcpy(blocks, blocksGoc, sizeof(blocks));
}

// Xoay ma trận 4x4 một góc 90° theo chiều kim đồng hồ: src -> dst
void rotateMatrix90(const char src[4][4], char dst[4][4])
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            dst[j][3 - i] = src[i][j];
}

// Ma trận shape đặt tại (newX, newY) có hợp lệ không (không tràn biên, không đè khối khác).
// Gọi sau boardDelBlock() nên khối hiện tại không tự va chạm với chính nó.
bool canPlace(const char shape[4][4], int newX, int newY)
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
    luuMauGoc();
    char rotated[4][4];
    rotateMatrix90(blocks[b], rotated);

    const int kicks[] = {0, -1, 1, -2, 2};
    for (int k = 0; k < 5; k++)
    {
        int nx = x + kicks[k];
        if (canPlace(rotated, nx, y))
        {
            memcpy(blocks[b], rotated, sizeof(rotated));
            x = nx;
            return true;
        }
    }
    return false; // va chạm hết các trường hợp: giữ nguyên khối
}
// ===== Hết phần xoay khối =====

// ===== [TÍNH ĐIỂM] =====
struct GameStats
{
    int score = 0;
    int level = 1;
    int lines = 0;

    // Cộng điểm khi xóa hàng: 1/2/3/4 hàng = 100/300/500/800 * level.
    // Cứ 10 hàng đã xóa thì lên 1 level.
    void addLines(int soHangXoa)
    {
        if (soHangXoa <= 0)
            return;
        int diemHang = 0;
        switch (soHangXoa)
        {
        case 1:
            diemHang = 100;
            break;
        case 2:
            diemHang = 300;
            break;
        case 3:
            diemHang = 500;
            break;
        case 4:
            diemHang = 800;
            break;
        default:
            diemHang = 800;
            break;
        }
        score += diemHang * level;
        lines += soHangXoa;
        level = lines / 10 + 1;
    }

    // Cộng điểm thưởng khi hard drop (2 điểm mỗi ô rơi thẳng xuống).
    void addHardDrop(int soO)
    {
        if (soO > 0)
            score += soO * 2;
    }
};
GameStats gameStats;
// ===== Hết phần tính điểm =====

// ===== [HARD DROP] =====
// Cho khối đang rơi xuống thẳng đáy. Trả về số ô đã rơi.
// Gọi sau boardDelBlock() (đầu vòng lặp) nên khối không tự va chạm với chính nó.
int hardDrop()
{
    int soO = 0;
    while (canMove(0, 1))
    {
        y++;
        soO++;
    }
    gameStats.addHardDrop(soO);
    return soO;
}
// ===== Hết phần hard drop =====

// Sinh khối mới ở trên cùng, trả về false nếu chỗ sinh đã bị chiếm (game over)
bool spawnBlock()
{
    x = 5;
    y = 0;
    b = rand() % 7;
    if (b == 0)
        y = 1; // khối I có ô ở hàng 0 của mẫu, để y = 0 sẽ đè lên viền trên
    return canMove(0, 0);
}
// ===== [TẠM DỪNG] =====
// Vẽ khung PAUSED đè lên giữa ô chơi. Dòng 1-2 là tiêu đề, bảng bắt đầu từ dòng 3;
// mỗi ô rộng 2 ký tự nên lòng bảng (bỏ viền) là cột 3..28 (26 ký tự).
void veKhungTamDung()
{
    const int dongDau = 9, cotTrai = 3, rong = 26, soDong = 7;
    for (int d = 0; d < soDong; d++) // xóa nền để khối phía sau không lẫn vào chữ
    {
        cout << "\033[" << dongDau + d << ";" << cotTrai << "H";
        for (int k = 0; k < rong; k++)
            cout << ' ';
    }
    cout << "\033[" << dongDau + 1 << ";9H\033[1;36m||  PAUSED  ||\033[0m";
    cout << "\033[" << dongDau + 2 << ";8H----------------";
    cout << "\033[" << dongDau + 4 << ";10H\033[1;36mP\033[0m  Tiep tuc";
    cout << "\033[" << dongDau + 5 << ";10H\033[1;36mQ\033[0m  Thoat";
    cout << "\033[25;1H" << flush;
}

// Dừng game cho tới khi bấm P lần nữa (tiếp tục) hoặc q (thoát).
bool tamDung(int tocDo)
{
    block2Board();
    draw(tocDo);
    veKhungTamDung();
    bool thoat = false;
    while (true)
    {
        if (coPhimNhan())
        {
            char k = docPhim();
            if (k == 'p' || k == 'P')
                break;
            if (k == 'q' || k == 'Q')
            {
                thoat = true;
                break;
            }
            // phím khác: bỏ qua, không cho di chuyển/xoay khi đang dừng
        }
        else
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    boardDelBlock(); // trả về trạng thái đầu vòng lặp; draw() tiếp theo sẽ vẽ đè xóa khung PAUSED
    return thoat;
}
// ===== Hết phần tạm dừng =====

int main()
{
    batCheDoRaw();
    srand(time(0));
    initBoard();
    spawnBlock();
    int tocDo = 500;
    cout << "\033[2J"; // xóa màn hình 1 lần đầu
    bool gameOver = false;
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
            if (c == ' ')
            {
                hardDrop();
                break;
            } // [HARD DROP] Space
            if (c == 'q')
                break;
            if (c == 'p' || c == 'P')
            {
                if (tamDung(tocDo)) // [TẠM DỪNG]
                {
                    c = 'q'; // thoát: để đoạn `if (c == 'q') break;` bên dưới thoát vòng lặp game
                    break;
                }
            }
        }
        if (c == 'q')
            break; // thoát vòng lặp game
        if (canMove(0, 1))
            y++;
        else
        {
            block2Board();
            int soHangXoa = removeLine();
            gameStats.addLines(soHangXoa);
            tocDo -= 30 * soHangXoa;
            if (tocDo < 100)
                tocDo = 100;
            khoiPhucMau(); // Trả lại hướng gốc cho mảng blocks trước khi sinh khối mới
            if (!spawnBlock())
            {
                gameOver = true;
                break;
            }
        }
        block2Board();
        draw(tocDo);
        cout << "Score: " << gameStats.score
             << "   Level: " << gameStats.level
             << "   Lines: " << gameStats.lines << "    " << endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(tocDo));
    }
    if (gameOver)
    {
        cout << "\033[2J\033[H";
        cout << "=== GAME OVER ===" << endl;
        cout << "Score: " << gameStats.score << endl;
        cout << "Level: " << gameStats.level << endl;
        cout << "Lines: " << gameStats.lines << endl;
        cout << "Nhan phim bat ky de thoat..." << endl;
        cout.flush();
        while (coPhimNhan() && docPhim() != 0)
        {
        }
        docPhim();
    }
    return 0;
}