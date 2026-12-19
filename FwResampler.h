#pragma once
// FM-9 : conversion de la sortie 44,1 kHz des firmwares vers la frequence du DAW (48, 88,2, 96 kHz...).
// Sinc fenetre (Kaiser) polyphase, 64 coefficients, 512 phases interpolees : reponse plate jusqu'a 20 kHz
// et images / repliements sous -80 dB (l'interpolation cubique d'avant laissait des images vers -30 dB
// et attenuait le haut du spectre). A 44,1 kHz : les echantillons passent tels quels.
// Le noyau est centre : il lit kHalf echantillons avant et apres la position, sans retard ajoute
// (la machine produit de toute facon le son plusieurs centaines d'echantillons en avance).
#include <cmath>
#include <cstdint>
#include <vector>

class FwResampler
{
public:
    static constexpr int kTaps = 64, kHalf = kTaps / 2, kPhases = 512;
    static constexpr double kPi = 3.14159265358979323846;      // (M_PI n existe pas sous MSVC)

    FwResampler() : table ((size_t) (kPhases + 1) * kTaps, 0.0f) { build (1.0); }

    // ratio = frequence du DAW / frequence du firmware ; au-dessous de 1, la coupure descend avec la
    // frequence du DAW (anti-repliement). Sans allocation : appelable sur le thread audio.
    void setRatio (double outOverIn)
    {
        const double c = outOverIn >= 1.0 ? 1.0 : outOverIn;
        if (std::abs (c - cut) > 1e-9) build (c);
        bypass = std::abs (outOverIn - 1.0) < 1e-9;
    }

    bool isBypass() const { return bypass; }

    // valeur du signal a la position k + t (0 <= t < 1) d'un anneau de taille puissance de deux
    // (mask = taille - 1) ; lit les echantillons k - kHalf + 1 .. k + kHalf
    float at (const float* ring, int64_t mask, int64_t k, float t) const
    {
        if (bypass) return ring[(size_t) (k & mask)];
        const float fp = t * (float) kPhases;
        int ph = (int) fp;
        if (ph >= kPhases) ph = kPhases - 1;
        const float w = fp - (float) ph;
        const float* a = &table[(size_t) ph * kTaps];
        const float* b = a + kTaps;
        const int64_t base = k - kHalf + 1;
        float s = 0.0f;
        for (int j = 0; j < kTaps; ++j)
        {
            const float h = a[j] + w * (b[j] - a[j]);
            s += h * ring[(size_t) ((base + j) & mask)];
        }
        return s;
    }

    // les deux canaux a la meme position : les coefficients ne sont calcules qu'une fois
    void stereo (const float* l, const float* r, int64_t mask, int64_t k, float t, float& outL, float& outR) const
    {
        if (bypass) { outL = l[(size_t) (k & mask)]; outR = r[(size_t) (k & mask)]; return; }
        const float fp = t * (float) kPhases;
        int ph = (int) fp;
        if (ph >= kPhases) ph = kPhases - 1;
        const float w = fp - (float) ph;
        const float* a = &table[(size_t) ph * kTaps];
        const float* b = a + kTaps;
        const int64_t base = k - kHalf + 1;
        float sl = 0.0f, sr = 0.0f;
        for (int j = 0; j < kTaps; ++j)
        {
            const float h = a[j] + w * (b[j] - a[j]);
            const size_t idx = (size_t) ((base + j) & mask);
            sl += h * l[idx];
            sr += h * r[idx];
        }
        outL = sl; outR = sr;
    }

private:
    static double bessel0 (double x)
    {
        double s = 1.0, term = 1.0;
        for (int k = 1; k < 40; ++k) { term *= (x / (2.0 * k)) * (x / (2.0 * k)); s += term; if (term < 1e-12 * s) break; }
        return s;
    }

    void build (double c)
    {
        // coupure : 22,05 kHz pour un DAW a 44,1 kHz ou plus (transition 20 -> 24 kHz), proportionnelle en dessous
        cut = c;
        const double fc = 0.5 * c;                       // en fraction de la frequence d'entree
        const double beta = 7.86;                        // Kaiser, ~80 dB
        const double i0b = bessel0 (beta);
        for (int p = 0; p <= kPhases; ++p)
        {
            const double t = (double) p / kPhases;       // position fractionnaire entre k et k + 1
            double sum = 0.0;
            float* row = &table[(size_t) p * kTaps];
            for (int j = 0; j < kTaps; ++j)
            {
                const double x = (double) (j - kHalf + 1) - t;          // distance a l'echantillon base + j
                const double r = x / (kHalf + 0.0);
                const double win = std::abs (r) >= 1.0 ? 0.0 : bessel0 (beta * std::sqrt (1.0 - r * r)) / i0b;
                const double arg = 2.0 * fc * x;
                const double sinc = std::abs (arg) < 1e-12 ? 1.0 : std::sin (kPi * arg) / (kPi * arg);
                const double h = 2.0 * fc * sinc * win;
                row[j] = (float) h;
                sum += h;
            }
            for (int j = 0; j < kTaps; ++j) row[j] = (float) (row[j] / sum);     // gain 1 a toutes les phases
        }
    }

    std::vector<float> table;
    double cut = -1.0;
    bool bypass = true;
};
