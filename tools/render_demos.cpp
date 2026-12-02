// Rendu hors ligne des démos : un WAV par preset, sans JUCE.
// g++ -O2 -std=c++17 -I../Source tools/render_demos.cpp -o render_demos && ./render_demos demos
#include "dsp/Engine.h"
#include "dsp/Presets.h"
#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>

using namespace limaille;

struct Ev { double beat, len; int note; float vel; };

static void writeWav(const std::string& path, const std::vector<float>& L, const std::vector<float>& R, int sr) {
    FILE* f = std::fopen(path.c_str(), "wb"); if (!f) { std::perror(path.c_str()); return; }
    const uint32_t n = (uint32_t) L.size(), data = n * 4, riff = 36 + data, fmtLen = 16, rate = sr, byteRate = sr * 4;
    const uint16_t pcm = 1, ch = 2, align = 4, bits = 16;
    std::fwrite("RIFF", 1, 4, f); std::fwrite(&riff, 4, 1, f); std::fwrite("WAVEfmt ", 1, 8, f);
    std::fwrite(&fmtLen, 4, 1, f); std::fwrite(&pcm, 2, 1, f); std::fwrite(&ch, 2, 1, f); std::fwrite(&rate, 4, 1, f);
    std::fwrite(&byteRate, 4, 1, f); std::fwrite(&align, 2, 1, f); std::fwrite(&bits, 2, 1, f);
    std::fwrite("data", 1, 4, f); std::fwrite(&data, 4, 1, f);
    for (uint32_t i = 0; i < n; ++i) {
        int16_t s[2] = { (int16_t) std::clamp(L[i] * 32767.f, -32767.f, 32767.f), (int16_t) std::clamp(R[i] * 32767.f, -32767.f, 32767.f) };
        std::fwrite(s, 2, 2, f);
    }
    std::fclose(f);
}

// motifs
static std::vector<Ev> dnbMelody() { // mineur, 2 mesures x2
    const int n[] = { 50, 53, 57, 55, 53, 50, 48, 50 };
    const double b[] = { 0, 0.75, 1.5, 2.5, 3.0, 4.0, 5.5, 6.5 };
    const double l[] = { 0.7, 0.7, 0.9, 0.45, 0.9, 1.4, 0.9, 1.3 };
    std::vector<Ev> e; for (int r = 0; r < 2; ++r) for (int i = 0; i < 8; ++i) e.push_back({ b[i] + r * 8, l[i], n[i], i % 3 == 0 ? 0.95f : 0.7f });
    return e;
}
static std::vector<Ev> pads() {
    const int ch[4][3] = { { 50, 57, 64 }, { 46, 53, 62 }, { 43, 50, 58 }, { 45, 52, 60 } };
    std::vector<Ev> e; for (int c = 0; c < 4; ++c) for (int k = 0; k < 3; ++k) e.push_back({ c * 4.0, 3.9, ch[c][k], 0.8f });
    return e;
}
static std::vector<Ev> reese() {
    const int n[] = { 38, 38, 41, 36, 38, 43, 41, 36 };
    std::vector<Ev> e; for (int i = 0; i < 8; ++i) e.push_back({ i * 2.0, i % 2 ? 1.5 : 1.95, n[i], 0.8f });
    return e;
}
static std::vector<Ev> acid() { // 16e, avec slides (notes qui se chevauchent) et accents
    const int n[16] = { 36, 36, 48, 36, 39, 36, 46, 36, 36, 43, 36, 48, 41, 36, 39, 51 };
    const bool slide[16] = { 0,0,1,0,0,0,1,0,0,1,0,0,1,0,0,1 };
    const bool acc[16] = { 1,0,0,0,1,0,0,1,0,0,1,0,0,0,1,0 };
    std::vector<Ev> e;
    for (int r = 0; r < 4; ++r) for (int i = 0; i < 16; ++i)
        e.push_back({ r * 4.0 + i * 0.25, slide[i] ? 0.3 : 0.15, n[i], acc[i] ? 1.f : 0.6f });
    return e;
}
static std::vector<Ev> stabs() {
    std::vector<Ev> e; const int n[] = { 45, 45, 48, 45, 43 };
    const double b[] = { 0, 0.75, 1.5, 2.5, 3.25 };
    for (int r = 0; r < 4; ++r) for (int i = 0; i < 5; ++i) e.push_back({ r * 4.0 + b[i], 0.2, n[i], i == 0 ? 1.f : 0.75f });
    return e;
}

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "demos";
    const int sr = 48000;
    struct Job { int preset; double bpm; std::vector<Ev> ev; const char* file; };
    std::vector<Job> jobs = {
        { 1, 174, reese(), "01_reese_rouille" },
        { 2, 174, pads(), "02_pad_amen_brumeux" },
        { 3, 174, dnbMelody(), "03_cloches_de_quai" },
        { 4, 174, reese(), "04_sub_glitch" },
        { 5, 174, pads(), "05_nappe_de_station" },
        { 6, 174, dnbMelody(), "06_melo_verre_pile" },
        { 7, 174, stabs(), "07_break_poussiere" },
        { 8, 145, acid(), "08_acide_rouille_303" },
        { 9, 160, reese(), "09_mentale_hurlante" },
        { 10, 150, stabs(), "10_tekno_metal_stab" },
        { 11, 180, acid(), "11_scie_hardtek" },
    };
    for (auto& j : jobs) {
        Engine eng; eng.prepare(sr);
        applyPreset(j.preset, [&](int p, float v) { eng.setParam(p, v); });
        eng.setTransport(j.bpm, 0.0, true);
        double endBeat = 0; for (auto& e : j.ev) endBeat = std::max(endBeat, e.beat + e.len);
        const double spb = 60.0 / j.bpm * sr;
        const size_t total = (size_t) ((endBeat * spb) + sr * 3.0);
        struct Point { size_t t; bool on; int note; float vel; };
        std::vector<Point> pts;
        for (auto& e : j.ev) { pts.push_back({ (size_t) (e.beat * spb), true, e.note, e.vel }); pts.push_back({ (size_t) ((e.beat + e.len) * spb), false, e.note, 0 }); }
        std::stable_sort(pts.begin(), pts.end(), [](auto& a, auto& b) { return a.t < b.t || (a.t == b.t && !a.on && b.on); });
        std::vector<float> L(total), R(total);
        size_t pos = 0, pi = 0;
        while (pos < total) {
            while (pi < pts.size() && pts[pi].t <= pos) { auto& p = pts[pi++]; if (p.on) eng.noteOn(p.note, p.vel); else eng.noteOff(p.note); }
            size_t next = pi < pts.size() ? std::min(total, pts[pi].t) : total;
            next = std::min(next, pos + 512);
            if (next == pos) next = pos + 1;
            eng.process(&L[pos], &R[pos], (int) (next - pos));
            pos = next;
        }
        float peak = 0, rms = 0; for (size_t i = 0; i < total; ++i) { peak = std::max(peak, std::fabs(L[i])); rms += L[i] * L[i]; }
        rms = std::sqrt(rms / total);
        std::printf("%-26s peak %.2f  rms %.3f  %s\n", j.file, peak, rms, kPresets[j.preset].name);
        writeWav(dir + "/" + j.file + ".wav", L, R, sr);
    }
}
