![Build](https://github.com/annt95/SS004_Git_Tetris/actions/workflows/build.yml/badge.svg)

# SS004 Git Tetris

Trò chơi xếp hình chạy trong terminal, phát triển từ mã C++ ban đầu.


## Thành viên nhóm

| Họ và tên            | MSSV     | GitHub                                         |
|----------------------|----------|------------------------------------------------|
| Ngô Thành An         | 26730083 | [annt95](https://github.com/annt95)            |
| Nguyễn Hữu Trương    | 26730143 | [26730143](https://github.com/26730143)        |
| Nguyễn Minh Tiến     | 26730137 | [UIT26730137](https://github.com/UIT26730137)  |
| Đặng Thị Phương Anh  | 26730085 | [26730085](https://github.com/26730085)        |
| Lê Châu Toàn         | 26730139 | [ctoanlc](https://github.com/ctoanlc)  |


## Yêu cầu

- Trình biên dịch hỗ trợ C++17.
- CMake 3.16 trở lên (tùy chọn nếu biên dịch trực tiếp).
- Terminal tương tác trên macOS, Linux hoặc Windows.

## Biên dịch và chạy

Với CMake:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Chạy `./build/tetris` trên macOS/Linux hoặc `build\Debug\tetris.exe` trên Windows
(đường dẫn có thể khác tùy cấu hình CMake).

Trên macOS/Linux cũng có thể biên dịch trực tiếp:

```sh
c++ -std=c++17 -Isrc src/main.cpp src/board.cpp -o tetris
./tetris
```

## Điều khiển

- `a`: sang trái; `d`: sang phải.
- `x`: di chuyển xuống một ô.
- `w`: xoay khối theo chiều kim đồng hồ; khối O giữ nguyên.
- `q`: thoát.

Khối tự rơi, bắt đầu mỗi 500 ms. Cứ xóa đủ 10 hàng thì lên 1 cấp độ và khối rơi
nhanh hơn 30 ms (nhanh nhất 100 ms). Điểm, cấp độ và số hàng đã xóa được hiển thị
dưới bảng. Trò chơi kết thúc khi không còn chỗ xuất hiện khối mới.

## Mô hình khối

Mỗi khối là một đối tượng dẫn xuất từ `Block`. Lời gọi ảo `rotate()` chọn cách xoay
theo loại khối; khối O không đổi hướng, còn các khối khác xoay ma trận 4x4.

```mermaid
classDiagram
	class Block {
		<<abstract>>
		-Shape shape_
		+rotate() void
		+shape() Shape
		+restoreShape(shape) void
	}
	Block <|-- IBlock
	Block <|-- OBlock
	Block <|-- TBlock
	Block <|-- SBlock
	Block <|-- ZBlock
	Block <|-- JBlock
	Block <|-- LBlock
```
