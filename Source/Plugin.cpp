#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
using namespace juce;
#define Grid NoteGrid
struct Def { const char* id; float lo, hi, def; const char* choices; };
static const char* WAVES = "Sine,Triangle,Saw,Square";
static const char* TARGETS = "Off,Cutoff,Pitch,FM,Volume";
static const Def DEFS[] = {
 {"wa",0,3,2,WAVES},{"oct",-2,2,0},{"uni",1,7,1},{"det",0,60,12},{"wb",0,3,0,WAVES},{"semi",-24,36,12},{"lb",0,1,0},{"fm",0,8,0},
 {"cut",60,14000,3000},{"res",0.5f,12,3},{"fe",-4,6,2},{"fd",0.01f,1,0.12f},{"drv",0,1,0.2f},{"at",0.001f,0.3f,0.002f},{"dc",0.01f,0.8f,0.12f},{"su",0,1,0.2f},
 {"rl",0.005f,0.3f,0.03f},{"pa",-36,48,0},{"pt",0.005f,0.4f,0.05f},{"s1",0,3,0,WAVES},{"r1",0.25f,60,8},{"d1",0,1,0},{"t1",0,4,0,TARGETS},
 {"s2",0,3,2,WAVES},{"r2",0.25f,60,3},{"d2",0,1,0},{"t2",0,4,0,TARGETS},{"dl",0,0.7f,0.2f},{"fb",0,0.85f,0.35f},{"gate",0.1f,1,0.8f},{"vol",0,1,0.6f},{"bars",0,1,0,"16 bars,32 bars"}};

static const StringArray SOUNDS = StringArray::fromLines(R"(Liquid FM|wa=0 fm=3 cut=5000 res=6 t1=3 d1=0.7
Laser zap|pa=36 pt=0.04 cut=9000 res=7
Zip up|wa=3 pa=-30 pt=0.08 fe=4 cut=900 res=8
Sine drop|wa=0 pa=24 pt=0.12 fe=0 cut=12000
Bleep blob|wa=0 t1=2 r1=9 d1=0.5 s1=3
Acid squelch|cut=500 res=10 fe=4 drv=0.6
Metal gong|wa=0 semi=19 fm=5 dc=0.4 cut=9000
Wet drip|wa=0 pa=-19 pt=0.03 res=9 cut=1400 dl=0.4
Robot talk|wa=3 cut=1200 res=8 t1=1 r1=13 d1=0.8 s1=3
Alien chirp|wa=0 pa=17 pt=0.02 t1=2 r1=37 s1=2 d1=0.8
Glass pluck|wa=1 lb=0.3 semi=24 su=0 dc=0.2 cut=8000
Hyper saw|uni=7 det=28 cut=4500 su=0.6
Square grid|wa=3 su=0 dc=0.06 cut=6000 fe=0
Noise fry|semi=1 fm=8 cut=7000 drv=0.8
Bubble sine|wa=0 t1=1 r1=12 d1=0.8 res=10 cut=900
Hollow tube|wa=3 lb=0.6 wb=3 semi=7 cut=1800
Dark growl|oct=-1 fm=2 semi=0 cut=700 t1=3 r1=6 d1=0.9 drv=0.7
Siren rise|wa=1 pa=-12 pt=0.35 su=0.8 t1=2 r1=7 d1=0.1
Digital rain|wa=0 semi=31 fm=2 su=0 dc=0.05 dl=0.5
Rubber bounce|wa=0 pa=12 pt=0.09 fm=1 semi=-12
Tin whistle|wa=0 oct=2 cut=12000 t1=2 r1=9 d1=0.15
Vowel worm|cut=900 res=9 t1=1 r1=5 d1=0.9 su=0.7
Crystal FM|wa=0 semi=28 fm=1.5 dc=0.3 dl=0.45
Gated stab|uni=3 det=20 t1=4 r1=19 s1=3 d1=1 su=0.8
Sweep FX|oct=-1 uni=5 det=40 fe=6 fd=0.9 cut=200 res=7 su=0.7 gate=1
Spring|wa=1 pa=7 pt=0.15 t1=2 r1=33 d1=0.6 dl=0.3
Insect|wa=3 oct=1 t1=4 r1=52 s1=3 d1=1
Sonar|wa=0 su=0 dc=0.5 dl=0.65 fb=0.7 fe=0
Chip arp|wa=3 cut=14000 fe=0 su=0.5 gate=0.5
War horn|wb=2 lb=0.7 semi=7 at=0.04 su=0.9 cut=1500 drv=0.5)");

static const StringArray PATTERNS = StringArray::fromLines(R"(Full grid|xxxxxxxxxxxxxxxx|0|0
Offbeat fire|..x...x...x...x.|1|10
Rolling three|xx.xx.xx.xx.xx.x|2|0
Gallop|x.xxx.xxx.xxx.xx|1|0
Zap call|x.......x..x....|3|30
Liquid run|xxxxxxxxxxxxxxxx|4|5
Broken code|x..x.x...x.x..x.|5|30
Fives|x....x....x....x|2|20
Sevens|x......x......x.|3|40
Stutter|xx......xx..x...|0|80
Climb|x.x.x.x.x.x.x.x.|6|0
Fall|xxx.xxx.xxx.xxx.|7|0
Question answer|x.xx.x..........|1|20
Sparse bleeps|...x.......x..x.|5|20
Triple burst|x...x...x...x...|3|100
Tribal|x..x..x.x..x..x.|2|0
Arp up|xxxxxxxxxxxxxxxx|6|0
Arp bounce|xxxxxxxxxxxxxxxx|8|0
Glitch storm|xx.x.xxx..xx.x.x|5|50
Half step|x.......x.......|4|0
Ping pong|x.x.x.x.x.x.x.x.|9|0
Machine|x.xx.xx.x.xx.xx.|0|15
Drip line|.x...x.x..x...x.|4|0
Hyper roll|xxxxxxxxxxxxxxxx|2|40
Ghost|...xx......xx...|8|30
Melody hook|x..x..x.x.x..x..|10|0
Long phrase|x...x.x...x.x...|10|0
Zip fills|............xxxx|6|60
Cascade|xxxxxxxx........|7|20
War march|x.x.xx..x.x.xx..|1|25)");

static int midiNote(int degree) { static const int s[] = {0,1,3,5,7,8,10}; return 40 + 12 * (degree / 7) + s[degree % 7]; }
static float blep(float p, float d) { if (p < d) { p /= d; return p+p-p*p-1; } if (p > 1-d) { p = (p-1)/d; return p*p+p+p+1; } return 0; }
static float wave(int w, float p, float d) {
  if (w == 0) return std::sin(MathConstants<float>::twoPi * p);
  if (w == 1) return 4 * std::abs(p - 0.5f) - 1;
  if (w == 2) return 2*p - 1 - blep(p, d);
  return (p < 0.5f ? 1.f : -1.f) + blep(p, d) - blep(std::fmod(p + 0.5f, 1.f), d);
}

class Proc : public AudioProcessor {
public:
  AudioProcessorValueTreeState state;
  std::atomic<int> notes[512];   // -1 empty, else degree + 32 * ratchet
  std::atomic<int> playStep { -1 };
  std::atomic<bool> preview { false };

  static AudioProcessorValueTreeState::ParameterLayout layout() {
    AudioProcessorValueTreeState::ParameterLayout l;
    for (auto& d : DEFS) {
      if (d.choices) l.add(std::make_unique<AudioParameterChoice>(ParameterID{d.id,1}, d.id, StringArray::fromTokens(d.choices, ",", ""), (int) d.def));
      else { NormalisableRange<float> r(d.lo, d.hi); if (String(d.id) == "oct" || String(d.id) == "uni") r.interval = 1;
             if (d.lo > 0 && d.hi / d.lo > 40) r.setSkewForCentre(std::sqrt(d.lo * d.hi));
             l.add(std::make_unique<AudioParameterFloat>(ParameterID{d.id,1}, d.id, r, d.def)); }
    }
    return l;
  }
  Proc() : AudioProcessor(BusesProperties().withOutput("Out", AudioChannelSet::stereo(), true)), state(*this, nullptr, "S", layout()) { loadPattern(5); }

  float get(const char* id) { return state.getRawParameterValue(id)->load(); }
  void set(const String& id, float v) { auto* p = state.getParameter(id); p->setValueNotifyingHost(p->convertTo0to1(v)); }
  void loadSound(int i) {
    for (auto& d : DEFS) if (String(d.id) != "bars" && String(d.id) != "vol") set(d.id, d.def);
    for (auto& t : StringArray::fromTokens(SOUNDS[i].fromFirstOccurrenceOf("|", false, false), " ", ""))
      set(t.upToFirstOccurrenceOf("=", false, false), t.fromFirstOccurrenceOf("=", false, false).getFloatValue());
  }
  void loadPattern(int i) {
    auto f = StringArray::fromTokens(PATTERNS[i], "|", "");
    const int shape = f[2].getIntValue(), roll = f[3].getIntValue();
    Random rng(i * 977 + 13); int motif[16]; for (int& m : motif) m = rng.nextInt(14);
    for (int s = 0; s < 512; ++s) {
      const int b = s / 16, x = s % 16; const bool fill = b % 8 == 7 && x > 11;
      notes[s] = -1; if (f[1][x] != 'x' && ! fill) continue;
      const int tri[] = {0,4,7}, up[] = {0,4,7,11,14,11,7,4}, mel[] = {0,2,4,7,4,2,9,7};
      const int shapes[] = {0, x%3 ? 0 : 7, tri[x%3], x ? 12-x%5 : 14, motif[x]%5 + (x>>2), motif[x], x%8 + b%4, 15-x%8-b%4, up[x%8], x%4<2 ? 0 : 14, mel[(x+(b&2))%8]};
      const int d = (b%4 == 3 && x > 7) ? motif[(x+b)%16] : shapes[shape];
      const int r = fill ? 2 : (rng.nextInt(100) < roll && (x%4 == 3 || roll > 70)) ? 2 + rng.nextInt(3) : 1;
      notes[s] = jlimit(0, 21, d) + 32 * r;
    }
  }

  void prepareToPlay(double sr, int) override {
    rate = sr; filter.prepare({sr, 1, 1}); filter.setType(dsp::StateVariableTPTFilterType::lowpass); filter.reset();
    echo.assign((size_t) (sr * 2), 0.f); write = 0; amp = 0; freePos = 0;
  }
  void releaseResources() override {}
  void processBlock(AudioBuffer<float>& buf, MidiBuffer&) override {
    ScopedNoDenormals nd; buf.clear();
    double bpm = 145, ppq = 0; bool host = false;
    if (auto* head = getPlayHead()) if (auto pos = head->getPosition()) {
      if (auto b = pos->getBpm()) bpm = *b;
      if (auto q = pos->getPpqPosition()) if (pos->getIsPlaying()) { ppq = *q; host = true; }
    }
    const bool run = host || preview.load();
    if (! run) { playStep = -1; freePos = 0; }
    const int len = get("bars") > 0.5f ? 512 : 256, wa = (int) get("wa"), wb = (int) get("wb"), uni = roundToInt(get("uni"));
    const float sr = (float) rate, stepSec = (float) (15.0 / bpm);
    const size_t delay = jlimit<size_t>(1, echo.size() - 1, (size_t) (stepSec * 3 * sr));
    for (int i = 0; i < buf.getNumSamples(); ++i) {
      float target = 0, x = 0;
      if (run) {
        const double pos = host ? ppq * 4 + i / (stepSec * rate) : freePos;
        if (! host) freePos += 1.0 / (stepSec * rate);
        const int step = (int) (((long long) std::floor(pos) % len + len) % len);
        playStep = step;
        const int n = notes[step].load();
        if (n >= 0) {
          const int r = n / 32;
          const float sub = (float) (pos - std::floor(pos)) * r, local = sub - std::floor(sub), t = local * stepSec / r;
          const float at = get("at"), su = get("su");
          target = t < at ? t / at : su + (1 - su) * std::exp(-3 * (t - at) / get("dc"));
          const float over = (local - get("gate")) * stepSec / r; if (over > 0) target *= std::exp(-5 * over / get("rl"));
          float cutMod = 0, pitchMod = 0, fmMod = 0, volMod = 1;
          for (int j = 0; j < 2; ++j) {
            const bool a = j == 0; const float depth = get(a ? "d1" : "d2");
            const float l = wave((int) get(a ? "s1" : "s2"), std::fmod(t * get(a ? "r1" : "r2"), 1.f), 0.0001f) * depth;
            switch ((int) get(a ? "t1" : "t2")) { case 1: cutMod += 3*l; break; case 2: pitchMod += 12*l; break; case 3: fmMod += 3*l; break; case 4: volMod *= jmax(0.f, 1 + 0.9f*l); break; default: break; }
          }
          const float semis = pitchMod + get("pa") * std::exp(-4 * t / get("pt")) + 12 * get("oct");
          const float f = 440.f * std::pow(2.f, (midiNote(n % 32) - 69 + semis) / 12);
          const float fb = jmin(0.45f, f * std::pow(2.f, get("semi") / 12) / sr);
          phaseB += fb; phaseB -= std::floor(phaseB);
          const float b = wave(wb, phaseB, fb), fm = jmax(0.f, get("fm") + fmMod);
          for (int u = 0; u < uni; ++u) {
            const float det = uni > 1 ? (u / (uni - 1.f) - 0.5f) * 2 * get("det") : 0;
            const float inc = jlimit(-0.45f, 0.45f, f * std::pow(2.f, det / 1200) * (1 + fm * b) / sr);
            phase[u] += inc; phase[u] -= std::floor(phase[u]);
            x += wave(wa, phase[u], std::abs(inc) + 0.0001f);
          }
          x = x / std::sqrt((float) uni) + b * get("lb");
          if ((i & 15) == 0) {
            filter.setCutoffFrequency(jlimit(30.f, 0.45f * sr, get("cut") * std::pow(2.f, get("fe") * std::exp(-4 * t / get("fd")) + cutMod)));
            filter.setResonance(get("res"));
          }
          target *= volMod;
        }
      }
      amp += 0.02f * (target - amp);
      const float drive = 1 + get("drv") * 12;
      const float dry = std::tanh(filter.processSample(0, x) * amp * drive * 0.5f) / std::tanh(drive * 0.5f);
      const float wet = echo[(write + echo.size() - delay) % echo.size()];
      echo[write] = dry + wet * get("fb"); write = (write + 1) % echo.size();
      const float out = std::tanh(dry + wet * get("dl")) * get("vol");
      for (int c = 0; c < buf.getNumChannels(); ++c) buf.setSample(c, i, out);
    }
  }

  void getStateInformation(MemoryBlock& m) override {
    auto t = state.copyState(); StringArray a; for (auto& n : notes) a.add(String(n.load()));
    t.setProperty("notes", a.joinIntoString(","), nullptr);
    if (auto x = t.createXml()) copyXmlToBinary(*x, m);
  }
  void setStateInformation(const void* data, int size) override {
    if (auto x = getXmlFromBinary(data, size)) {
      auto t = ValueTree::fromXml(*x); auto a = StringArray::fromTokens(t["notes"].toString(), ",", "");
      if (a.size() == 512) for (int i = 0; i < 512; ++i) notes[i] = a[i].getIntValue();
      state.replaceState(t);
    }
  }
  const String getName() const override { return "Sequencer War"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  double getTailLengthSeconds() const override { return 3; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const String getProgramName(int) override { return {}; }
  void changeProgramName(int, const String&) override {}
  bool hasEditor() const override { return true; }
  AudioProcessorEditor* createEditor() override;
private:
  dsp::StateVariableTPTFilter<float> filter;
  std::vector<float> echo; size_t write = 0;
  double rate = 44100, freePos = 0; float phase[7] {}, phaseB = 0, amp = 0;
};

struct Grid : Component {
  Proc& p; int bar = 0; bool roll = false;
  Grid(Proc& pr) : p(pr) {}
  void paint(Graphics& g) override {
    const float w = getWidth() / 16.f, h = getHeight() / 22.f;
    for (int x = 0; x < 16; ++x) {
      const int s = bar * 16 + x, n = p.notes[s].load();
      for (int y = 0; y < 22; ++y) { g.setColour(Colour(p.playStep == s ? 0xff5a3000 : (x/4)%2 ? 0xff1c130a : 0xff100b06)); g.fillRect(x*w, y*h, w-1, h-1); }
      if (n >= 0) { g.setColour(Colour(0xffff7a00)); const int r = n / 32; for (int k = 0; k < r; ++k) g.fillRect(x*w + k*w/r + 1, (21 - n%32)*h + 1, w/r - 2, h - 3); }
    }
  }
  void mouseDown(const MouseEvent& e) override {
    const int x = jlimit(0, 15, e.x * 16 / getWidth()), d = 21 - jlimit(0, 21, e.y * 22 / getHeight()), s = bar * 16 + x, n = p.notes[s].load();
    if (roll || e.mods.isRightButtonDown()) { if (n >= 0) p.notes[s] = n % 32 + 32 * (n / 32 % 4 + 1); }
    else p.notes[s] = (n >= 0 && n % 32 == d) ? -1 : d + 32;
    repaint();
  }
};

class Editor : public AudioProcessorEditor, Timer {
  Proc& p; Grid grid; LookAndFeel_V4 look;
  ComboBox sounds, patterns; Slider barPick { Slider::IncDecButtons, Slider::TextBoxLeft };
  ToggleButton play { "Preview" }, roll { "Roll mode" }; TextButton midi { "Export MIDI" };
  OwnedArray<Slider> knobs; OwnedArray<ComboBox> boxes; OwnedArray<Label> labels; std::vector<Component*> controls;
  OwnedArray<AudioProcessorValueTreeState::SliderAttachment> sa; OwnedArray<AudioProcessorValueTreeState::ComboBoxAttachment> ca;
  std::unique_ptr<FileChooser> chooser;
public:
  Editor(Proc& pr) : AudioProcessorEditor(pr), p(pr), grid(pr) {
    const Colour orange(0xffff7a00), black(0xff000000), text(0xffffe7cc);
    look.setColour(Slider::rotarySliderFillColourId, orange); look.setColour(Slider::thumbColourId, Colour(0xffffb000));
    look.setColour(Slider::rotarySliderOutlineColourId, Colour(0xff4a2a0a)); look.setColour(ComboBox::backgroundColourId, black);
    look.setColour(ComboBox::outlineColourId, orange); look.setColour(TextButton::buttonColourId, black);
    look.setColour(Label::textColourId, text); look.setColour(PopupMenu::highlightedBackgroundColourId, orange);
    setLookAndFeel(&look);
    for (auto* c : std::initializer_list<Component*>{&grid, &sounds, &patterns, &barPick, &play, &roll, &midi}) addAndMakeVisible(c);
    for (int i = 0; i < 30; ++i) { sounds.addItem(SOUNDS[i].upToFirstOccurrenceOf("|", false, false), i + 1); patterns.addItem(PATTERNS[i].upToFirstOccurrenceOf("|", false, false), i + 1); }
    sounds.setTextWhenNothingSelected("Sound preset"); patterns.setTextWhenNothingSelected("Pattern preset");
    sounds.onChange = [this] { p.loadSound(sounds.getSelectedId() - 1); };
    patterns.onChange = [this] { p.loadPattern(patterns.getSelectedId() - 1); grid.repaint(); };
    barPick.setRange(1, 32, 1); barPick.onValueChange = [this] { grid.bar = (int) barPick.getValue() - 1; grid.repaint(); };
    play.setToggleState(p.preview, dontSendNotification); play.onClick = [this] { p.preview = play.getToggleState(); };
    roll.onClick = [this] { grid.roll = roll.getToggleState(); };
    midi.onClick = [this] { exportMidi(); };
    const StringArray names = StringArray::fromTokens("A wave,Octave,Hyper,Detune,B wave,B semi,B level,FM depth,Cutoff,Resonance,Filter env,Filter decay,Drive,Attack,Decay,Sustain,Release,Pitch amt,Pitch time,LFO1 wave,LFO1 rate,LFO1 depth,LFO1 target,LFO2 wave,LFO2 rate,LFO2 depth,LFO2 target,Delay,Feedback,Gate,Master,Length", ",", "");
    int i = 0;
    for (auto& d : DEFS) {
      if (d.choices) { auto* b = boxes.add(new ComboBox()); b->addItemList(StringArray::fromTokens(d.choices, ",", ""), 1);
                       ca.add(new AudioProcessorValueTreeState::ComboBoxAttachment(p.state, d.id, *b)); controls.push_back(b); }
      else { auto* s = knobs.add(new Slider(Slider::RotaryHorizontalVerticalDrag, Slider::TextBoxBelow)); s->setTextBoxStyle(Slider::TextBoxBelow, false, 60, 16);
             sa.add(new AudioProcessorValueTreeState::SliderAttachment(p.state, d.id, *s)); s->setNumDecimalPlacesToDisplay(2); controls.push_back(s); }
      auto* l = labels.add(new Label({}, names[i++])); l->setJustificationType(Justification::centred);
      addAndMakeVisible(controls.back()); addAndMakeVisible(l);
    }
    setSize(1040, 760); startTimerHz(30);
  }
  ~Editor() override { setLookAndFeel(nullptr); }
  void timerCallback() override { grid.repaint(); }
  void exportMidi() {
    chooser = std::make_unique<FileChooser>("Export MIDI", File(), "*.mid");
    chooser->launchAsync(FileBrowserComponent::saveMode | FileBrowserComponent::warnAboutOverwriting, [this](const FileChooser& c) {
      if (c.getResult() == File()) return;
      MidiMessageSequence seq; const int len = p.get("bars") > 0.5f ? 512 : 256;
      for (int s = 0; s < len; ++s) { const int n = p.notes[s]; if (n < 0) continue; const int r = n / 32;
        for (int k = 0; k < r; ++k) { seq.addEvent(MidiMessage::noteOn(1, midiNote(n % 32), 0.8f), s*24 + k*24/r);
                                      seq.addEvent(MidiMessage::noteOff(1, midiNote(n % 32)), s*24 + (k+1)*24/r - 1); } }
      MidiFile f; f.setTicksPerQuarterNote(96); f.addTrack(seq);
      auto file = c.getResult().withFileExtension("mid"); file.deleteFile(); FileOutputStream out(file); if (out.openedOk()) f.writeTo(out);
    });
  }
  void paint(Graphics& g) override {
    g.fillAll(Colours::black); g.setColour(Colour(0xffff7a00));
    g.setFont(Font(FontOptions(30.f, Font::bold | Font::italic))); g.drawText("SEQUENCER WAR", 12, 8, 300, 36, Justification::centredLeft);
  }
  void resized() override {
    sounds.setBounds(320, 12, 180, 28); patterns.setBounds(508, 12, 180, 28); play.setBounds(696, 12, 90, 28);
    roll.setBounds(788, 12, 110, 28); midi.setBounds(906, 12, 120, 28);
    barPick.setBounds(12, 50, 160, 24); grid.setBounds(12, 80, 1016, 330);
    for (int i = 0; i < (int) controls.size(); ++i) {
      const int x = 12 + (i % 11) * 92, y = 420 + (i / 11) * 112;
      labels[i]->setBounds(x, y, 92, 18);
      if (dynamic_cast<ComboBox*>(controls[(size_t) i])) controls[(size_t) i]->setBounds(x + 4, y + 40, 84, 26);
      else controls[(size_t) i]->setBounds(x + 8, y + 18, 76, 86);
    }
  }
};
AudioProcessorEditor* Proc::createEditor() { return new Editor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Proc(); }
