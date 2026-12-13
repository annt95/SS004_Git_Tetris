// CI build bằng Release nên có NDEBUG, phải bỏ đi thì assert mới chạy
#undef NDEBUG
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

// Các hàm của bảng đang nằm chung trong main.cpp nên include thẳng vào,
// đổi tên main của game để không trùng với main của file test.
#define main game_main
#include "main.cpp"
#undef main

// Lấp đầy hàng i (chỉ phần bên trong viền)
void lapHang(int i)
{
    for (int j = 1; j < W - 1; j++)
        board[i][j] = 'X';
}

// Hàng i có phải toàn ô trống (trừ 2 cột viền) không
bool hangTrong(int i)
{
    for (int j = 1; j < W - 1; j++)
        if (board[i][j] != ' ')
            return false;
    return board[i][0] == '#' && board[i][W - 1] == '#';
}

void kiemTraVien()
{
    for (int j = 0; j < W; j++)
    {
        assert(board[0][j] == '#');
        assert(board[H - 1][j] == '#');
    }
    for (int i = 0; i < H; i++)
    {
        assert(board[i][0] == '#');
        assert(board[i][W - 1] == '#');
    }
}

// Khối O có ô ở cột x+1, x+2 và hàng y+1, y+2
void testKhongRaKhoiBien()
{
    initBoard();
    block = createBlock(1);

    x = 0; y = 5; // sát tường trái
    assert(canMove(0, 0));
    assert(!canMove(-1, 0));

    x = W - 4; y = 5; // sát tường phải
    assert(canMove(0, 0));
    assert(!canMove(1, 0));

    x = 5; y = H - 4; // nằm trên đáy
    assert(canMove(0, 0));
    assert(!canMove(0, 1));

    // khối I nằm dọc ở cột x+1, thử cho đi qua trái hết cỡ
    block = createBlock(0);
    x = 5; y = 1;
    int buoc = 0;
    while (canMove(-1, 0))
    {
        x--;
        buoc++;
    }
    assert(x + 1 == 1); // dừng ở cột 1, không đè lên viền
    assert(buoc == 5);
}

void testKhongDeKhoiKhac()
{
    initBoard();
    block = createBlock(1);
    x = 5; y = 5; // khối O chiếm hàng 6-7, cột 6-7
    assert(canMove(0, 1));

    board[8][6] = 'X'; // ngay bên dưới
    assert(!canMove(0, 1));

    board[6][8] = 'X'; // ngay bên phải
    assert(!canMove(1, 0));

    board[7][5] = 'X'; // ngay bên trái
    assert(!canMove(-1, 0));

    // khối đã khóa xuống bảng thì khối mới cũng không đè lên được
    initBoard();
    x = 5; y = H - 4;
    block2Board();
    y = H - 6;
    assert(!canMove(0, 1));
}

void testXoa1Hang()
{
    initBoard();
    lapHang(H - 2);
    board[H - 3][4] = 'A'; // ô lẻ phía trên hàng đầy
    assert(removeLine() == 1);
    assert(board[H - 2][4] == 'A'); // rơi xuống 1 hàng
    assert(hangTrong(H - 3));
    assert(hangTrong(1));
    kiemTraVien();
}

void testXoaNhieuHang()
{
    // 2 và 4 hàng liền nhau
    int soHang[] = {2, 4};
    for (int n : soHang)
    {
        initBoard();
        for (int k = 0; k < n; k++)
            lapHang(H - 2 - k);
        board[H - 2 - n][3] = 'B';
        assert(removeLine() == n);
        assert(board[H - 2][3] == 'B');
        for (int i = 1; i < H - 2; i++)
            assert(hangTrong(i));
        kiemTraVien();
    }

    // 2 hàng đầy không liền nhau, ở giữa là hàng chưa đầy
    initBoard();
    lapHang(H - 2);
    board[H - 3][5] = 'P';
    lapHang(H - 4);
    board[H - 5][2] = 'Q';
    assert(removeLine() == 2);
    assert(board[H - 2][5] == 'P');
    assert(board[H - 3][2] == 'Q');
    kiemTraVien();

    // không có hàng nào đầy
    initBoard();
    lapHang(H - 2);
    board[H - 2][7] = ' ';
    assert(removeLine() == 0);
    assert(board[H - 2][1] == 'X');
}

void testGameOver()
{
    srand(1);

    // bảng trống thì loại khối nào cũng sinh được
    initBoard();
    for (int k = 0; k < 200; k++)
        assert(spawnBlock());

    // bảng đầy (không có hàng nào trống) thì sinh khối mới là game over
    initBoard();
    for (int i = 1; i < H - 1; i++)
    {
        lapHang(i);
        board[i][1] = ' '; // chừa 1 ô để không bị xóa hàng
    }
    for (int k = 0; k < 200; k++)
        assert(!spawnBlock());

    // chỉ 4 hàng trên cùng bị chiếm cũng là game over
    initBoard();
    for (int i = 1; i <= 4; i++)
        lapHang(i);
    for (int k = 0; k < 200; k++)
        assert(!spawnBlock());
}

int main()
{
    testKhongRaKhoiBien();
    testKhongDeKhoiKhac();
    testXoa1Hang();
    testXoaNhieuHang();
    testGameOver();
    printf("board_tests: tat ca deu dung\n");
    return 0;
}
