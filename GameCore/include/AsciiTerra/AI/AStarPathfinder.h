#pragma once
#include "AsciiTerra/Core/Coord2D.h"
#include <cstddef>
#include <cstdint>
#include <vector>
namespace asct { namespace ai {
struct GridView
{
    int width = 0;
    int height = 0;
    const std::uint8_t* tileIds = nullptr;
    std::size_t tileCount = 0;
    const std::uint8_t* blockedTileIds = nullptr;
    std::size_t blockedTileCount = 0;
    bool IsInside(core::Coord2D position) const noexcept;
    bool IsWalkable(core::Coord2D position) const noexcept;
    bool IsValid() const noexcept;
};
enum class PathStatus { Found, InvalidGrid, StartOutOfBounds, GoalOutOfBounds, StartBlocked, GoalBlocked, NoPath };
struct PathOptions { bool allowDiagonal = true; bool preventCornerCutting = true; };
struct PathResult
{
    PathStatus status = PathStatus::NoPath;
    std::vector<core::Coord2D> nodes;
    float totalCost = 0.0f;
    std::size_t expandedNodes = 0;
    bool Succeeded() const noexcept { return status == PathStatus::Found; }
    explicit operator bool() const noexcept { return Succeeded(); }
};
class AStarPathfinder
{
public:
    static PathResult FindPath(const GridView& grid, core::Coord2D start, core::Coord2D goal,
        const PathOptions& options = PathOptions{});
};
} }
