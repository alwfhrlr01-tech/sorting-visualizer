
#include "raylib.h"
#include <vector>
#include <algorithm>
#include <random>
#include <math.h>

const int W = 800, H = 600, N = 60;
std::vector<int> arr(N);
std::vector<int> steps_i, steps_j;
int stepIdx = 0;
bool sorted = false;

void generateArray() {
    for (int i = 0; i < N; i++) arr[i] = (i + 1) * (H - 100) / N;
    std::shuffle(arr.begin(), arr.end(), std::mt19937{std::random_device{}()});
    steps_i.clear(); steps_j.clear();
    stepIdx = 0; sorted = false;

    std::vector<int> tmp = arr;
    for (int i = 1; i < N; i++) {
        int j = i;
        while (j > 0 && tmp[j-1] > tmp[j]) {
            steps_i.push_back(j);
            steps_j.push_back(j-1);
            std::swap(tmp[j], tmp[j-1]);
            j--;
        }
    }
}

Sound makeBeep(float freq) {
    Wave wave;
    wave.frameCount = 8820;
    wave.sampleRate = 44100;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = (short*)MemAlloc(wave.frameCount * sizeof(short));
    short* data = (short*)wave.data;
    for (int s = 0; s < (int)wave.frameCount; s++) {
        float t = (float)s / wave.sampleRate;
        float env = 1.0f - (float)s / wave.frameCount;
        data[s] = (short)(env * 28000 * sinf(2.0f * PI * freq * t));
    }
    Sound sound = LoadSoundFromWave(wave);
    MemFree(wave.data);
    return sound;
}

int main() {
    InitWindow(W, H, "Insertion Sort Visualizer");
    SetTargetFPS(60);
    InitAudioDevice();
    generateArray();

    // Pre-generate 60 suara berdasarkan tinggi bar
    const int SOUND_COUNT = 60;
    Sound sounds[SOUND_COUNT];
    for (int i = 0; i < SOUND_COUNT; i++) {
        float freq = 200.0f + (i / (float)SOUND_COUNT) * 800.0f;
        sounds[i] = makeBeep(freq);
    }

    int active_i = -1, active_j = -1;

    while (!WindowShouldClose()) {
        if (stepIdx < (int)steps_i.size()) {
            active_i = steps_i[stepIdx];
            active_j = steps_j[stepIdx];
            std::swap(arr[active_i], arr[active_j]);

            // Play suara sesuai tinggi bar
            int soundIdx = (int)(arr[active_i] / (float)(H - 100) * (SOUND_COUNT - 1));
            soundIdx = std::max(0, std::min(SOUND_COUNT - 1, soundIdx));
            PlaySound(sounds[soundIdx]);

            stepIdx++;
        }

        if (stepIdx >= (int)steps_i.size()) sorted = true;
        if (IsKeyPressed(KEY_R)) generateArray();

        BeginDrawing();
        Color bg = {13, 13, 20, 255};
        ClearBackground(bg);

        DrawText("INSERTION SORT by ALWI", 20, 20, 28, WHITE);
        DrawText(sorted ? "SORTED! Press R to reset" : "SORTING...", 20, 55, 16, sorted ? GREEN : GRAY);

        int barW = W / N;
        for (int i = 0; i < N; i++) {
            Color c;
            if (sorted) c = {0, 212, 160, 255};
            else if (i == active_i || i == active_j) c = WHITE;
            else c = {0, 180, 130, 255};
            DrawRectangle(i * barW, H - arr[i] - 50, barW - 2, arr[i], c);
        }

        DrawText("Press R to reset", W - 180, H - 30, 16, GRAY);
        EndDrawing();
    }

    for (int i = 0; i < SOUND_COUNT; i++) UnloadSound(sounds[i]);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}