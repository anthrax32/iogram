#pragma once
#include "Art.hpp"
#include "Audio.hpp"
#include "Storage.hpp"
enum class Page {
    Menu,
    New,
    Load,
    Replace,
    Settings,
    Credits,
    Home,
    Plan,
    March,
    FPS,
    Pause,
    Report
};
struct Game {
    Storage db;
    Settings cfg;
    Audio audio;
    Campaign city;
    Raid raid;
    Battle battle;
    Page page = Page::Menu, paused = Page::Home, back = Page::Menu;
    int slot = 0, latest = -1, team = 1, binding = -1, stage = 0;
    bool quit = false, pendingResize = false, clicked = false, saved = true;
    float time = 0, autoSave = 0, reportTime = 0, notice = 0;
    V mouse{};
    std::array<std::optional<Campaign>, 3> slots;
    explicit Game(std::filesystem::path dir) : db(dir), cfg(db.settings()) { refresh(); }
    void refresh();
    void save();
    void openSlot(int index, bool create);
    void go(Page next);
    void resize();
    void update(float dt);
    void draw();
    void home();
    void options();
    void menu();
    void hud();
    void slotScreen();
    bool button(float x, float y, float w, float h, std::string caption, bool primary = false,
                bool enabled = true);
};
void loadFonts();
void freeFonts();
