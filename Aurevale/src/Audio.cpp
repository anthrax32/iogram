#include "Audio.hpp"
#include <algorithm>
#include <cmath>
#include <vector>
void Audio::start() {
    InitAudioDevice();
    ready = IsAudioDeviceReady();
    if (!ready)
        return;
    for (int i = 0; i < 6; i++) {
        float freq[] = {520, 740, 330, 160, 440, 230};
        float duration[] = {.1f, .38f, .2f, .32f, 1.2f, 1.1f};
        std::vector<short> samples(int(duration[i] * 22050));
        double phase = 0;
        for (size_t j = 0; j < samples.size(); j++) {
            float t = float(j) / samples.size();
            float f = freq[i];
            if (i == Shot || i == Hurt)
                f *= 1.7f - 1.42f * t;
            if (i == Collect || i == Win || i == Loss) {
                float notes[] = {1, 1.25f, 1.5f, 2};
                f *= notes[i == Loss ? 3 - int(t * 4) : int(t * 4)];
            }
            phase += 2 * PI * f / 22050;
            samples[j] = short(12000 * std::min(1.f, t * 100) * (1 - t) *
                               (sin(phase) + .3 * sin(phase * 2.005)));
        }
        clips[i] = LoadSoundFromWave(Wave{(unsigned)samples.size(), 22050, 16, 1, samples.data()});
    }
}
void Audio::close() {
    if (ready) {
        for (auto clip : clips)
            UnloadSound(clip);
        CloseAudioDevice();
    }
}
