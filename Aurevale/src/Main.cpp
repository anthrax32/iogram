#include "Game.hpp"
#include "rlgl.h"
#include <cstdlib>
namespace {
std::filesystem::path saveFolder() {
#ifdef _WIN32
    if (auto local = _wgetenv(L"LOCALAPPDATA"))
        return std::filesystem::path(local) / "Aurevale";
#endif
    return std::filesystem::absolute("AurevaleSaves");
}
} // namespace
int main() {
    Game game(saveFolder());
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(960, 540, "Aurevale | Siege of the Sky Isles");
    if (!IsWindowReady())
        return 1;
    SetWindowMinSize(800, 450);
    ChangeDirectory(GetApplicationDirectory());
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    game.resize();
    game.audio.start();
    if (game.audio.ready)
        SetMasterVolume(game.cfg.sound / 100.f);
    loadFonts();
    RenderTexture2D canvas{};
    while (!game.quit && !WindowShouldClose()) {
        float scale = std::min(GetScreenWidth() / 1280.f, GetScreenHeight() / 720.f);
        if (scale <= 0) {
            WaitTime(.05);
            continue;
        }
        float dx = (GetScreenWidth() - 1280 * scale) / 2,
              dy = (GetScreenHeight() - 720 * scale) / 2;
        game.mouse = {(GetMouseX() - dx) / scale, (GetMouseY() - dy) / scale};
        game.clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        game.update(std::min(.05f, GetFrameTime()));
        // Use one 16:9 framebuffer. Low renders 44% fewer pixels.
        int width = game.cfg.detail ? 1280 : 960;
        if (canvas.texture.width != width) {
            if (canvas.id)
                UnloadRenderTexture(canvas);
            canvas = LoadRenderTexture(width, width * 9 / 16);
            SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);
        }
        BeginTextureMode(canvas);
        // Keep logical positions and hit tests unchanged at both render sizes.
        rlMatrixMode(RL_PROJECTION);
        rlLoadIdentity();
        rlOrtho(0, 1280, 720, 0, 0, 1);
        rlMatrixMode(RL_MODELVIEW);
        ClearBackground(ink);
        game.draw();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
        DrawTexturePro(canvas.texture,
                       {0, 0, float(canvas.texture.width), -float(canvas.texture.height)},
                       {dx, dy, 1280 * scale, 720 * scale}, {0, 0}, 0, WHITE);
        EndBlendMode();
        EndDrawing();
        if (game.pendingResize) {
            game.resize();
            game.pendingResize = false;
        }
    }
    if (game.page == Page::Home || game.page == Page::Plan ||
        (game.page == Page::Pause && game.paused == Page::Home))
        game.save();
    UnloadRenderTexture(canvas);
    freeFonts();
    game.audio.close();
    CloseWindow();
}
