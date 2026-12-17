#pragma once
#include "Campaign.hpp"
#include <cmath>
#include <vector>
struct Point {
    float x = 0, y = 0, z = 0;
    Point operator+(Point b) const { return {x + b.x, y + b.y, z + b.z}; }
    Point operator-(Point b) const { return {x - b.x, y - b.y, z - b.z}; }
    Point operator*(float f) const { return {x * f, y * f, z * f}; }
    float dot(Point b) const { return x * b.x + y * b.y + z * b.z; }
    float length() const { return std::sqrt(dot(*this)); }
};
struct Box {
    Point pos, half;
};
struct Ward {
    Point pos;
    int hp;
    float delay, flash = 0;
};
struct Orb {
    Point pos, velocity;
};
struct Input {
    float forward = 0, side = 0, turn = 0, look = 0;
    bool shoot = false;
};
enum class Outcome { Fighting, Victory, Defeat };
struct Battle {
    Soldier hero;
    Point eye{0, 1.65f, 12}, core{0, 2, -6};
    std::vector<Box> cover;
    std::vector<Ward> sentries;
    std::vector<Orb> bolts;
    int fort = 0, coreHP = 0, maxCore = 0, maxHP = 0;
    float yaw = 0, pitch = 0, cooldown = 0, hurt = 0, hit = 0, shield = 0, clock = 0;
    Outcome result = Outcome::Fighting;
    void enter(const Raid &raid, int first);
    void step(float dt, Input input);
    Point facing() const;
    bool protectedCore() const { return (eye - core).length() > 10; }
    bool blocked(Point p) const;
    float obstruction(Point from, Point dir) const;
    void shoot();
};
