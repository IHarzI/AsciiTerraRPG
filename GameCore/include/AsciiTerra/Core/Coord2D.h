#pragma once
namespace asct { namespace core {
struct Coord2D
{
    int x = 0;
    int y = 0;
    bool operator==(const Coord2D& other) const noexcept { return x == other.x && y == other.y; }
    bool operator!=(const Coord2D& other) const noexcept { return !(*this == other); }
};
} }
