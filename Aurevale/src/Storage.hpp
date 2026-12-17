#pragma once
#include "Campaign.hpp"
#include <filesystem>
#include <optional>
struct Settings {
    int resolution = 1, sound = 60, detail = 1, sensitivity = 5;
    std::array<int, 5> key{'W', 'S', 'A', 'D', 'F'};
};
class Storage {
    std::filesystem::path dir;
    std::filesystem::path file(int slot) const;

  public:
    explicit Storage(std::filesystem::path root);
    bool save(int slot, const Campaign &c) const;
    std::optional<Campaign> load(int slot) const;
    int latest() const;
    bool configure(const Settings &s) const;
    Settings settings() const;
};
