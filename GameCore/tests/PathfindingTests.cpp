#include "AsciiTerra/AI/AStarPathfinder.h"
#include <cmath>
#include <cstdint>
#include <iostream>
namespace {
int failures=0;
void Check(bool ok,const char* name)
{
    if(!ok){++failures;std::cerr<<"[FAIL] "<<name<<'\n';}
    else std::cout<<"[PASS] "<<name<<'\n';
}
asct::ai::GridView Grid(int w,int h,const std::uint8_t* t,std::size_t n,const std::uint8_t* b,std::size_t bn)
{return {w,h,t,n,b,bn};}
void TestOpenDiagonal()
{
    const std::uint8_t tiles[25]={},blocked[]={1};
    const auto p=asct::ai::AStarPathfinder::FindPath(Grid(5,5,tiles,25,blocked,1),{0,0},{4,4});
    Check(p.Succeeded(),"open grid route");Check(p.nodes.size()==5,"diagonal node count");
    Check(std::fabs(p.totalCost-4.0f*1.41421356237f)<0.001f,"diagonal cost");
}
void TestObstacle()
{
    std::uint8_t tiles[25]={};for(int y=0;y<4;++y)tiles[y*5+2]=1;
    const std::uint8_t blocked[]={1};
    const auto p=asct::ai::AStarPathfinder::FindPath(Grid(5,5,tiles,25,blocked,1),{0,0},{4,0});
    Check(p.Succeeded(),"obstacle detour");
    bool crossed=false;for(const auto n:p.nodes)crossed=crossed||tiles[n.y*5+n.x]==1;
    Check(!crossed,"blocked tiles avoided");
}
void TestCorner()
{
    const std::uint8_t tiles[]={0,1,1,0},blocked[]={1};
    const auto p=asct::ai::AStarPathfinder::FindPath(Grid(2,2,tiles,4,blocked,1),{0,0},{1,1});
    Check(p.status==asct::ai::PathStatus::NoPath,"corner cutting prevented");
}
void TestInvalid()
{
    const std::uint8_t tiles[]={0,0,0,0},blocked[]={1};const auto g=Grid(2,2,tiles,4,blocked,1);
    Check(asct::ai::AStarPathfinder::FindPath(g,{-1,0},{1,1}).status==asct::ai::PathStatus::StartOutOfBounds,"out of bounds rejected");
    Check(asct::ai::AStarPathfinder::FindPath({}, {0,0},{1,1}).status==asct::ai::PathStatus::InvalidGrid,"invalid grid rejected");
}
void TestSame()
{
    const std::uint8_t tiles[]={0};const auto p=asct::ai::AStarPathfinder::FindPath(Grid(1,1,tiles,1,nullptr,0),{0,0},{0,0});
    Check(p.Succeeded()&&p.nodes.size()==1,"same start and goal");
}
}
int main()
{
    TestOpenDiagonal();TestObstacle();TestCorner();TestInvalid();TestSame();
    if(failures)std::cerr<<failures<<" test(s) failed.\n";else std::cout<<"All pathfinding tests passed.\n";
    return failures?1:0;
}
