#include "Game.hpp"
void Game::refresh() {
    latest = db.latest();
    for (int i = 0; i < 3; i++)
        slots[i] = db.load(i);
}
void Game::save() {
    saved = db.save(slot, city);
    autoSave = 0;
}
void Game::openSlot(int index, bool create) {
    slot = index;
    city = create ? Campaign{} : *slots[slot];
    raid = {};
    team = 1;
    save();
    go(Page::Home);
}
void Game::go(Page next) {
    clicked = false;
    if (page == Page::FPS && next != page)
        EnableCursor();
    if (next == Page::FPS && page != next)
        DisableCursor();
    page = next;
    if (next == Page::Report)
        reportTime = 0;
    if (next == Page::Menu)
        refresh();
}
void Game::resize() {
    int widths[] = {960, 1280, 1600, 1920};
    int width = widths[cfg.resolution], height = width * 9 / 16;
    int monitor = GetCurrentMonitor();
    while ((width > GetMonitorWidth(monitor) || height + 65 > GetMonitorHeight(monitor)) &&
           width > 800) {
        width -= 16;
        height = width * 9 / 16;
    }
    SetWindowSize(width, height);
    auto pos = GetMonitorPosition(monitor);
    SetWindowPosition(int(pos.x) + std::max(0, (GetMonitorWidth(monitor) - width) / 2),
                      int(pos.y) + std::max(30, (GetMonitorHeight(monitor) - height) / 2));
}
void Game::update(float dt) {
    time += dt;
    notice = std::max(0.f, notice - dt);
    if (page == Page::Report)
        reportTime += dt;
    bool esc = IsKeyPressed(KEY_ESCAPE);
    if (page == Page::Settings && binding >= 0) {
        if (esc) {
            binding = -1;
            return;
        }
        int k = GetKeyPressed();
        if (k >= 'A' && k <= 'Z') {
            for (int &other : cfg.key)
                if (other == k)
                    other = cfg.key[binding];
            cfg.key[binding] = k;
            binding = -1;
        }
        return;
    }
    if (esc || (page == Page::FPS && !IsWindowFocused())) {
        switch (page) {
        case Page::Home:
        case Page::FPS:
        case Page::March:
            paused = page;
            go(Page::Pause);
            break;
        case Page::Pause:
            go(paused);
            break;
        case Page::Settings:
            cfg = db.settings();
            if (audio.ready)
                SetMasterVolume(cfg.sound / 100.f);
            go(back);
            break;
        case Page::Report:
        case Page::Plan:
            go(Page::Home);
            break;
        case Page::Replace:
            go(Page::New);
            break;
        case Page::New:
        case Page::Credits:
        case Page::Load:
            go(Page::Menu);
            break;
        default:
            break;
        }
        return;
    }
    if (page == Page::Home || page == Page::Plan) {
        int was = city.units;
        city.tick(dt);
        if (was != city.units)
            audio.play(Collect);
        autoSave += dt;
        if (autoSave >= 10)
            save();
    } else if (page == Page::March) {
        int first = raid.advance(dt);
        if (first >= 0) {
            battle.enter(raid, first);
            go(Page::FPS);
        }
    } else if (page == Page::FPS) {
        auto keys = cfg.key;
        auto mouseDelta = GetMouseDelta();
        float speed = cfg.sensitivity * .0005f;
        Input input{float(IsKeyDown(keys[0]) - IsKeyDown(keys[1])),
                    float(IsKeyDown(keys[3]) - IsKeyDown(keys[2])), mouseDelta.x * speed,
                    -mouseDelta.y * speed,
                    IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsKeyDown(keys[4])};
        int health = battle.hero.hp;
        battle.step(dt, input);
        if (battle.cooldown == .25f)
            audio.play(Shot);
        if (health != battle.hero.hp)
            audio.play(Hurt);
        if (battle.result != Outcome::Fighting) {
            bool won = battle.result == Outcome::Victory;
            stage = raid.fort;
            city.finish(raid, won);
            save();
            audio.play(won ? Win : Loss);
            go(Page::Report);
        }
    }
}
