#pragma once
#include "Battle.hpp"
#include "raylib.h"
#include <string>
using V = Vector2;
inline Color rgb(unsigned n, int a = 255) {
    return {(unsigned char)(n >> 16), (unsigned char)(n >> 8), (unsigned char)n, (unsigned char)a};
}
inline void tri(V a, V b, V c, Color ink) {
    if ((b.x - a.x) * (c.y - a.y) > (b.y - a.y) * (c.x - a.x))
        std::swap(b, c);
    DrawTriangle(a, b, c, ink);
}
inline void quad(V a, V b, V c, V d, Color ink) {
    tri(a, b, c, ink);
    tri(a, c, d, ink);
}
inline void rect(float x, float y, float w, float h, Color ink) {
    DrawRectangleRec({x, y, w, h}, ink);
}
inline void line(float x, float y, float u, float v, float w, Color ink) {
    DrawLineEx({x, y}, {u, v}, w, ink);
}
inline void diamond(float x, float y, float w, float h, Color c) {
    quad({x - w, y}, {x, y - h}, {x + w, y}, {x, y + h}, c);
}
inline void dot(float x, float y, float r, Color c) { DrawCircleV({x, y}, r, c); }
inline Color gold = rgb(0xf8cb78), paper = rgb(0xfff1ce), mint = rgb(0x89e8d0), ink = rgb(0x0b1d29),
             muted = rgb(0xb0c6c7);
inline constexpr V plots[] = {{-200, -5}, {195, -2}, {-91, 96}, {115, 92}};
void sky(float t, bool detailed, bool dusk = false);
void island(V center, float scale, float t, bool detailed, const Campaign &game, int hover = -1,
            const Raid *raid = nullptr, float fall = -1);
void courtyard(const Battle &b, bool detailed);
void label(std::string text, float x, float y, float size, Color color, bool center = false,
           bool title = false, float spacing = 1);
void bar(float x, float y, float w, float h, float amount, Color color);
