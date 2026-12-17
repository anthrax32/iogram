#pragma once
#include "raylib.h"
#include <array>
enum Cue { Click, Collect, Shot, Hurt, Win, Loss };
struct Audio {
    bool ready = false;
    std::array<Sound, 6> clips{};
    void start();
    void play(Cue c) {
        if (ready)
            PlaySound(clips[c]);
    }
    void close();
};
