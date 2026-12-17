#include "Game.hpp"
namespace {
Font face{}, heading{};
using std::to_string;
void pane(float x, float y, float w, float h) {
    rect(x + 5, y + 8, w, h, rgb(0x031422, 70));
    rect(x, y, w, h, rgb(0x0b1f2d, 246));
    DrawRectangleLinesEx({x, y, w, h}, 1, rgb(0xd9b579, 200));
    DrawRectangleLinesEx({x + 5, y + 5, w - 10, h - 10}, 1, rgb(0x466063, 150));
    for (float u : {x, x + w})
        for (float v : {y, y + h})
            diamond(u, v, 3, 4, gold);
}
void rule(float x, float y, float width) {
    line(x - width / 2, y, x - 12, y, 1, rgb(0xc99b5d, 160));
    line(x + 12, y, x + width / 2, y, 1, rgb(0xc99b5d, 160));
    diamond(x, y, 5, 5, gold);
}
void crest(float x, float y) {
    Color brass = rgb(0xe2a75c);
    DrawRing({x, y}, 33, 34, 0, 360, 48, brass);
    for (float s : {-1.f, 1.f}) {
        for (int i = 0; i < 3; i++) {
            float u = x + s * (64 - 9 * i), v = y - 16 + i * 14;
            quad({x + 13 * s, v + 8}, {u, v - 5}, {u - s * 12, v + 6}, {x + 14 * s, v + 15},
                 i == 0 ? gold : brass);
        }
    }
    diamond(x, y - 2, 16, 48, gold);
    diamond(x, y - 2, 11, 37, ink);
    diamond(x, y - 6, 6, 19, mint);
}
std::string price(Cost c) {
    return to_string(c.gold) + " gold   /   " + to_string(c.wood) + " wood";
}
void resource(int type, float x, float y) {
    if (type == 0) {
        dot(x, y, 13, rgb(0xb57338));
        dot(x, y - 2, 12, gold);
        dot(x, y - 2, 9, rgb(0xdb8f34));
        diamond(x, y - 2, 5, 7, paper);
    } else if (type == 1) {
        for (int i = 0; i < 2; i++) {
            line(x - 8, y + 1 + i * 7, x + 8, y - 10 + i * 7, 10, rgb(0xb66e3e));
            dot(x - 8, y + 1 + i * 7, 5, rgb(0xfad094));
            dot(x - 8, y + 1 + i * 7, 2, rgb(0x9d512e));
        }
    } else {
        diamond(x, y + 1, 13, 14, mint);
        rect(x - 12, y - 10, 24, 12, mint);
        diamond(x, y, 5, 9, ink);
    }
}
} // namespace
void loadFonts() {
    face = LoadFontEx("assets/Lato.ttf", 42, nullptr, 0);
    heading = LoadFontEx("assets/Cinzel.ttf", 92, nullptr, 0);
    for (auto f : {face, heading})
        SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
}
void freeFonts() {
    UnloadFont(face);
    UnloadFont(heading);
}
void label(std::string text, float x, float y, float size, Color color, bool center, bool title,
           float spacing) {
    Font f = title ? heading : face;
    float scale = title ? 1.26f : 1.16f;
    float w = MeasureTextEx(f, text.c_str(), size * scale, spacing).x;
    DrawTextEx(f, text.c_str(), {roundf(x - (center ? w / 2 : 0)), roundf(y - size * scale * .5f)},
               size * scale, spacing, color);
}
void bar(float x, float y, float w, float h, float amount, Color color) {
    rect(x, y, w, h, rgb(0x354650));
    rect(x, y, w * std::clamp(amount, 0.f, 1.f), h, color);
}
bool Game::button(float x, float y, float w, float h, std::string caption, bool primary,
                  bool enabled) {
    Rectangle r{x, y, w, h};
    bool hover = enabled && CheckCollisionPointRec(mouse, r);
    Color bg =
        primary && enabled ? (hover ? paper : gold) : (hover ? rgb(0x245259) : rgb(0x142f40, 236));
    rect(x, y, w, h, bg);
    DrawRectangleLinesEx(r, 1, primary && enabled ? paper : hover ? gold : rgb(0x45606a));
    if (primary && enabled) {
        DrawRectangleLinesEx({x + 4, y + 4, w - 8, h - 8}, 1, rgb(0x926238, 130));
        for (float u : {x + 15, x + w - 15})
            diamond(u, y + h / 2, 3, 5, rgb(0x7e542e));
    }
    label(caption, x + w / 2, y + h / 2 - 1, h >= 46 ? 21 : 17,
          !enabled  ? rgb(0x83939b)
          : primary ? ink
          : hover   ? gold
                    : paper,
          true);
    if (clicked && hover) {
        clicked = false;
        audio.play(Click);
        return true;
    }
    return false;
}
void Game::menu() {
    DrawRectangleGradientH(0, 0, 740, 720, rgb(0x071828, 255), rgb(0x071828, 0));
    DrawRectangleGradientH(0, 0, 555, 720, rgb(0x091c2b, 245), rgb(0x091c2b, 0));
    crest(246, 100);
    label("Aurevale", 247, 193, 62, ink, true, true, 2);
    label("Aurevale", 246, 190, 62, paper, true, true, 2);
    label("SIEGE OF THE SKY ISLES", 246, 238, 15, gold, true, false, 3);
    rule(246, 271, 300);
    const char *titles[] = {"New Game", "Continue", "Load Game", "Settings", "Credits", "Exit"};
    for (int i = 0; i < 6; i++) {
        if (button(99, 300 + i * 55, 294, 46, titles[i], i == 0, i == 0 || i > 2 || latest >= 0)) {
            switch (i) {
            case 0:
                go(Page::New);
                break;
            case 1:
                openSlot(latest, false);
                break;
            case 2:
                go(Page::Load);
                break;
            case 3:
                back = Page::Menu;
                go(Page::Settings);
                break;
            case 4:
                go(Page::Credits);
                break;
            case 5:
                quit = true;
                break;
            }
        }
    }
    label("OFFLINE     /     1.0", 246, 671, 13, muted, true, false, 2);
}
void Game::slotScreen() {
    bool create = page == Page::New;
    pane(370, 104, 540, 512);
    label(create ? "New Game" : "Load Game", 640, 173, 38, paper, true, true);
    rule(640, 219, 350);
    for (int i = 0; i < 3; i++) {
        auto &data = slots[i];
        std::string summary = "Empty";
        if (data)
            summary =
                to_string(data->cleared) + " / 3 forts     " + to_string(data->gold) + " gold";
        if (button(418, 250 + i * 78, 444, 60,
                   "Slot " + to_string(i + 1) + "      |      " + summary, false,
                   create || bool(data))) {
            if (create && data) {
                slot = i;
                go(Page::Replace);
            } else
                openSlot(i, create);
        }
    }
    if (button(510, 528, 260, 46, "Back"))
        go(Page::Menu);
}
void Game::options() {
    pane(312, 42, 656, 636);
    label("Settings", 640, 99, 36, paper, true, true);
    rule(640, 142, 440);
    auto row = [&](float y, std::string title, int &value, std::string display, int min, int max,
                   int step) {
        label(title, 365, y, 21, paper);
        if (button(627, y - 18, 42, 36, "-", false, value > min))
            value -= step;
        label(display, 770, y, 19, mint, true);
        if (button(871, y - 18, 42, 36, "+", false, value < max))
            value += step;
    };
    const char *modes[] = {"960 x 540", "1280 x 720", "1600 x 900", "1920 x 1080"};
    row(187, "Window resolution", cfg.resolution, modes[cfg.resolution], 0, 3, 1);
    int old = cfg.sound;
    row(244, "Sound", cfg.sound, to_string(cfg.sound) + "%", 0, 100, 10);
    if (old != cfg.sound && audio.ready) {
        SetMasterVolume(cfg.sound / 100.f);
        audio.play(Collect);
    }
    row(301, "Graphics", cfg.detail, cfg.detail ? "High" : "Low", 0, 1, 1);
    row(358, "Mouse sensitivity", cfg.sensitivity, to_string(cfg.sensitivity), 1, 10, 1);
    rule(640, 401, 536);
    label(binding < 0 ? "Select a key to rebind" : "Press A to Z   /   Esc cancels", 640, 436, 18,
          gold, true);
    const char *keys[] = {"Forward", "Back", "Left", "Right", "Fire"};
    for (int i = 0; i < 5; i++) {
        float x = 416 + i * 112;
        label(keys[i], x, 479, 16, muted, true);
        if (button(x - 45, 501, 90, 40, i == binding ? "..." : std::string(1, char(cfg.key[i])),
                   binding == i))
            binding = i;
    }
    if (button(368, 588, 245, 48, "Cancel")) {
        binding = -1;
        cfg = db.settings();
        if (audio.ready)
            SetMasterVolume(cfg.sound / 100.f);
        go(back);
    }
    if (button(665, 588, 245, 48, "Apply", true)) {
        binding = -1;
        saved = db.configure(cfg);
        pendingResize = true;
        go(back);
    }
}
void Game::home() {
    int active = -1;
    V origin{452, 413};
    constexpr float scale = .89f;
    for (int i = 0; i < 4; i++) {
        auto p = plots[i];
        if (CheckCollisionPointRec(
                mouse, {origin.x + p.x * scale - 74, origin.y + p.y * scale - 65, 148, 120}) ||
            CheckCollisionPointRec(mouse, {895.f, 187.f + i * 64, 329, 59}))
            active = i;
    }
    island(origin, scale, time, cfg.detail, city, active);
    pane(29, 25, 1221, 77);

    label("Aurevale", 57, 62, 30, gold, false, true);
    for (int i = 0; i < 3; i++) {
        float x = 315 + i * 172;
        line(x - 35, 43, x - 35, 82, 1, rgb(0x455254));
        resource(i, x, 64);
        label(i == 0   ? to_string(city.gold)
              : i == 1 ? to_string(city.wood)
                       : to_string(city.units) + " / " + to_string(city.capacity()),
              x + 25, 61, 22, paper);
    }
    label("Forts   " + to_string(city.cleared) + " / 3", 856, 62, 19, mint);
    if (button(1066, 42, 153, 42, "Menu   ESC")) {
        paused = Page::Home;
        go(Page::Pause);
    }
    pane(866, 128, 384, 560);
    label("Stronghold", 896, 161, 25, paper, false, true);
    for (int i = 0; i < 4; i++) {
        float y = 187 + i * 64;
        auto site = Site(i);
        bool full = city.level[i] == 3, can = !full && city.afford(city.price(site));
        rect(895, y, 328, 59, rgb(i == active ? 0x214451 : 0x102b3a));
        label(std::string(names[i]) + "   " + to_string(city.level[i]) + "/3", 907, y + 16, 17,
              paper);
        label(full ? "Maximum level" : price(city.price(site)), 907, y + 40, 15, muted);
        bool pressed = button(1107, y + 10, 105, 38,
                              full            ? "Max"
                              : city.level[i] ? "Upgrade"
                                              : "Build",
                              false, can);
        if (pressed || (can && clicked && i == active && mouse.x < 850)) {
            city.build(site);
            clicked = false;
            save();
            audio.play(Collect);
        }
        V p = plots[i];
        float x = p.x * scale + origin.x, v = p.y * scale + origin.y + 32;
        rect(x - 68, v - 15, 136, 31, rgb(0x0c2332, 230));
        label(names[i], x, v, 16, i == active ? gold : paper, true);
    }
    rule(1058, 462, 320);
    label("Dawn guard", 896, 492, 20, gold);
    label("40 gold   /   15 wood", 896, 520, 16, muted);
    if (button(1107, 482, 105, 43, "Train", false,
               city.afford(recruit) && city.queued + city.units < city.capacity())) {
        city.train();
        save();
    }
    bar(896, 544, 323, 5, city.training / city.duration(), mint);
    label(city.queued ? "Training   " + to_string(city.queued) + " in queue"
                      : to_string(city.duration()) + " sec per unit",
          896, 571, 16, muted);
    if (button(895, 605, 326, 55, city.cleared == 3 ? "Isles secured" : "Plan attack", true,
               city.cleared < 3))
        go(Page::Plan);
    pane(30, 596, 806, 92);
    resource(0, 66, 634);
    resource(1, 242, 634);
    label("+" + to_string(int(city.ore)), 89, 633, 22, paper);
    label("+" + to_string(int(city.logs)), 265, 633, 22, paper);
    label(to_string(city.goldRate()) + " gold / sec", 55, 665, 15, muted);
    label(to_string(city.woodRate()) + " wood / sec", 229, 665, 15, muted);
    if (button(408, 617, 180, 49, "Collect", true, int(city.ore) || int(city.logs))) {
        city.gather();
        audio.play(Collect);
        save();
    }
    label("SLOT   0" + to_string(slot + 1), 701, 628, 16, gold, true, false, 2);
    if (button(628, 646, 145, 30, notice > 0 ? "Saved" : "Save game")) {
        save();
        if (saved)
            notice = 1.5f;
    }
    if (active >= 0) {
        const char *hint[] = {"Mine   /   +3 gold per second", "Sawmill   /   +2 wood per second",
                              "Barracks   /   +2 capacity, faster training",
                              "Star forge   /   +6 damage per shot"};
        rect(190, 552, 540, 40, rgb(0x0b1f2d, 230));
        label(hint[active], 460, 571, 18, paper, true);
    }
}
void Game::hud() {
    rect(391, 18, 498, 84, rgb(0x0c1829, 225));
    label(std::string(forts[stage]) + "   /   CORE", 640, 43, 21, paper, true);
    bar(417, 69, 446, 10, float(battle.coreHP) / battle.maxCore, rgb(0xf96861));
    if (battle.protectedCore()) {
        rect(434, 113, 412, 34, rgb(0x172030, 209));
        label("Shield active   /   Move within 10 m   (" +
                  to_string(int(ceilf((battle.eye - battle.core).length()))) + " m)",
              640, 129, 17, battle.shield > 0 ? gold : paper, true);
    }
    rect(28, 596, 340, 94, rgb(0x0b2130, 231));
    label("Guard #" + to_string(battle.hero.id), 50, 622, 20, paper);
    label(to_string(battle.hero.hp) + " HP", 250, 622, 20, mint);
    bar(50, 647, 293, 12, float(battle.hero.hp) / battle.maxHP, mint);
    label("LMB  /  " + std::string(1, char(cfg.key[4])) + "   Fire        ESC   Pause", 51, 675, 14,
          muted);
}
void Game::draw() {
    if (page == Page::FPS) {
        courtyard(battle, cfg.detail);
        hud();
        return;
    }
    bool victory = page == Page::Report && battle.result == Outcome::Victory;
    sky(time, cfg.detail, page == Page::March || page == Page::Report);
    if (victory && reportTime < 1.95f) {
        island({640, 362}, 1, time, cfg.detail, city, -1, &raid, reportTime);
        return;
    }
    if (page == Page::Home)
        home();
    else if (page == Page::March) {
        island({640, 362}, 1, time, cfg.detail, city, -1, &raid);
        pane(388, 555, 504, 131);
        label(forts[raid.fort], 640, 587, 25, paper, true, true);
        label("Cross the gate to take control", 640, 625, 18, mint, true);
        bar(430, 655, 420, 6, raid.squad[0].progress, gold);
    } else {
        Campaign demo;
        demo.level = {2, 2, 2, 2};
        if (page == Page::Report)
            island({880, 414}, 1, time, cfg.detail, city, -1, &raid, victory ? reportTime : -1);
        else
            island({871, 424}, 1.05f, time, cfg.detail, demo);
        if (page != Page::Menu)
            rect(0, 0, 1280, 720, rgb(0x041524, 167));
        switch (page) {
        case Page::Menu:
            menu();
            break;
        case Page::Settings:
            options();
            break;
        case Page::New:
        case Page::Load:
            slotScreen();
            break;
        case Page::Replace:
            pane(370, 218, 540, 284);
            label("Replace slot " + to_string(slot + 1) + "?", 640, 280, 32, paper, true, true);
            label("This starts a fresh campaign in this slot.", 640, 343, 19, muted, true);
            if (button(418, 405, 210, 48, "Cancel"))
                go(Page::New);
            if (button(650, 405, 210, 48, "Replace", true))
                openSlot(slot, true);
            break;
        case Page::Credits:
            pane(340, 137, 600, 446);
            crest(640, 224);
            label("Aurevale", 640, 309, 41, paper, true, true);
            label("Game design, code and artwork   /   Codex", 640, 372, 18, mint, true);
            label("Raylib   /   Ramon Santamaria & contributors", 640, 404, 18, muted, true);
            label("Type   /   Cinzel and Lato", 640, 435, 18, muted, true);
            if (button(505, 493, 270, 45, "Back"))
                go(Page::Menu);
            break;
        case Page::Plan: {
            stage = city.cleared;
            team = std::clamp(team, 1, std::max(1, std::min(city.units, maxTeam)));
            pane(335, 58, 610, 604);
            label("FORT    0" + to_string(stage + 1) + "   /   03", 640, 107, 16, gold, true, false,
                  3);
            label(forts[stage], 640, 164, 41, paper, true, true);
            label("Loot     " + price(loot[stage]), 640, 216, 19, mint, true);
            rule(640, 253, 447);
            if (button(429, 280, 60, 45, "-", false, team > 1))
                --team;
            if (button(792, 280, 60, 45, "+", false, team < std::min(city.units, maxTeam)))
                ++team;
            label(city.units ? to_string(team) + (team == 1 ? " guard" : " guards")
                             : "Train a guard first",
                  640, 302, 21, paper, true);
            label(to_string(city.health(team)) + " HP     /     " + to_string(city.power()) +
                      " damage per shot",
                  640, 364, 19, gold, true);
            label("Each extra guard adds 25 HP. Defeat costs the squad.", 640, 407, 17, muted,
                  true);
            label("Get within 10 m and fire at the floating core.", 640, 457, 20, paper, true);
            label(std::string{char(cfg.key[0]), char(cfg.key[2]), char(cfg.key[1]),
                              char(cfg.key[3])} +
                      "   Move      Mouse   Aim      Left click   Fire",
                  640, 498, 17, mint, true);
            if (button(388, 565, 223, 51, "Back"))
                go(Page::Home);
            if (button(641, 565, 247, 51, "Attack", true, city.units > 0) &&
                city.launch(team, raid)) {
                save();
                go(Page::March);
            }
            break;
        }
        case Page::Pause: {
            bool homeBase = paused == Page::Home;
            pane(388, 145, 504, 436);
            label("Paused", 640, 222, 38, paper, true, true);
            if (button(474, 282, 332, 54, "Resume", true))
                go(paused);
            if (button(474, 352, 332, 54, "Settings")) {
                back = Page::Pause;
                go(Page::Settings);
            }
            if (button(474, 422, 332, 54, homeBase ? "Save & Main Menu" : "Retreat")) {
                if (homeBase) {
                    save();
                    if (saved)
                        go(Page::Menu);
                } else {
                    city.finish(raid, false);
                    battle.result = Outcome::Defeat;
                    save();
                    go(Page::Report);
                }
            }
            if (!homeBase)
                label("Retreat costs your deployed guards.", 640, 525, 17, muted, true);
            break;
        }
        case Page::Report: {
            bool won = battle.result == Outcome::Victory;
            pane(316, 145, 648, 430);
            crest(640, 222);
            label(won ? (city.cleared == 3 ? "Isles secured" : "Victory") : "Defeat", 640, 307, 40,
                  paper, true, true);
            label(std::string(forts[stage]) + (won ? " has fallen. Your guards return."
                                                   : " still stands. Your squad was lost."),
                  640, 370, 19, muted, true);
            label(won ? "Loot     " + price(loot[stage]) : "Train new guards to try again.", 640,
                  415, 21, mint, true);
            if (button(484, 482, 312, 53, "Return home", true))
                go(Page::Home);
            break;
        }
        default:
            break;
        }
    }
    if (!saved) {
        rect(347, 2, 586, 31, ink);
        label("Save failed. Check folder permissions.", 640, 17, 17, gold, true);
    }
}
