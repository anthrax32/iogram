#include "Art.hpp"
namespace {
struct Dice {
    unsigned seed;
    float get(float max) {
        seed = 1664525u * seed + 1013904223u;
        return max * ((seed >> 8) / 16777216.f);
    }
};
void cloud(float x, float y, float s, Color c) {
    DrawEllipse(int(x), int(y), 100 * s, 8 * s, c);
    DrawEllipse(int(x - 30 * s), int(y - 6 * s), 36 * s, 14 * s, c);
    DrawEllipse(int(x + 9 * s), int(y - 5 * s), 35 * s, 10 * s, c);
}
void peak(float x, float y, float w, float bottom, Color a, Color b) {
    tri({x - w, bottom}, {x, y}, {x + w, bottom}, a);
    tri({x + 15, y + (bottom - y) * .44f}, {x, y}, {x + w, bottom}, b);
    tri({x + 15, y + (bottom - y) * .44f}, {x + w * .22f, bottom}, {x + w, bottom}, b);
}
void pine(float x, float y, float s, int k) {
    DrawEllipse(int(x - 4 * s), int(y), 16 * s, 6 * s, rgb(0x173d42, 105));
    rect(x - 2 * s, y - 18 * s, 4 * s, 18 * s, rgb(0x624532));
    for (int i = 0; i < 3; i++) {
        float w = (16 - i * 3) * s, v = y - (9 + i * 13) * s;
        tri({x - w, v}, {x, v - 27 * s}, {x + w, v}, rgb(k ? 0x14534e : 0x134350));
        tri({x - w, v}, {x, v - 27 * s}, {x + 2 * s, v + 3 * s}, rgb(k ? 0x318467 : 0x256767));
        tri({x + 2 * s, v + 3 * s}, {x, v - 27 * s}, {x + w, v}, rgb(k ? 0x70ac62 : 0x439376));
    }
}
void flag(float x, float y, float t, bool red) {
    line(x, y, x, y - 30, 2, rgb(0x725538));
    float bob = 3 * sinf(t * 3 + x);
    quad({x, y - 29}, {x + 29, y - 28 + bob}, {x + 18, y - 21 + bob}, {x, y - 16},
         rgb(red ? 0xe54b46 : 0xf19a34));
    tri({x, y - 16}, {x + 27, y - 15 + bob}, {x + 13, y - 25}, rgb(red ? 0xa12937 : 0xc96629));
    dot(x, y - 30, 2.6f, gold);
}
void tower(float x, float y, float w, float h, float t, bool red, bool pennant) {
    float top = y - h;
    Color side = rgb(red ? 0x775066 : 0x9c9691), sun = rgb(red ? 0xbc796e : 0xffe8bc);
    rect(x - w, y - h, 2 * w, h, side);
    rect(x - w * .32f, top, w * 1.01f, h, sun);
    rect(x + w * .63f, top, w * .37f, h, rgb(red ? 0x92535b : 0xdbc298));
    rect(x - w, top, 2 * w, 7, rgb(0x4b3749, 100));
    for (float i = top + 15; i < y - 12; i += 27) {
        for (int j = -1; j < 2; j++) {
            float u = x + j * w * .62f;
            rect(u - 2, i, 4, 10, rgb(0x324054));
            tri({u - 2, i}, {u, i - 4}, {u + 2, i}, ink);
            rect(u, i + 3, 2, 6, gold);
        }
        rect(x - w, i + 16, 2 * w, 2, rgb(0x57484b, 80));
    }
    float a = w * 1.25f;
    rect(x - a, top - 4, 2 * a, 6, rgb(0x705053));
    rect(x - a, top - 5, 2 * a, 3, gold);
    float tip = top - w * 2.15f - 5;
    for (int i = 0; i < 3; i++) {
        float v = top - 5 - i * w * .57f, r = a * (1 - .24f * i);
        tri({x - r, v}, {x, tip}, {x + r, v}, rgb(red ? 0x50213d : 0x123451));
        tri({x - r * .36f, v}, {x, tip}, {x + r, v}, rgb(red ? 0xa33651 : 0x16607a));
        tri({x + r * .52f, v}, {x, tip}, {x + r, v}, rgb(red ? 0xec5955 : 0x39a3a8));
        line(x - r, v, x + r, v, 1.6f, rgb(0x182e41));
    }
    diamond(x, tip, 3, 6, gold);
    if (pennant)
        flag(x, tip, t, red);
}
void castle(float t, bool enemy) {
    DrawEllipse(0, -44, 138, 50, rgb(0x203f38, 140));
    tower(-61, -84, 24, 83, t, enemy, true);
    tower(61, -84, 25, 99, t, enemy, true);
    tower(0, -70, 39, 139, t, enemy, true);
    tower(-32, -68, 15, 85, t, enemy, false);
    tower(33, -68, 16, 80, t, enemy, false);
    for (int sign : {-1, 1}) {
        float u = sign * 100.f;
        quad({0, -14}, {u, -47}, {u, -107}, {0, -74},
             rgb(enemy ? (sign < 0 ? 0x63475f : 0x92606b) : (sign < 0 ? 0xc5a984 : 0xf4d9ac)));
        for (int i = 0; i < 5; i++) {
            float x = sign * (i * 19.f + 10), y = -76 - i * 6.25f;
            rect(x - 6, y - 10, 12, 15, rgb(enemy ? 0xba7569 : 0xffebc1));
            rect(x - 2, y + 15, 4, 13, ink);
        }
        line(0, -72, u, -105, 4, rgb(0x996b50));
        line(0, -27, u, -60, 5, rgb(0x694a47, 120));
        tower(u, -38, 21, 76, t, enemy, false);
        tower(sign * 34.f, -14, 15, 57, t, enemy, false);
    }
    rect(-19, -48, 38, 34, rgb(0x633d36));
    dot(0, -48, 19, rgb(0x633d36));
    rect(-15, -47, 30, 34, ink);
    dot(0, -47, 15, ink);
    for (int k = -2; k <= 2; k++)
        rect(k * 6.f - 1, -57, 2, 13, rgb(0xa27044));
    diamond(0, -74, 10, 13, gold);
    diamond(0, -74, 6, 8, enemy ? RED : mint);
}
void house(V p, Site site, int level, float t, bool lit) {
    float x = p.x, y = p.y;
    DrawEllipse(int(x), int(y), 64, 26, rgb(0x203e30, 110));
    diamond(x, y, 63, 30, rgb(0xb88c55));
    diamond(x, y - 3, 63, 29, lit ? gold : rgb(0xe3ba76));
    if (!level) {
        diamond(x, y - 3, 57, 25, rgb(0x9e794e));
        for (float sign : {-1.f, 1.f})
            for (float s : {-1.f, 1.f})
                rect(x + sign * 32 - 3, y + s * 10 - 13, 6, 13, rgb(0x664434));
        dot(x, y - 12, 15, ink);
        line(x, y - 20, x, y - 4, 3, gold);
        line(x - 8, y - 12, x + 8, y - 12, 3, gold);
        return;
    }
    float h = 28 + level * 5.f;
    if (site == Mine) {
        peak(x - 13, y - 72, 35, y, rgb(0x685265), rgb(0x9c8590));
        peak(x + 16, y - 52, 36, y, rgb(0x524659), rgb(0xa59591));
        for (int i = 0; i < 5; i++)
            diamond(x + 20 + i * 5, y - 10 - (i % 2) * 7, 5, 11, gold);
        rect(x - 25, y - 32, 32, 34, ink);
        for (float u : {x - 27, x + 6})
            rect(u, y - 35, 6, 39, rgb(0x9c5731));
        rect(x - 31, y - 36, 47, 7, rgb(0xe18c42));
        dot(x - 9, y - 23, 4, gold);
        return;
    }
    rect(x - 39, y - h, 78, h, rgb(0xffdd9a));
    quad({x - 39, y - h}, {x - 39, y}, {x + 4, y + 13}, {x + 4, y - h + 12}, rgb(0xbc8050));
    quad({x + 4, y - h + 12}, {x + 4, y + 13}, {x + 39, y - 1}, {x + 39, y - h - 2}, rgb(0xf6c684));
    rect(x + 12, y - 21, 13, 25, rgb(0x603e37));
    rect(x - 24, y - 20, 12, 14, ink);
    rect(x - 22, y - 18, 8, 10, gold);
    float v = y - h;
    Color roof = rgb(site == Barracks ? 0x186880 : 0xb84f33);
    quad({x - 48, v}, {x - 13, v - 34}, {x + 31, v - 19}, {x + 5, v + 15}, roof);
    tri({x + 5, v + 15}, {x + 31, v - 19}, {x + 46, v},
        rgb(site == Barracks ? 0x48a0a0 : 0xed7940));
    line(x - 13, v - 34, x + 31, v - 19, 4, gold);
    if (site == Mill) {
        for (int i = 0; i < 4; i++) {
            float a = t + i * PI / 2, dx = cosf(a), dy = sinf(a);
            line(x - 18, v - 15, x - 18 + dx * 39, v - 15 + dy * 39, 3, ink);
            line(x - 18 + dx * 11, v - 15 + dy * 11, x - 18 + dx * 40, v - 15 + dy * 40, 8, paper);
        }
        dot(x - 18, v - 15, 5, gold);
    } else if (site == Forge) {
        rect(x - 26, v - 49, 13, 40, rgb(0x454251));
        rect(x - 29, v - 50, 19, 6, gold);
        for (int i = 0; i < 4; i++)
            dot(x - 19 + i * 5, v - 58 - i * 9 + sinf(t * 2 + i) * 2, 5 + i,
                rgb(0xf5edd6, 130 - i * 25));
    } else
        flag(x - 10, v - 32, t, false);
}
} // namespace
void sky(float t, bool detailed, bool dusk) {
    DrawRectangleGradientV(0, 0, 1280, 410, rgb(dusk ? 0x522e5b : 0x217998),
                           rgb(dusk ? 0xff9261 : 0xffe3a8));
    DrawRectangleGradientV(0, 410, 1280, 310, rgb(dusk ? 0xff9261 : 0xffe3a8), rgb(0x477994));
    DrawCircleGradient(1068, 149, 244, rgb(0xffef9f, 175), rgb(0xffdb8b, 0));
    dot(1068, 149, 61, rgb(0xfff5c1));
    Dice rng{49};
    for (int i = 0; i < 18; i++) {
        float x = fmodf(rng.get(1550) + t * 6, 1550) - 120, y = 90 + rng.get(280);
        cloud(x, y, .25f + rng.get(1.3f), rgb(0xfff8d8, 80));
    }
    for (int l = 0; l < 3; l++) {
        Color a = rgb(l == 0 ? 0x92adb0 : l == 1 ? 0x4f8697 : 0x235574);
        Color b = rgb(l == 0 ? 0xacc2bc : l == 1 ? 0x68a2a9 : 0x337488);
        for (int i = -1; i < 12; i++) {
            float x = i * 130.f + rng.get(40), y = 218 + l * 115 + rng.get(153);
            peak(x, y, 170 + rng.get(150), 720, a, b);
        }
        DrawRectangleGradientV(0, 260 + l * 121, 1280, 227, rgb(0xffe1b3, 0), rgb(0xffe1b3, 125));
    }
    if (detailed)
        for (int i = 0; i < 10; i++) {
            float x = fmodf(1120 + i * 23 + t * 9, 1400) - 100,
                  y = 180 + 35 * sinf(i * 7.f) + i * 3;
            line(x - 6, y - 3, x, y, 1.7f, rgb(0x274156));
            line(x, y, x + 6, y - 4, 1.7f, rgb(0x274156));
        }
}
void island(V center, float scale, float t, bool detailed, const Campaign &game, int hover,
            const Raid *raid, float fall) {
    BeginMode2D({center, {0, 0}, 0, scale});
    Dice rng{733};
    bool enemy = raid != nullptr;
    const int n = 40;
    V edge[n];
    for (int i = 0; i < n; i++) {
        float angle = i * 2.f * PI / n;
        edge[i] = {cosf(angle) * (344 + rng.get(36)), sinf(angle) * (159 + rng.get(26))};
    }
    for (int i = 0; i < n / 2; i++) {
        auto a = edge[i], b = edge[i + 1];
        float depth = 170 + rng.get(90) - fabsf(a.x) * .24f;
        V c = {b.x * .73f, b.y + depth}, d = {a.x * .8f, a.y + depth + 23};
        quad(a, b, {b.x * .45f, b.y + 220}, {a.x * .45f, a.y + 220}, rgb(0x162f48));
        quad(a, b, c, d, rgb(i % 3 ? 0x25435a : 0x395769));
        tri(a, b, d, rgb(i % 2 ? 0x536570 : 0x45576a));
        tri(b, c, {b.x + 12, b.y + 50}, rgb(0x172f47));
        quad(a, b, {b.x, b.y + 15}, {a.x, a.y + 21}, rgb(0x94603e));
    }
    for (int i = 0; i < n; i++) {
        auto a = edge[i], b = edge[(i + 1) % n];
        tri({0, 0}, a, b, rgb(enemy ? 0x965c52 : 0x7faf58));
        tri({a.x * .75f, a.y * .75f}, a, b, rgb(enemy ? 0xab6655 : 0x92b95a));
        line(a.x, a.y, b.x, b.y, 6, rgb(enemy ? 0xe9a260 : 0xbccd62));
    }
    for (int i = 0; i < (detailed ? 420 : 100); i++) {
        float x = rng.get(650) - 325, y = rng.get(310) - 155;
        if (x * x / 108900 + y * y / 24500 < 1)
            diamond(x, y, 2 + rng.get(7), 2, rgb(i % 2 ? 0xffe481 : 0x33644c, 82));
    }
    if (!enemy) {
        for (float s : {-1.f, 1.f}) {
            line(0, -2, 193 * s, -1, 18, rgb(0xe1b770));
            line(0, 6, 106 * s, 99, 20, rgb(0xe1b770));
        }
        for (int i = 0; i < 10; i++) {
            float x = -205 + i * 5.f;
            line(x, 126, x, 365, 6, rgb(i % 2 ? 0x70ced5 : 0x459fc2));
            float y = 135 + fmodf(t * 90 + i * 27, 230.f);
            line(x, y, x, y + 31, 2, rgb(0xd5ffea));
        }
        DrawEllipse(-182, 113, 54, 22, rgb(0x76d9ce));
    }
    line(0, -25, 0, 174, enemy ? 60 : 26, rgb(0xdeb475));
    for (int i = 0; i < 12; i++)
        diamond(3 * sinf(i * 4.f), i * 14.f, 10, 4, rgb(0xf8d997));
    for (int i = 0; i < 60; i++) {
        float a = 3.18f + rng.get(3.05f), r = .79f + rng.get(.2f);
        pine(cosf(a) * 344 * r, sinf(a) * 164 * r, .57f + rng.get(.86f), i % 3);
    }
    if (fall < .32f)
        castle(t, enemy);
    else {
        float age = fall - .32f;
        DrawEllipse(0, -45, 133, 48, rgb(0x492b3d));
        for (int i = 0; i < 78; i++) {
            float x = rng.get(203) - 103, y = -25 - rng.get(56);
            float rise = std::max(0.f, age * (rng.get(460) + 130) - 530 * age * age);
            diamond(x, y - rise, 6 + rng.get(14), 5 + rng.get(13),
                    rgb(i % 2 ? 0x513c52 : 0x86626b));
        }
        for (int i = 0; i < 32; i++) {
            float x = rng.get(210) - 105, y = fmodf(age * 127 + i * 16, 160.f);
            dot(x + y * .2f, -43 - y, 9 + y * .14f, rgb(0x322338, 125 - int(y * .75f)));
            diamond(x, -50 - y, 3, 9, rgb(0xffb949, 240 - int(y * 1.4f)));
        }
        if (age < .5f)
            DrawCircleGradient(0, -114, 310, rgb(0xffed8c, int(250 - age * 500)), rgb(0xffaa47, 0));
    }
    if (!enemy)
        for (int i = 0; i < 4; i++)
            house(plots[i], Site(i), game.level[i], t, i == hover);
    for (int sign : {-1, 1})
        for (int i = 0; i < 14; i++) {
            float a = rng.get(1.03f);
            float x = sign * (296 + rng.get(46)) * cosf(a), y = 148 * sinf(a);
            if (!enemy && x < 0 && x > -240 && y > 75)
                continue;
            pine(x, y, .48f + rng.get(.87f), i % 3);
        }
    for (int i = 0; i < 10; i++) {
        float x = rng.get(610) - 300, y = 95 + rng.get(42);
        if (fabsf(x) > 45 && fabsf(x) < 90)
            pine(x, y, .51f, i % 2);
    }
    if (enemy) {
        quad({-29, 162}, {29, 162}, {66, 382}, {-66, 382}, rgb(0x6c433c));
        for (int i = 0; i < 17; i++)
            rect(-30 - i * 2, 161 + i * 13, 60 + i * 4, 10, rgb(0xc78e59));
        for (int i = 0; i < raid->count; i++) {
            float y = 268 - 293 * raid->squad[i].progress, x = 6 * sinf(i * 2.f);
            DrawEllipse(int(x), int(y), 12, 5, rgb(0x392a3d, 170));
            rect(x - 7, y - 18, 14, 17, rgb(0x176b86));
            dot(x, y - 21 + sinf(t * 15 + i) * 2, 8, paper);
            diamond(x, y - 8, 6, 9, mint);
            line(x + 8, y - 7, x + 11, y - 29, 3, gold);
        }
    }
    EndMode2D();
    if (detailed)
        for (int i = 0; i < 14; i++) {
            float x = fmodf(167 * i + t * 11, 1620) - 160;
            cloud(x, 603 + rng.get(121), .8f + rng.get(1.65f), rgb(0xf7f3e4, 58));
        }
    DrawRectangleGradientV(0, 565, 1280, 155, rgb(0x234966, 0), rgb(0x183751, 180));
}
