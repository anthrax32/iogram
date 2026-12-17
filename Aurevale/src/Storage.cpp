#include "Storage.hpp"
#include <fstream>
#include <iomanip>
#include <sstream>
namespace fs = std::filesystem;
namespace {
// Write a complete replacement before moving the previous checkpoint aside.
bool replace(const fs::path &path, const std::string &contents) {
    auto tmp = path, backup = path;
    tmp += ".tmp";
    backup += ".bak";
    std::ofstream out(tmp);
    out << contents;
    out.close();
    if (!out)
        return false;
    std::error_code ec;
    bool old = fs::exists(path, ec);
    if (old) {
        fs::remove(backup, ec);
        fs::rename(path, backup, ec);
        if (ec)
            return false;
    }
    fs::rename(tmp, path, ec);
    if (!ec)
        return true;
    if (old)
        fs::rename(backup, path, ec);
    return false;
}
} // namespace
Storage::Storage(fs::path root) : dir(std::move(root)) {
    std::error_code ec;
    fs::create_directories(dir, ec);
}
fs::path Storage::file(int slot) const {
    return dir / ("slot" + std::to_string(slot + 1) + ".sav");
}
bool Storage::save(int slot, const Campaign &c) const {
    std::ostringstream out;
    out << "AV1 " << c.gold << ' ' << c.wood << ' ' << c.units << ' ' << c.queued << ' ' << c.serial
        << ' ' << c.cleared;
    for (int l : c.level)
        out << ' ' << l;
    out << std::setprecision(9) << ' ' << c.ore << ' ' << c.logs << ' ' << c.training << " END\n";
    return replace(file(slot), out.str());
}
std::optional<Campaign> Storage::load(int slot) const {
    for (auto suffix : {"", ".bak"}) {
        auto path = file(slot);
        path += suffix;
        std::ifstream in(path);
        Campaign c;
        std::string version, end;
        in >> version >> c.gold >> c.wood >> c.units >> c.queued >> c.serial >> c.cleared;
        for (int &l : c.level)
            in >> l;
        in >> c.ore >> c.logs >> c.training >> end;
        if (!in || version != "AV1" || end != "END")
            continue;
        if (std::any_of(c.level.begin(), c.level.end(), [](int l) { return l < 0 || l > 3; }) ||
            c.level[Barracks] < 1)
            continue;
        if (c.gold < 0 || c.gold > 999999 || c.wood < 0 || c.wood > 999999 || c.cleared < 0 ||
            c.cleared > 3 || c.serial < 0 || c.serial > 100000000 || c.units < 0 || c.units > 8 ||
            c.queued < 0 || c.queued > 8 || c.units + c.queued > c.capacity() ||
            !(c.ore >= 0 && c.ore <= 300 && c.logs >= 0 && c.logs <= 300 && c.training >= 0 &&
              c.training <= 6))
            continue;
        return c;
    }
    return {};
}
int Storage::latest() const {
    int index = -1;
    auto newest = fs::file_time_type::min();
    for (int i = 0; i < 3; i++)
        if (load(i)) {
            std::error_code ec;
            auto time = fs::last_write_time(file(i), ec);
            if (index < 0 || time > newest) {
                index = i;
                newest = time;
            }
        }
    return index;
}
bool Storage::configure(const Settings &s) const {
    std::ostringstream out;
    out << s.resolution << ' ' << s.sound << ' ' << s.detail << ' ' << s.sensitivity;
    for (int k : s.key)
        out << ' ' << k;
    return replace(dir / "settings.ini", out.str());
}
Settings Storage::settings() const {
    std::ifstream in(dir / "settings.ini");
    Settings s;
    in >> s.resolution >> s.sound >> s.detail >> s.sensitivity;
    for (int &k : s.key)
        in >> k;
    if (!in || s.resolution < 0 || s.resolution > 3 || s.sound < 0 || s.sound > 100 ||
        s.sound % 10 != 0 || s.detail < 0 || s.detail > 1 || s.sensitivity < 1 ||
        s.sensitivity > 10)
        return {};
    for (int k : s.key)
        if (k < 'A' || k > 'Z' || std::count(s.key.begin(), s.key.end(), k) != 1)
            return {};
    return s;
}
