#include "Battle.hpp"
namespace {
constexpr float farAway = 1000;
// A ray hits only the closest visible surface. Cover uses the slab method.
float intersect(Point p, Point d, Box b) {
    Point local = p - b.pos;
    float nearT = 0, farT = farAway;
    auto axis = [&](float x, float v, float r) {
        if (std::abs(v) < 0.00001f)
            return std::abs(x) <= r;
        float a = (-r - x) / v, c = (r - x) / v;
        nearT = std::max(nearT, std::min(a, c));
        farT = std::min(farT, std::max(a, c));
        return nearT <= farT;
    };
    if (axis(local.x, d.x, b.half.x) && axis(local.y, d.y, b.half.y) &&
        axis(local.z, d.z, b.half.z))
        return nearT;
    return farAway;
}
float sphere(Point p, Point d, Point center, float radius) {
    Point diff = center - p;
    float t = diff.dot(d), disc = radius * radius - diff.dot(diff) + t * t;
    if (t < 0 || disc < 0)
        return farAway;
    return std::max(0.f, t - std::sqrt(disc));
}
} // namespace
void Battle::enter(const Raid &raid, int first) {
    *this = Battle{};
    hero = raid.squad[first];
    maxHP = hero.hp;
    fort = raid.fort;
    coreHP = maxCore = 200 + fort * 160;
    for (float side : {-1.f, 1.f}) {
        cover.push_back({{side * 4, 1.6f, 4}, {1.1f, 1.6f, 1.1f}});
        cover.push_back({{side * 7, 1.7f, -5}, {1.1f, 1.7f, 1.1f}});
        sentries.push_back({{side * 5, 1.65f, -1}, 60 + 20 * fort, side < 0 ? 1.5f : 2.4f});
        if (fort >= 1)
            sentries.push_back({{side * 3, 1.65f, -9}, 80, 3 + side * .6f});
    }
    if (fort == 2) {
        cover.push_back({{0, 1.3f, 2}, {1.65f, 1.3f, .85f}});
        sentries.push_back({{0, 1.65f, 6}, 90, 1.6f});
    }
}
Point Battle::facing() const {
    return {sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch)};
}
bool Battle::blocked(Point p) const {
    if (std::abs(p.x) > 10.5f || std::abs(p.z) > 12.5f || (p - core).length() < 1.85f)
        return true;
    for (auto b : cover)
        if (std::abs(p.x - b.pos.x) < b.half.x + .35f && std::abs(p.z - b.pos.z) < b.half.z + .35f)
            return true;
    for (auto s : sentries)
        if (s.hp > 0 && (p - s.pos).length() < 1.1f)
            return true;
    return false;
}
float Battle::obstruction(Point from, Point dir) const {
    float closest = farAway;
    for (auto b : cover)
        closest = std::min(closest, intersect(from, dir, b));
    return closest;
}
void Battle::shoot() {
    cooldown = .25f;
    auto dir = facing();
    float closest = obstruction(eye, dir);
    Ward *target = nullptr;
    for (auto &s : sentries)
        if (s.hp > 0) {
            float t = sphere(eye, dir, s.pos, .83f);
            if (t < closest) {
                closest = t;
                target = &s;
            }
        }
    if (sphere(eye, dir, core, 1.24f) < closest) {
        if (protectedCore()) {
            shield = .65f;
            return;
        }
        coreHP = std::max(0, coreHP - hero.power);
        hit = .14f;
        if (!coreHP)
            result = Outcome::Victory;
    } else if (target) {
        target->hp -= hero.power;
        target->flash = .12f;
        hit = .14f;
    }
}
void Battle::step(float dt, Input in) {
    if (result != Outcome::Fighting)
        return;
    clock += dt;
    for (float *timer : {&cooldown, &hurt, &hit, &shield})
        *timer = std::max(0.f, *timer - dt);
    yaw += in.turn;
    pitch = std::clamp(pitch + in.look, -1.35f, 1.35f);
    float speed = dt * 5.5f / std::max(1.f, std::hypot(in.forward, in.side));
    Point motion = {(sinf(yaw) * in.forward + cosf(yaw) * in.side) * speed, 0,
                    (-cosf(yaw) * in.forward + sinf(yaw) * in.side) * speed};
    if (!blocked(eye + Point{motion.x, 0, 0}))
        eye.x += motion.x;
    if (!blocked(eye + Point{0, 0, motion.z}))
        eye.z += motion.z;
    if (in.shoot && cooldown <= 0)
        shoot();
    if (result == Outcome::Victory)
        return;
    for (auto &s : sentries)
        if (s.hp > 0) {
            s.flash = std::max(0.f, s.flash - dt);
            s.delay -= dt;
            if (s.delay <= 0) {
                Point diff = eye - s.pos, dir = diff * (1.f / diff.length());
                if (obstruction(s.pos, dir) > diff.length()) {
                    bolts.push_back({s.pos, dir * (6.f + fort)});
                    s.delay = 2.25f - .3f * fort;
                } else
                    s.delay = .2f;
            }
        }
    for (auto it = bolts.begin(); it != bolts.end();) {
        it->pos = it->pos + it->velocity * dt;
        Point p = it->pos;
        bool gone = std::abs(p.x) > 11 || std::abs(p.z) > 13;
        for (auto b : cover)
            if (std::abs(p.x - b.pos.x) <= b.half.x && std::abs(p.z - b.pos.z) <= b.half.z)
                gone = true;
        if (!gone && (p - eye).length() < .53f) {
            hero.hp = std::max(0, hero.hp - 14 - fort * 3);
            hurt = .32f;
            gone = true;
            if (!hero.hp)
                result = Outcome::Defeat;
        }
        if (gone)
            it = bolts.erase(it);
        else
            ++it;
    }
}
