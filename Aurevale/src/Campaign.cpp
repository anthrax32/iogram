#include "Campaign.hpp"

Cost Campaign::price(Site site) const {
    constexpr Cost base[] = {{55, 35}, {45, 30}, {60, 50}, {85, 60}};
    int tier = level[site] + 1;
    return {base[site].gold * tier, base[site].wood * tier};
}
bool Campaign::build(Site site) {
    auto cost = price(site);
    if (level[site] >= 3 || !afford(cost))
        return false;
    pay(cost);
    ++level[site];
    return true;
}
bool Campaign::train() {
    if (!afford(recruit) || units + queued >= capacity())
        return false;
    pay(recruit);
    ++queued;
    return true;
}
void Campaign::tick(float dt) {
    ore = std::min(300.f, ore + dt * goldRate());
    logs = std::min(300.f, logs + dt * woodRate());
    if (queued)
        training += dt;
    while (queued && training >= duration()) {
        training -= duration();
        ++units;
        --queued;
    }
    if (!queued)
        training = 0;
}
void Campaign::gather() {
    gold = std::min(999999, gold + int(ore));
    wood = std::min(999999, wood + int(logs));
    ore -= int(ore);
    logs -= int(logs);
}
bool Campaign::launch(int count, Raid &raid) {
    if (raid.fort != -1 || cleared >= 3 || count < 1 || count > std::min(maxTeam, units))
        return false;
    raid.fort = cleared;
    raid.count = count;
    units -= count;
    for (int i = 0; i < count; i++)
        raid.squad[i] = {++serial, health(count), power(), -i * 0.14f};
    return true;
}
int Raid::advance(float dt) {
    int first = -1;
    for (int i = 0; i < count; i++) {
        auto &s = squad[i];
        s.progress += dt / 4.f;
        if (s.progress >= 1 && (first < 0 || s.progress > squad[first].progress))
            first = i;
    }
    return first;
}
bool Campaign::finish(Raid &raid, bool won) {
    if (raid.fort != cleared || cleared >= 3)
        return false;
    if (won) {
        gold = std::min(999999, gold + loot[cleared].gold);
        wood = std::min(999999, wood + loot[cleared].wood);
        ++cleared;
        units += raid.count;
    }
    raid = {};
    return true;
}
