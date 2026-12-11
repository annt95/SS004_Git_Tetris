#pragma once

#include <array>
#include <memory>

class Block
{
public:
    using Shape = std::array<std::array<char, 4>, 4>;

    explicit Block(const Shape& shape) : shape_(shape) {}
    virtual ~Block() = default;

    virtual void rotate() = 0;

    const Shape& shape() const noexcept { return shape_; }
    void restoreShape(const Shape& shape) { shape_ = shape; }

protected:
    void rotateClockwise()
    {
        Shape rotated{};
        for (int row = 0; row < 4; ++row)
            for (int column = 0; column < 4; ++column)
                rotated[column][3 - row] = shape_[row][column];
        shape_ = rotated;
    }

private:
    Shape shape_;
};

class IBlock final : public Block
{
public:
    IBlock()
        : Block({{{{' ', 'I', ' ', ' '}},
                 {{' ', 'I', ' ', ' '}},
                 {{' ', 'I', ' ', ' '}},
                 {{' ', 'I', ' ', ' '}}}})
    {
    }

    void rotate() override { rotateClockwise(); }
};

class OBlock final : public Block
{
public:
    OBlock()
        : Block({{{{' ', ' ', ' ', ' '}},
                 {{' ', 'O', 'O', ' '}},
                 {{' ', 'O', 'O', ' '}},
                 {{' ', ' ', ' ', ' '}}}})
    {
    }

    void rotate() override {}
};

class TBlock final : public Block
{
public:
    TBlock()
        : Block({{{{' ', ' ', ' ', ' '}},
                 {{' ', 'T', ' ', ' '}},
                 {{'T', 'T', 'T', ' '}},
                 {{' ', ' ', ' ', ' '}}}})
    {
    }

    void rotate() override { rotateClockwise(); }
};

class SBlock final : public Block
{
public:
    SBlock()
        : Block({{{{' ', ' ', ' ', ' '}},
                 {{' ', 'S', 'S', ' '}},
                 {{'S', 'S', ' ', ' '}},
                 {{' ', ' ', ' ', ' '}}}})
    {
    }

    void rotate() override { rotateClockwise(); }
};

class ZBlock final : public Block
{
public:
    ZBlock()
        : Block({{{{' ', ' ', ' ', ' '}},
                 {{'Z', 'Z', ' ', ' '}},
                 {{' ', 'Z', 'Z', ' '}},
                 {{' ', ' ', ' ', ' '}}}})
    {
    }

    void rotate() override { rotateClockwise(); }
};

class JBlock final : public Block
{
public:
    JBlock()
        : Block({{{{' ', ' ', ' ', ' '}},
                 {{'J', ' ', ' ', ' '}},
                 {{'J', 'J', 'J', ' '}},
                 {{' ', ' ', ' ', ' '}}}})
    {
    }

    void rotate() override { rotateClockwise(); }
};

class LBlock final : public Block
{
public:
    LBlock()
        : Block({{{{' ', ' ', ' ', ' '}},
                 {{' ', ' ', 'L', ' '}},
                 {{'L', 'L', 'L', ' '}},
                 {{' ', ' ', ' ', ' '}}}})
    {
    }

    void rotate() override { rotateClockwise(); }
};

inline std::unique_ptr<Block> createBlock(int type)
{
    switch (type)
    {
    case 0:
        return std::make_unique<IBlock>();
    case 1:
        return std::make_unique<OBlock>();
    case 2:
        return std::make_unique<TBlock>();
    case 3:
        return std::make_unique<SBlock>();
    case 4:
        return std::make_unique<ZBlock>();
    case 5:
        return std::make_unique<JBlock>();
    default:
        return std::make_unique<LBlock>();
    }
}