#include "block.hpp"

#include <cassert>
#include <memory>

int main()
{
    std::unique_ptr<Block> iBlock = std::make_unique<IBlock>();
    iBlock->rotate();
    for (int column = 0; column < 4; ++column)
    {
        assert(iBlock->shape()[1][column] == 'I');
    }

    OBlock oBlock;
    const Block::Shape originalOShape = oBlock.shape();
    oBlock.rotate();
    assert(oBlock.shape() == originalOShape);

    std::unique_ptr<Block> tBlock = std::make_unique<TBlock>();
    tBlock->rotate();
    const Block::Shape expectedTShape = {{
        {{' ', 'T', ' ', ' '}},
        {{' ', 'T', 'T', ' '}},
        {{' ', 'T', ' ', ' '}},
        {{' ', ' ', ' ', ' '}}
    }};
    assert(tBlock->shape() == expectedTShape);
}