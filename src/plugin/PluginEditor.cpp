// Editor (A-011, D-020): one control per mxg::parameterTable() row, grouped, plus a fretboard strip driven by the
// processor's lock-free view at 30 Hz. Nothing here runs on the audio thread.
#include "PluginEditor.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "PluginProcessor.h"

namespace {
constexpr int kWidth = 900, kHeight = 560, kStripHeight = 150;

struct Group {
    const char* title;
    std::vector<const char*> keys;
    int row;
};
const std::vector<Group>& groups() {
    static const std::vector<Group> g = {
        {"Instrument", {"instrument", "scale"}, 0},
        {"Exciter", {"topology", "mode", "drive", "position", "driver_bw", "pluck", "pluck_angle"}, 0},
        {"Strings", {"sustain", "brightness", "bend_range"}, 1},
        {"Pickup", {"pickup_type", "pickup_pos", "aperture", "coil_l_scale", "coil_c_scale", "volume", "tone"}, 1},
        {"Output", {"output_gain"}, 1},
    };
    return g;
}

const juce::Colour kBack(0xff15181d), kPanel(0xff1f242b), kAccent(0xffe8a33d), kText(0xffd8dde3), kDim(0xff7d8794);
}  // namespace

struct MagneticExciterEditor::Impl {
    struct Control {
        const mxg::ParamSpec* spec = nullptr;
        int group = 0;
        juce::Label label;
        std::unique_ptr<juce::Slider> slider;
        std::unique_ptr<juce::ComboBox> combo;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sliderAttachment;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> comboAttachment;
    };

    explicit Impl(MagneticExciterProcessor& p, juce::Component& owner) : proc(p) {
        for (const auto& s : mxg::parameterTable()) {
            auto c = std::make_unique<Control>();
            c->spec = &s;
            for (std::size_t gi = 0; gi < groups().size(); ++gi)
                for (const char* k : groups()[gi].keys)
                    if (s.key == k) c->group = static_cast<int>(gi);
            c->label.setText(juce::String(std::string(s.name)), juce::dontSendNotification);
            c->label.setJustificationType(juce::Justification::centred);
            c->label.setColour(juce::Label::textColourId, kText);
            c->label.setFont(juce::FontOptions(12.0f));
            owner.addAndMakeVisible(c->label);
            const juce::String key(std::string(s.key));
            if (s.kind == mxg::ParamKind::Choice) {
                c->combo = std::make_unique<juce::ComboBox>();
                auto* prm = dynamic_cast<juce::AudioParameterChoice*>(p.parameters().getParameter(key));
                if (prm != nullptr) c->combo->addItemList(prm->choices, 1);
                owner.addAndMakeVisible(*c->combo);
                c->comboAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
                    p.parameters(), key, *c->combo);
            } else {
                c->slider = std::make_unique<juce::Slider>(juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow);
                c->slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 74, 16);
                c->slider->setNumDecimalPlacesToDisplay(s.max - s.min >= 100.f ? 1 : 3);
                c->slider->setColour(juce::Slider::rotarySliderFillColourId, kAccent);
                c->slider->setColour(juce::Slider::textBoxTextColourId, kText);
                c->slider->setTextValueSuffix(s.unit.empty() ? juce::String() : juce::String(" ") + juce::String(std::string(s.unit)));
                owner.addAndMakeVisible(*c->slider);
                c->sliderAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                    p.parameters(), key, *c->slider);
            }
            controls.push_back(std::move(c));
        }
    }

    MagneticExciterProcessor& proc;
    std::vector<std::unique_ptr<Control>> controls;
    mxg::EngineView view;
    std::array<juce::Rectangle<int>, 5> groupBounds;
    juce::Rectangle<int> strip;
};

MagneticExciterEditor::MagneticExciterEditor(MagneticExciterProcessor& p)
    : AudioProcessorEditor(p), impl_(std::make_unique<Impl>(p, *this)) {
    setResizable(true, true);
    setResizeLimits(kWidth / 2, kHeight / 2, kWidth * 2, kHeight * 2);
    getConstrainer()->setFixedAspectRatio(static_cast<double>(kWidth) / kHeight);
    setSize(kWidth, kHeight);
    startTimerHz(30);
}

MagneticExciterEditor::~MagneticExciterEditor() { stopTimer(); }

int MagneticExciterEditor::controlCount() const { return static_cast<int>(impl_->controls.size()); }

void MagneticExciterEditor::timerCallback() {
    impl_->view = impl_->proc.latestView();
    repaint(impl_->strip);
}

void MagneticExciterEditor::resized() {
    auto area = getLocalBounds().reduced(8);
    impl_->strip = area.removeFromBottom(getHeight() * kStripHeight / kHeight);
    area.removeFromBottom(6);
    const int rowH = area.getHeight() / 2;
    for (int row = 0; row < 2; ++row) {
        auto r = area.removeFromTop(rowH);
        int items = 0;
        for (const auto& g : groups())
            if (g.row == row) items += static_cast<int>(g.keys.size());
        const int itemW = r.getWidth() / std::max(1, items);
        for (std::size_t gi = 0; gi < groups().size(); ++gi) {
            if (groups()[gi].row != row) continue;
            const int n = static_cast<int>(groups()[gi].keys.size());
            auto gb = r.removeFromLeft(itemW * n);
            impl_->groupBounds[gi] = gb;
            auto inner = gb.reduced(2, 0);
            inner.removeFromTop(20);  // group title
            int x = inner.getX();
            for (const char* key : groups()[gi].keys)
                for (auto& c : impl_->controls)
                    if (c->spec->key == key) {
                        auto cell = juce::Rectangle<int>(x, inner.getY(), itemW - 4, inner.getHeight());
                        c->label.setBounds(cell.removeFromTop(18));
                        if (c->slider) c->slider->setBounds(cell.reduced(2));
                        if (c->combo) c->combo->setBounds(cell.removeFromTop(26).reduced(2, 0));
                        x += itemW;
                    }
        }
    }
}

void MagneticExciterEditor::paint(juce::Graphics& g) {
    g.fillAll(kBack);
    for (std::size_t gi = 0; gi < groups().size(); ++gi) {
        const auto b = impl_->groupBounds[gi].toFloat().reduced(2.0f);
        g.setColour(kPanel);
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(kAccent);
        g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
        g.drawText(groups()[gi].title, b.withHeight(20.0f).reduced(8.0f, 0.0f), juce::Justification::centredLeft);
    }

    // fretboard strip: nut at the left, bridge at the right, fret f at 1 - 2^(-f/12) of the open scale length
    const auto strip = impl_->strip.toFloat().reduced(2.0f);
    g.setColour(kPanel);
    g.fillRoundedRectangle(strip, 6.0f);
    const auto board = strip.reduced(14.0f, 14.0f);
    auto xAt = [&](double pos) { return board.getX() + static_cast<float>(pos) * board.getWidth(); };
    const auto inst = static_cast<mxg::Instrument>(
        static_cast<int>(std::lround(impl_->proc.parameters().getRawParameterValue("instrument")->load())));
    const int nStrings = static_cast<int>(mxg::strings(inst).size());
    g.setColour(kDim);
    for (int f = 0; f <= 24; ++f) {
        const float x = xAt(1.0 - std::pow(2.0, -f / 12.0));
        g.drawLine(x, board.getY(), x, board.getBottom(), f == 0 ? 3.0f : 1.0f);
    }
    auto yOf = [&](int s) { return board.getBottom() - (s + 0.5f) * board.getHeight() / nStrings; };
    const auto& view = impl_->view;
    for (int s = 0; s < nStrings; ++s) {
        const auto& v = view.strings[static_cast<std::size_t>(s)];
        g.setColour(v.sounding ? kAccent : kDim);
        g.drawLine(board.getX(), yOf(s), board.getRight(), yOf(s), 1.0f + 0.4f * static_cast<float>(nStrings - s) / nStrings * 3.0f);
        if (v.sounding) {
            const float fx = v.fret == 0 ? board.getX() + 6.0f
                                         : 0.5f * (xAt(1.0 - std::pow(2.0, -(v.fret - 1) / 12.0)) + xAt(1.0 - std::pow(2.0, -v.fret / 12.0)));
            const float r = 5.0f + 6.0f * std::min(1.0f, v.level);
            g.fillEllipse(fx - r, yOf(s) - r, 2 * r, 2 * r);
        }
    }
    // exciter position (EBow centre, or the driver of the mounted topologies)
    const float ex = xAt(1.0 - static_cast<double>(view.exciterFraction));
    g.setColour(juce::Colours::white.withAlpha(0.35f));
    g.fillRect(ex - 6.0f, board.getY() - 6.0f, 12.0f, board.getHeight() + 12.0f);
}
