#include "socd.hpp"
#include "constants.hpp"
#include <bitset>
// SOCD -> Neutral implementation only, other modes not supported for now

int socd_cleaner(std::bitset<4> pos) {
    // pass by value to modify whatever the bits are directly
    if (pos[dir::UP] == pos[dir::DOWN]) {
        pos.reset(dir::UP);
        pos.reset(dir::DOWN);
    }
    if (pos[dir::LEFT] == pos[dir::RIGHT]) {
        pos.reset(dir::LEFT);
        pos.reset(dir::RIGHT);
    }
    // map the positions to an {x, y} pair where x, y are in {-1, 0, 1} to map
    // into 1-9 integers numpad notation
    int x = static_cast<int>(pos[dir::RIGHT]) - static_cast<int>(pos[dir::LEFT]);
    int y = static_cast<int>(pos[dir::DOWN]) - static_cast<int>(pos[dir::UP]);
    //	|	(-1, -1)	(0, -1)		(1, -1)		|
    //	|	(-1, 0)		(0, 0)		(1, 0)		|
    //	|	(-1, 1)		(0, 1)		(1, 1)		|
    //
    //			|
    //			V
    //	|	7	8	9	|
    //	|	4	5	6	|
    //	|	1	2	3	|

    return (5 + x - (3 * y));
};
