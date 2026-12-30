#include "game.hpp"
#include <iostream>
#include <cmath>

#define REQUIRE(x) do { if (!(x)) { std::cerr << "FAIL line " << __LINE__ << '\n'; return 1; } } while(false)

int main() {
    using namespace ora;
    REQUIRE(hour_angle({12,0}) == 0.0);
    REQUIRE(hour_angle({3,30}) == 105.0);
    REQUIRE(minute_angle({9,59}) == 354.0);
    REQUIRE(format({12,5}) == L"12:05");
    REQUIRE(!parse(L"",1,12) && !parse(L"13",1,12) && !parse(L"-1",1,12) && !parse(L"1 ",1,12));
    REQUIRE(!parse(L"60",0,59) && parse(L"00",0,59) == 0 && parse(L"09",1,12) == 9);
    Game g(42);
    auto t = g.question();
    REQUIRE(g.check(L"99", L"00") == Answer::Invalid);
    REQUIRE(g.total() == 0 && !g.answered());
    REQUIRE(g.check(std::to_wstring(t.hour),std::to_wstring(t.minute)) == Answer::Correct);
    REQUIRE(g.total() == 1 && g.correct() == 1 && g.answered());
    REQUIRE(g.check(L"12",L"00") == Answer::AlreadyAnswered && g.total() == 1);
    g.next();
    REQUIRE(!(g.question() == t) && !g.answered());
    t = g.question();
    REQUIRE(g.check(std::to_wstring(t.hour),std::to_wstring((t.minute+1)%60)) == Answer::Incorrect);
    REQUIRE(g.total() == 2 && g.correct() == 1);
    bool seen[12][60] = {};
    for(int i=0;i<10000;++i) {
        auto old=g.question(); g.next(); auto now=g.question();
        REQUIRE(!(old==now) && now.hour>=1 && now.hour<=12 && now.minute>=0 && now.minute<60);
        seen[now.hour-1][now.minute]=true;
    }
    for(auto& row:seen) for(bool value:row) REQUIRE(value);
    std::cout << "Game logic PASS\n";
}
