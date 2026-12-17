#include "Battle.hpp"
#include "Storage.hpp"
#include <fstream>
#include <iostream>
#define CHECK(expr)                                                                                \
    do {                                                                                           \
        if (!(expr)) {                                                                             \
            std::cerr << "failed line " << __LINE__ << ": " << #expr << "\n";                      \
            return 1;                                                                              \
        }                                                                                          \
    } while (false)
int main() {
    Campaign c;
    CHECK(c.build(Mine) && c.build(Mill));
    c.tick(10);
    c.gather();
    CHECK(c.gold == 195 && c.wood == 130);
    CHECK(c.train() && c.train() && c.train() && !c.train());
    c.tick(18);
    CHECK(c.units == 4 && c.queued == 0);
    Raid r;
    CHECK(!c.launch(5, r) && c.launch(2, r) && !c.launch(1, r));
    std::swap(r.squad[0], r.squad[1]);
    CHECK(r.advance(3.9f) == -1 && r.advance(.11f) == 1);
    Battle b;
    b.enter(r, 1);
    CHECK(b.hero.id == 1 && b.hero.hp == 125);
    b.shoot();
    CHECK(b.coreHP == b.maxCore && b.shield > 0);
    CHECK(b.blocked({4, 1, 4}) && b.blocked({-11, 1, 0}));
    CHECK(b.obstruction({4, 1, 10}, {0, 0, -1}) < 6);
    auto money = c.gold;
    b.eye.z = 3;
    for (int i = 0; i < 2400; i++)
        b.step(1.f / 60, {});
    CHECK(b.result == Outcome::Defeat && c.finish(r, false) && c.gold == money && c.cleared == 0 &&
          c.units == 2);
    for (int stage = 0; stage < 3; stage++) {
        if (stage == 2) {
            CHECK(c.build(Forge) && c.build(Forge) && c.train() && c.train());
            c.tick(12);
        }
        CHECK(c.launch(c.units, r) && r.advance(4) == 0);
        b.enter(r, 0);
        // Walk, use the right lane to pass the final barricade, and fire at the core.
        for (int i = 0; i < 600 && b.result == Outcome::Fighting; i++) {
            Input input{};
            if (stage == 2 && i < 24)
                input.side = 1;
            else if (b.eye.z > (stage == 2 ? -.2f : 3.5f))
                input.forward = 1;
            input.turn = atan2f(-b.eye.x, b.eye.z + 6) - b.yaw;
            if (stage == 2 && b.eye.z > 0)
                input.turn = -b.yaw;
            input.shoot = true;
            b.step(1.f / 60, input);
        }
        CHECK(b.result == Outcome::Victory);
        money = c.gold;
        CHECK(c.finish(r, true) && !c.finish(r, true) && c.gold == money + loot[stage].gold &&
              c.cleared == stage + 1);
    }
    CHECK(!c.launch(1, r));
    Storage db("test-files");
    CHECK(db.save(0, c) && db.load(0)->cleared == 3 && db.latest() == 0);
    CHECK(db.save(0, c));
    std::ofstream("test-files/slot1.sav") << "invalid";
    CHECK(db.load(0)->gold == c.gold);
    Settings cfg;
    cfg.key[0] = 'Z';
    CHECK(db.configure(cfg) && db.settings().key[0] == 'Z');
    std::cout << "All checks passed\n";
}
