#include "AsciiTerra/AI/AStarPathfinder.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
namespace asct { namespace ai { namespace {
const std::size_t InvalidIndex = std::numeric_limits<std::size_t>::max();
const float DiagonalCost = 1.41421356237f;
const float CostEpsilon = 0.00001f;
struct OpenNode { std::size_t index; float g; float h; float f; std::size_t order; };
struct OpenNodeCompare
{
    bool operator()(const OpenNode& a, const OpenNode& b) const noexcept
    {
        if (a.f != b.f) return a.f > b.f;
        if (a.h != b.h) return a.h > b.h;
        return a.order > b.order;
    }
};
std::size_t ToIndex(core::Coord2D p, int width)
{
    return static_cast<std::size_t>(p.y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(p.x);
}
float Heuristic(core::Coord2D a, core::Coord2D b, bool diagonal)
{
    const int dx = std::abs(b.x - a.x), dy = std::abs(b.y - a.y);
    if (!diagonal) return static_cast<float>(dx + dy);
    const int diagonalSteps = (std::min)(dx, dy);
    return diagonalSteps * DiagonalCost + ((std::max)(dx, dy) - diagonalSteps);
}
} // namespace
bool GridView::IsInside(core::Coord2D p) const noexcept
{
    return p.x >= 0 && p.y >= 0 && p.x < width && p.y < height;
}
bool GridView::IsWalkable(core::Coord2D p) const noexcept
{
    if (!IsInside(p) || tileIds == nullptr) return false;
    const std::size_t index = ToIndex(p, width);
    if (index >= tileCount) return false;
    const std::uint8_t id = tileIds[index];
    for (std::size_t i = 0; i < blockedTileCount; ++i)
        if (blockedTileIds != nullptr && blockedTileIds[i] == id) return false;
    return true;
}
bool GridView::IsValid() const noexcept
{
    if (width <= 0 || height <= 0 || tileIds == nullptr) return false;
    const std::size_t w = static_cast<std::size_t>(width), h = static_cast<std::size_t>(height);
    if (w > std::numeric_limits<std::size_t>::max() / h) return false;
    return tileCount >= w * h && (blockedTileCount == 0 || blockedTileIds != nullptr);
}
PathResult AStarPathfinder::FindPath(const GridView& grid, core::Coord2D start, core::Coord2D goal, const PathOptions& options)
{
    PathResult result;
    if (!grid.IsValid()) { result.status = PathStatus::InvalidGrid; return result; }
    if (!grid.IsInside(start)) { result.status = PathStatus::StartOutOfBounds; return result; }
    if (!grid.IsInside(goal)) { result.status = PathStatus::GoalOutOfBounds; return result; }
    if (!grid.IsWalkable(start)) { result.status = PathStatus::StartBlocked; return result; }
    if (!grid.IsWalkable(goal)) { result.status = PathStatus::GoalBlocked; return result; }

    const std::size_t count = static_cast<std::size_t>(grid.width) * static_cast<std::size_t>(grid.height);
    const std::size_t startIndex = ToIndex(start, grid.width), goalIndex = ToIndex(goal, grid.width);
    if (startIndex == goalIndex) { result.status = PathStatus::Found; result.nodes.push_back(start); return result; }

    std::vector<float> costs(count, std::numeric_limits<float>::infinity());
    std::vector<std::size_t> parents(count, InvalidIndex);
    std::vector<bool> closed(count, false);
    std::priority_queue<OpenNode, std::vector<OpenNode>, OpenNodeCompare> open;
    std::size_t order = 0;
    costs[startIndex] = 0.0f;
    const float h = Heuristic(start, goal, options.allowDiagonal);
    open.push({startIndex, 0.0f, h, h, order++});
    static const int directions[8][2] = {{-1,-1},{0,-1},{1,-1},{-1,0},{1,0},{-1,1},{0,1},{1,1}};

    bool reached = false;
    while (!open.empty())
    {
        const OpenNode current = open.top(); open.pop();
        if (current.g > costs[current.index] + CostEpsilon || closed[current.index]) continue;
        if (current.index == goalIndex) { reached = true; break; }
        closed[current.index] = true; ++result.expandedNodes;
        const core::Coord2D p{
            static_cast<int>(current.index % static_cast<std::size_t>(grid.width)),
            static_cast<int>(current.index / static_cast<std::size_t>(grid.width))
        };
        for (const auto& d : directions)
        {
            const int dx=d[0], dy=d[1]; const bool diagonal=dx!=0&&dy!=0;
            if (diagonal && !options.allowDiagonal) continue;
            const core::Coord2D next{p.x+dx,p.y+dy};
            if (!grid.IsWalkable(next)) continue;
            if (diagonal && options.preventCornerCutting
                && (!grid.IsWalkable({p.x+dx,p.y}) || !grid.IsWalkable({p.x,p.y+dy}))) continue;
            const std::size_t nextIndex=ToIndex(next,grid.width);
            if (closed[nextIndex]) continue;
            const float nextCost=current.g+(diagonal?DiagonalCost:1.0f);
            if (nextCost+CostEpsilon>=costs[nextIndex]) continue;
            costs[nextIndex]=nextCost; parents[nextIndex]=current.index;
            const float nextH=Heuristic(next,goal,options.allowDiagonal);
            open.push({nextIndex,nextCost,nextH,nextCost+nextH,order++});
        }
    }
    if (!reached) { result.status=PathStatus::NoPath; return result; }
    std::size_t index=goalIndex;
    for (std::size_t step=0;index!=InvalidIndex&&step<count;++step)
    {
        result.nodes.push_back({
            static_cast<int>(index%static_cast<std::size_t>(grid.width)),
            static_cast<int>(index/static_cast<std::size_t>(grid.width))
        });
        if(index==startIndex) break;
        index=parents[index];
    }
    if(result.nodes.empty()||result.nodes.back()!=start)
    {
        result.nodes.clear(); result.status=PathStatus::NoPath; return result;
    }
    std::reverse(result.nodes.begin(),result.nodes.end());
    result.totalCost=costs[goalIndex]; result.status=PathStatus::Found;
    return result;
}
} } // namespace asct::ai
