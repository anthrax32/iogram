#include "Art.hpp"
#include "rlgl.h"
namespace {
Vector3 vec(Point p) { return {p.x, p.y, p.z}; }
Color shade(Color c, float amount) {
    return {static_cast<unsigned char>(c.r * amount), static_cast<unsigned char>(c.g * amount),
            static_cast<unsigned char>(c.b * amount), 255};
}
// Fixed face colors keep the courtyard batched without dynamic lights.
void block(Point p, float w, float h, float d, Color c) {
    float x = p.x - w / 2, X = p.x + w / 2, y = p.y - h / 2, Y = p.y + h / 2, z = p.z - d / 2,
          Z = p.z + d / 2;
    auto face = [](Point a, Point b, Point c, Point d, Color color) {
        rlColor4ub(color.r, color.g, color.b, 255);
        for (auto v : {a, b, c, d})
            rlVertex3f(v.x, v.y, v.z);
    };
    rlBegin(RL_QUADS);
    face({x, Y, Z}, {X, Y, Z}, {X, Y, z}, {x, Y, z}, c);
    face({x, y, Z}, {X, y, Z}, {X, Y, Z}, {x, Y, Z}, shade(c, .85f));
    face({X, y, z}, {x, y, z}, {x, Y, z}, {X, Y, z}, shade(c, .67f));
    face({X, y, Z}, {X, y, z}, {X, Y, z}, {X, Y, Z}, shade(c, .6f));
    face({x, y, z}, {x, y, Z}, {x, Y, Z}, {x, Y, z}, shade(c, .76f));
    face({x, y, z}, {X, y, z}, {X, y, Z}, {x, y, Z}, shade(c, .49f));
    rlEnd();
}
void shard(Point p, float r, float h, float angle, Color base) {
    for (int i = 0; i < 6; i++) {
        float a = angle + i * PI / 3, b = a + PI / 3;
        Point q = p + Point{cosf(a) * r, 0, sinf(a) * r},
              s = p + Point{cosf(b) * r, 0, sinf(b) * r};
        DrawTriangle3D(vec(q), vec(p + Point{0, h, 0}), vec(s), shade(base, .88f + .12f * cosf(a)));
        DrawTriangle3D(vec(s), vec(p - Point{0, h, 0}), vec(q), shade(base, .63f + .22f * cosf(a)));
    }
}
void ballista(float kick, float bob) {
    float x = 800 + bob, y = 560 + kick * 32 + fabsf(bob);
    Color wood = rgb(0x864230), trim = rgb(0xd69747), blue = rgb(0x245469), deep = rgb(0x14273e);
    // Stock and brass-inlaid limbs converge toward the reticle.
    for (float sign : {-1.f, 1.f}) {
        V base{x, y + 16}, joint{x + sign * 119, y - 40}, end{x + sign * 205, y + 32};
        DrawLineEx(base, joint, 34, deep);
        DrawLineEx(joint, end, 26, deep);
        DrawLineEx(base, joint, 23, trim);
        DrawLineEx(joint, end, 17, trim);
        DrawLineEx(base, joint, 13, blue);
        DrawLineEx(joint, end, 9, blue);
        DrawLineEx(end, {x + 52, y + 123}, 3, paper);
        diamond(joint.x, joint.y, 17, 25, deep);
        diamond(joint.x, joint.y, 13, 21, gold);
        diamond(joint.x, joint.y, 8, 14, mint);
        diamond(end.x, end.y, 9, 19, gold);
    }
    quad({x - 25, y - 33}, {x + 28, y - 33}, {x + 200, y + 240}, {x + 29, y + 250}, deep);
    quad({x - 18, y - 30}, {x + 19, y - 30}, {x + 180, y + 240}, {x + 42, y + 240}, wood);
    for (float side : {-1.f, 1.f})
        line(x + side * 15, y - 27, x + 104 + side * 53, y + 218, 9, trim);
    line(x, y - 44, x + 100, y + 202, 20, deep);
    line(x, y - 58, x + 94, y + 176, 7, mint);
    diamond(x - 5, y - 52, 14, 39, gold);
    diamond(x - 5, y - 52, 9, 32, mint);
    diamond(x - 5, y - 52, 4, 19, WHITE);
    diamond(x + 41, y + 99, 52, 59, deep);
    diamond(x + 41, y + 99, 44, 52, gold);
    diamond(x + 41, y + 99, 39, 46, blue);
    diamond(x + 41, y + 99, 19, 31, mint);
    if (kick > .64f)
        DrawCircleGradient(int(x - 6), int(y - 63), 65, WHITE, rgb(0x79ffec, 0));
}
} // namespace
void courtyard(const Battle &b, bool detailed) {
    float t = b.clock;
    DrawRectangleGradientV(0, 0, 1280, 520, rgb(0x522c61), rgb(0xffae75));
    Camera3D cam{vec(b.eye), vec(b.eye + b.facing()), {0, 1, 0}, 69, CAMERA_PERSPECTIVE};
    BeginMode3D(cam);
    Color stone = rgb(0x534862), cap = rgb(0xab8078), trim = rgb(0xe3a55f);
    if (detailed) {
        DrawSphere({25, 24, -70}, 7, rgb(0xffeda4));
        for (int i = 0; i < 38; i++) {
            float a = 2 * PI * i / 38;
            DrawCylinder({cosf(a) * 65, -17, sinf(a) * 65}, 0, 20, 24 + 16 * sinf(i * 43.f), 5,
                         rgb(i % 2 ? 0x9c586f : 0x844867));
        }
    }
    block({0, -.18f, 0}, 23, .3f, 27, stone);
    for (int i = -5; i <= 5; i++)
        for (int j = -6; j <= 6; j++) {
            Color tile = rgb((i + j) % 2 ? 0x97808a : 0x947b82);
            if (i == 0)
                tile = rgb(0x983e58);
            block({i * 2.f, -.03f, j * 2.f}, 1.975f, .06f, 1.975f, tile);
        }
    for (float side : {-1.f, 1.f}) {
        block({side * .87f, .01f, 0}, .06f, .01f, 26, trim);
        for (int i = 0; i < 2; i++) {
            auto wall = [&](float along, float height, float w, float h, float d, Color c) {
                if (i)
                    block({11.5f * side, height, along}, d, h, w, c);
                else
                    block({along, height, 13.5f * side}, w, h, d, c);
            };
            wall(0, 2, 27, 4, 1, stone);
            wall(0, 4, 27, .35f, 1.3f, cap);
            wall(0, .48f, 27, .95f, 1.3f, rgb(0x745d6e));
            for (int j = -6; j <= 6; j++) {
                float x = j * 2;
                wall(x, 4.52f, 1.18f, 1, 1, stone);
                wall(x, 5.03f, 1.26f, .1f, 1.1f, cap);
                if (j % 3 == 0) {
                    wall(x, 2, .55f, 4, 1.7f, cap);
                    wall(x, 2.75f, .94f, 2.3f, 1.78f, rgb(0xb42d4c));
                    wall(x, 2.75f, .17f, 1.29f, 1.8f, gold);
                }
            }
        }
        for (float end : {-1.f, 1.f}) {
            Vector3 p = {10 * side, 0, 12 * end};
            DrawCylinder(p, 1.8f, 1.9f, 8, 8, rgb(0x624561));
            DrawCylinder({p.x, 7.7f, p.z}, 2.2f, 2, 1, 8, cap);
            DrawCylinder({p.x, 8.7f, p.z}, 0, 2.4f, 5, 8, rgb(0x922f4d));
            shard({p.x, 13.7f, p.z}, .35f, .9f, 0, gold);
        }
    }
    for (auto obstacle : b.cover) {
        auto p = obstacle.pos, r = obstacle.half;
        block(p, 2 * r.x, 2 * r.y, 2 * r.z, stone);
        for (float k : {-1.f, 1.f}) {
            block({p.x, p.y + k * (r.y - .22f), p.z}, 2 * r.x + .07f, .4f, 2 * r.z + .07f, cap);
            block({p.x, p.y + k * (r.y - .52f), p.z}, 2 * r.x + .02f, .09f, 2 * r.z + .02f, gold);
        }
    }
    DrawCylinder({0, 0, -6}, 1.55f, 1.85f, .43f, 8, stone);
    DrawCylinder({0, .43f, -6}, 1.39f, 1.55f, .18f, 8, trim);
    auto glow = b.protectedCore() ? rgb(0xd892ff) : rgb(0xff365c);
    shard(b.core, 1.22f, 1.62f, t, glow);
    for (int i = 0; i < 10; i++) {
        float a = t * 1.5f + i * PI / 5;
        shard(b.core + Point{1.56f * cosf(a), sinf(a * 2) * .38f, 1.56f * sinf(a)}, .1f, .24f, t,
              gold);
    }
    if (b.protectedCore())
        DrawSphereWires(vec(b.core), 1.85f, 6, 12, rgb(0xd9aafe, 110));
    for (auto s : b.sentries)
        if (s.hp > 0) {
            Point p = s.pos + Point{0, .09f * sinf(t * 2 + s.pos.x), 0};
            auto armor = s.flash > 0 ? WHITE : rgb(0x38263e);
            shard(p, .78f, 1.05f, t * .6f, armor);
            block(p, 1.36f, .34f, 1.22f, trim);
            block(p, 1.39f, .19f, 1.25f, s.delay < .5f ? WHITE : rgb(0xff2947));
            for (float k : {-1.f, 1.f})
                shard(p + Point{k * .69f, .55f, 0}, .19f, .59f, t, trim);
            if (detailed)
                DrawCircle3D({p.x, .03f, p.z}, .73f, {1, 0, 0}, 90, rgb(0xff5c42));
        }
    for (auto orb : b.bolts) {
        DrawSphereEx(vec(orb.pos), .27f, 5, 7, rgb(0xff4c20));
        DrawSphereEx(vec(orb.pos + orb.velocity * .017f), .18f, 4, 6, paper);
        DrawLine3D(vec(orb.pos), vec(orb.pos - orb.velocity * .21f), gold);
    }
    EndMode3D();
    ballista(b.cooldown * 4, sinf(t * 3) * 3);
    if (b.hurt > 0)
        for (int i = 0; i < 2; i++) {
            Color red = rgb(0xff2039, int(570 * b.hurt)), none = rgb(0xff2039, 0);
            DrawRectangleGradientH(i * 1100, 0, 180, 720, i ? none : red, i ? red : none);
        }
    Color aim = b.hit > 0 ? gold : WHITE;
    for (int k : {-1, 1}) {
        line(640 + 6 * k, 360, 640 + 15 * k, 360, 2, aim);
        line(640, 360 + 6 * k, 640, 360 + 15 * k, 2, aim);
    }
    dot(640, 360, 2, aim);
}
