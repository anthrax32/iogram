#pragma once
#include <algorithm>
#include <array>

enum Site { Mine, Mill, Barracks, Forge, SiteCount };
constexpr const char *names[] = {"Sun mine", "Sawmill", "Barracks", "Star forge"};
constexpr const char *forts[] = {"Ashwatch", "Redspire", "Cinder Crown"};
struct Cost {
    int gold, wood;
};
constexpr Cost loot[] = {{130, 85}, {210, 140}, {350, 240}};
constexpr Cost recruit{40, 15};
constexpr int maxTeam = 4;
struct Soldier {
    int id = 0, hp = 100, power = 20;
    float progress = 0;
};
struct Raid {
    int fort = -1, count = 0;
    std::array<Soldier, maxTeam> squad{};
    // Returns the actual unit that crossed the threshold this tick.
    int advance(float dt);
};
struct Campaign {
    int gold = 220, wood = 150, units = 1, queued = 0, serial = 0, cleared = 0;
    std::array<int, SiteCount> level{0, 0, 1, 0};
    float ore = 25, logs = 15, training = 0;
    int capacity() const { return 2 + level[Barracks] * 2; }
    int duration() const { return 7 - level[Barracks]; }
    int goldRate() const { return 2 + 3 * level[Mine]; }
    int woodRate() const { return 1 + 2 * level[Mill]; }
    int health(int count) const { return 100 + 25 * (count - 1); }
    int power() const { return 20 + level[Forge] * 6; }
    bool afford(Cost c) const { return gold >= c.gold && wood >= c.wood; }
    void pay(Cost c) {
        gold -= c.gold;
        wood -= c.wood;
    }
    Cost price(Site site) const;
    bool build(Site site);
    bool train();
    void tick(float dt);
    void gather();
    bool launch(int count, Raid &raid);
    bool finish(Raid &raid, bool won);
};
