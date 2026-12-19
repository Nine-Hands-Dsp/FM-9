// FM-9 (NINE HANDS | DSP) - hote de firmwares de la FM-1
// Fait tourner dans FM-9 les firmwares libres de la FM-1 compiles pour le web (WebAssembly autonome),
// avec le moteur wasm3 (licence MIT, dossier wasm3/). Deux interfaces sont reconnues :
//  - "sim_*" (fm1sim : Hortator...) : sim_init / sim_render / sim_audio / sim_btn / sim_key / sim_enc / sim_master / sim_fb ...
//  - "web_*" (famille Felucca : X0X, TRIBE, GHOULBOX...) : web_boot / web_render / web_out_l|r / web_buttons / web_keys ...
// Le firmware ne tourne que dans le thread audio (apres son demarrage) ; l'interface lui parle par une file sans verrou.
#pragma once
#include <JuceHeader.h>
#include "FwResampler.h"
#include <array>
#include <atomic>
#include <memory>
#include <vector>

struct M3Environment; struct M3Runtime; struct M3Module; struct M3Function;

namespace fm9
{
// interface commune : firmwares web (WasmFirmware, moteur wasm3) et paquets materiels .fwsc (HwFirmware,
// emulateur de la puce fm1-emu). L'editeur et le processeur ne voient que celle-ci.
class FirmwareHost
{
public:
    enum class Abi { sim, web, hw };
    static constexpr int fbW = 240, fbH = 240;
    static constexpr double fwRate = 44100.0;
    // marge d'avance de l'emulation de la puce (echantillons a 44,1 kHz) : plus grande = plus de latence mais aucun craquement
    static std::atomic<int>& hwMargin();
    static std::atomic<int>& hwMhz();
    static std::atomic<bool>& hwLatencyChanged();   // la marge a grandi seule : le processeur annonce la nouvelle latence
    static constexpr int maxMhz = 480;
    static int defaultMhz();                        // horloge par defaut enregistree (0 = Auto, sinon MHz)
    static int defaultBuffer();                     // marge par defaut enregistree, 0 = automatique
    static void saveDefaultMhz (int mhz);
    static void saveDefaultBuffer (bool automatic, int margin);
    static std::atomic<bool>& hwAutoMargin();       // marge qui grandit selon l'avance du DAW (calcul anticipe de Reaper)         // horloge emulee de la puce (240 = FM-1 ; plus haut pour les firmwares lourds)

    // firmware web (.wasm) ; storage = fichier de sauvegarde (flash) du firmware
    static std::unique_ptr<FirmwareHost> create (const void* wasm, size_t size, const juce::File& storage, juce::String& error);
    // paquet materiel (.fwsc), lance dans l'emulateur de la puce ; storage = secteurs de flash sauvegardes
    // mhz : horloge de la puce (0 = reglage hwMhz, et 240 s'il est sur Auto)
    static std::unique_ptr<FirmwareHost> createHardware (const void* fwsc, size_t size, const juce::File& storage, juce::String& error, int mhz = 0, int slice = 0);

    // ---- profil de chaque firmware materiel (fichier Firmware profiles.json) ----
    // minMhz : plus petite horloge sans retard du firmware (-1 inconnue, 0 : en retard meme a 480 MHz) ;
    // channels : canaux MIDI qui le font jouer (bit k = canal k+1, 0 inconnu) ; pcMhz : horloge retenue sur cet ordinateur
    // slice : tranche des deux coeurs retenue au calibrage (0 inconnue : 2048)
    struct Profile { int minMhz = -1; uint32_t channels = 0; int pcMhz = 0; int slice = 0; };
    static Profile profileOf (const juce::String& name);
    static void storeProfile (const juce::String& name, const Profile& p);
    static std::atomic<int>& profilesVersion();     // change a chaque profil enregistre (calibrage termine)
    static int recommendedMhz (int minMhz);         // 1,5 x l'horloge mini, de 80 a 240 MHz (240 si inconnue)
    // horloges que la puce emulee peut prendre en marche (diviseurs de 2880 MHz) : l'Auto passe de l'une a l'autre
    static int clockUp (int mhz);                   // la suivante au-dessus (maxMhz au plus)
    static int clockDown (int mhz);                 // la precedente en dessous (60 au moins)
    static int clockAtLeast (int mhz);              // la plus petite >= mhz
    static int clockFor (const Profile& p);         // horloge a utiliser : reglage manuel, sinon Auto
    // calibrage hors temps reel (quelques dizaines de secondes) : horloge mini et canaux MIDI ; false si le paquet ne demarre pas
    static bool calibrate (const void* fwsc, size_t size, int& minMhz, uint32_t& channels, int& slice);
    // calibre en arriere-plan un firmware sans profil, puis l'enregistre (un seul a la fois par firmware)
    static void calibrateAsync (const juce::String& name, juce::MemoryBlock pkg);
    static bool isCalibrating (const juce::String& name);
    static void abortCalibration (bool on);         // FM-9 se decharge : le calibrage en cours s'arrete aussitot
    // groupe de calcul audio de l'hote (macOS : coeurs rapides et echeances du DAW) : la machine s'y joint
    static void setAudioWorkgroup (const juce::AudioWorkgroup& wg);
    static bool isHardwarePackage (const void* data, size_t size);
    // apercu : demarre le firmware hors ecran (sans son, a pleine vitesse) et rend ce que montre son ecran
    // apres 'seconds' secondes de fonctionnement (thread d'arriere-plan)
    static juce::Image renderPreview (const void* data, size_t size, double seconds = 3.0, std::function<void (float)> progress = {},
                                      const std::atomic<bool>* cancel = nullptr);
    virtual ~FirmwareHost() = default;

    // ---- thread audio ----
    virtual void prepare (double /*hostRate*/, int /*block*/) {}
    virtual void render (float* left, float* right, int numSamples, double hostRate) = 0;
    // pos : place de l'evenement dans le bloc du DAW (echantillons)
    virtual void handleMidi (const juce::MidiMessage& m, int pos) = 0;
    virtual int latencySamples (double /*hostRate*/) const { return 0; }
    // change l'horloge de la puce en marche (le firmware garde son etat : preset, motif...) ; false si ce firmware
    // doit redemarrer pour cela (horloge de demarrage hors de la liste)
    virtual bool setClock (int /*mhz*/) { return false; }

    // ---- interface (n'importe quel thread) ----
    virtual void button (int index, bool down) = 0;     // 0-11 touches de fonction, 12 OCT-, 13 OCT+
    virtual void key (int index, bool down) = 0;        // 0 (F3) .. 26 (G5)
    virtual void encoder (int role, int steps) = 0;     // 0 SELECT, 1 ALGORITHM, 2 PRESETS, 3-6 KNOB1-4
    virtual void master (float normalised) = 0;
    virtual void releaseAll() = 0;

    // ---- etat lu par l'interface ----
    std::atomic<uint32_t> litButtons { 0 }, litKeys { 0 }, dimKeys { 0 };
    // luminosite de chaque LED (0-255, PWM comprise) et crete depuis la derniere lecture de l'interface,
    // pour qu'un eclair plus court qu'une image de l'ecran ne soit jamais perdu : 0-26 touches, 27-38 fonctions, 39-40 OCT
    static constexpr int numLeds = 41;
    std::array<std::atomic<uint8_t>, numLeds> ledLevel {}, ledPeak {};
    void publishLed (int i, float v)
    {
        const auto b = (uint8_t) juce::jlimit (0, 255, juce::roundToInt (v * 255.0f));
        ledLevel[(size_t) i].store (b);
        auto p = ledPeak[(size_t) i].load();
        while (b > p && ! ledPeak[(size_t) i].compare_exchange_weak (p, b)) {}
    }
    void publishBits (uint32_t buttons, uint32_t keys, uint32_t dim)     // firmwares qui ne donnent que allume / faible
    {
        for (int k = 0; k < 27; ++k) publishLed (k, (keys >> k) & 1u ? 1.0f : ((dim >> k) & 1u ? 0.12f : 0.0f));
        for (int b = 0; b < 14; ++b) publishLed (27 + b, (buttons >> b) & 1u ? 1.0f : 0.0f);
    }
    std::atomic<uint32_t> fbSerial { 0 };
    // surveillance en direct (firmwares materiels), chaque seconde : vitesse de l'emulation (temps emule / temps de calcul,
    // au-dessous de 1 l'ordinateur ne suit pas), echantillons manquants cote hote, demi-buffers rejoues par le firmware
    std::atomic<float> liveSpeed { 0.0f };
    std::atomic<int> liveStarved { 0 }, liveLate { 0 }, liveMhz { 0 }, liveSlice { 0 };
    virtual void copyScreen (juce::Image& dest) = 0;    // RGB565 -> image 240 x 240
    Abi abi() const { return kind; }
    virtual juce::String status() const { return {}; }  // erreur eventuelle (firmware arrete)

    // ---- sauvegarde (thread de messages, a appeler regulierement) ----
    virtual void saveIfDirty() = 0;

protected:
    FirmwareHost() = default;
    Abi kind = Abi::sim;
    JUCE_DECLARE_NON_COPYABLE (FirmwareHost)
};

class WasmFirmware : public FirmwareHost
{
public:
    static std::unique_ptr<WasmFirmware> make (const void* wasm, size_t size, const juce::File& storage, juce::String& error);
    ~WasmFirmware() override;

    void render (float* left, float* right, int numSamples, double hostRate) override;
    void handleMidi (const juce::MidiMessage& m, int pos) override;
    void button (int index, bool down) override { push (evButton, index, down ? 1 : 0); }
    void key (int index, bool down) override    { push (evKey, index, down ? 1 : 0); }
    void encoder (int role, int steps) override { push (evEnc, role, steps); }
    void master (float normalised) override     { masterNorm.store (juce::jlimit (0.0f, 1.0f, normalised)); }
    void releaseAll() override                  { push (evReleaseAll, 0, 0); }
    void copyScreen (juce::Image& dest) override;
    void saveIfDirty() override;

private:
    enum EvType { evButton, evKey, evEnc, evReleaseAll, evMidi };
    Abi wasmAbi() const { return kind; }
    struct Event { int type, a, b; };

    WasmFirmware() = default;
    bool start (const void* wasm, size_t size, juce::String& error);
    void push (int type, int a, int b);
    void applyEvents();
    void renderChunk (int frames);           // ajoute 'frames' echantillons du firmware dans l'anneau
    uint8_t* mem (size_t* size = nullptr);
    M3Function* fn (const char* name);
    bool call (M3Function* f, ...);
    uint32_t callU (M3Function* f);
    void captureScreen();
    void captureStorage (bool force);

    Abi kind = Abi::sim;
    M3Environment* env = nullptr;
    M3Runtime* rt = nullptr;
    M3Module* mod = nullptr;
    std::vector<uint8_t> wasmBytes;           // wasm3 garde un pointeur sur le code : il doit vivre avec le module

    // fonctions du firmware
    M3Function *fRender = nullptr, *fAudio = nullptr, *fOutL = nullptr, *fOutR = nullptr, *fBtn = nullptr, *fKey = nullptr,
               *fButtons = nullptr, *fKeys = nullptr, *fEnc = nullptr, *fMaster = nullptr, *fFb = nullptr, *fBlits = nullptr,
               *fLeds = nullptr, *fKeyLeds = nullptr, *fDimKeys = nullptr, *fMidi = nullptr,
               *fFlash = nullptr, *fFlashDirty = nullptr, *fFlashClean = nullptr,
               *fNor = nullptr, *fNorSize = nullptr, *fNorWrites = nullptr,
               *fStore = nullptr, *fStoreLen = nullptr, *fStoreSetLen = nullptr, *fStoreWrites = nullptr, *fNobj = nullptr, *fStoreMax = nullptr;
    bool fbSwapped = false;                   // famille Felucca : RGB565 a octets inverses (ordre de l'ecran)
    float masterMax = 1023.0f;

    // file interface -> audio
    juce::AbstractFifo fifo { 256 };
    std::array<Event, 256> events {};
    juce::SpinLock pushLock;                  // plusieurs producteurs possibles (interface, MIDI)
    uint32_t btnMask = 0, keyMask = 0;
    std::atomic<float> masterNorm { 0.7f };
    int lastMaster = -1;

    // anneau stereo a 44,1 kHz + reechantillonnage (sinc fenetre polyphase, FwResampler.h)
    static constexpr int ring = 8192;
    std::vector<float> rl = std::vector<float> (ring), rr = std::vector<float> (ring);
    FwResampler resampler;
    int64_t written = 0;                      // echantillons du firmware produits
    double readPos = 0.0;                     // position de lecture (echantillons du firmware)

    // ecran (double tampon) et sauvegarde
    std::array<std::array<uint16_t, fbW * fbH>, 2> fb {};
    std::atomic<int> fbFront { 0 };
    uint32_t lastBlits = 0xffffffffu;
    double sinceScreen = 1.0, sinceStorage = 0.0;
    std::vector<uint8_t> storageMirror;       // copie de la flash / NOR / objets sauvegardes
    std::atomic<bool> storageDirty { false };
    juce::SpinLock storageLock;
    uint32_t lastWrites = 0;
    juce::File storageFile;
};

// installation depuis GitHub : trouve le firmware (.wasm) publie par un depot (branche gh-pages, sinon depot)
struct FirmwareInstaller
{
    static juce::File folder();                                          // .../Nine Hands DSP/FM-9/Firmwares
    static bool parseRepo (const juce::String& text, juce::String& owner, juce::String& repo);
    // telecharge (thread d'arriere-plan) ; renvoie le fichier installe ou une erreur
    static juce::File install (const juce::String& owner, const juce::String& repo, juce::String& error,
                               std::function<void (const juce::String&)> progress = {});
    static int abiOf (const void* wasm, size_t size);                    // 1 sim, 2 web, 0 inconnu
    static juce::StringArray installed();
    static int remove (const juce::String& name);                         // supprime tout ce qui a ete installe pour ce firmware                                // noms des firmwares installes (.wasm, puis .fwsc + suffixe)
    static inline const juce::String hardwareSuffix { " (hardware)" };   // paquet materiel .fwsc, emule
    static juce::File installPackage (const juce::File& src, juce::String& error);   // .wasm ou .fwsc
};

// ------------------------------------------------------------------------------------------------ internet
// Toutes les connexions de FM-9 (catalogue, apercus, telechargements, The Firmware Hub, GitHub) passent ici :
// a la fermeture de la fenetre du catalogue ou au dechargement de FM-9, elles sont coupees net (comme Ampire 1.2.2),
// au lieu de faire attendre le DAW jusqu'a la fin d'une connexion lente (REAPER restait alors en memoire).
struct Net
{
    static std::atomic<bool>& closing();            // FM-9 se decharge : toute tache de fond s'arrete
    static std::atomic<int>& busy();                // taches de fond en cours (detachees)
    struct Task { Task() { busy().fetch_add (1); } ~Task() { busy().fetch_sub (1); } };
    // lit une URL (redirections suivies) ; s'arrete des que *cancel ou closing() ; progression 0-1 si la taille est connue
    static bool get (const juce::String& url, juce::MemoryBlock& out, juce::String& error, const juce::String& extraHeaders = {},
                     std::function<void (float)> progress = {}, const std::atomic<bool>* cancel = nullptr, int* status = nullptr,
                     int connectTimeoutMs = 15000);
    static void cancelFor (const std::atomic<bool>* cancel);   // coupe les connexions ouvertes avec ce drapeau
    static void shutdown (int waitMs = 1500);       // dernier FM-9 ferme : tout couper, attendre brievement les taches
    static bool stopped (const std::atomic<bool>* cancel) { return closing().load() || (cancel != nullptr && cancel->load()); }
};
} // namespace fm9
