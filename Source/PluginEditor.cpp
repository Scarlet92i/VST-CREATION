#include "PluginEditor.h"
#include "dsp/Presets.h"
#include "Noms.h"

using namespace limaille;

namespace col
{
    const juce::Colour bg     { 0xff1b1916 };
    const juce::Colour panel  { 0xff26221e };
    const juce::Colour rust   { 0xffc8662f };
    const juce::Colour metal  { 0xffb9b3a7 };
    const juce::Colour text   { 0xffe8e0d2 };
}

LimailleLook::LimailleLook()
{
    setColour (juce::Slider::textBoxTextColourId, col::text);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Label::textColourId, col::text);
    setColour (juce::ComboBox::backgroundColourId, col::panel.brighter (0.1f));
    setColour (juce::ComboBox::textColourId, col::text);
    setColour (juce::ComboBox::outlineColourId, col::metal.withAlpha (0.4f));
    setColour (juce::PopupMenu::backgroundColourId, col::panel);
    setColour (juce::ToggleButton::tickColourId, col::rust);
    setColour (juce::ToggleButton::textColourId, col::text);
}

void LimailleLook::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos,
                                     float a0, float a1, juce::Slider&)
{
    auto r = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (4.f);
    const float rad = juce::jmin (r.getWidth(), r.getHeight()) * 0.5f;
    const auto c = r.getCentre();
    const float ang = a0 + pos * (a1 - a0);

    juce::Path track; track.addCentredArc (c.x, c.y, rad, rad, 0, a0, a1, true);
    g.setColour (col::metal.withAlpha (0.25f));
    g.strokePath (track, juce::PathStrokeType (3.f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    juce::Path val; val.addCentredArc (c.x, c.y, rad, rad, 0, a0, ang, true);
    g.setColour (col::rust);
    g.strokePath (val, juce::PathStrokeType (3.f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    g.setColour (col::panel.brighter (0.25f));
    g.fillEllipse (c.x - rad * 0.72f, c.y - rad * 0.72f, rad * 1.44f, rad * 1.44f);
    juce::Path needle; needle.addRoundedRectangle (-1.5f, -rad * 0.7f, 3.f, rad * 0.45f, 1.5f);
    g.setColour (col::text);
    g.fillPath (needle, juce::AffineTransform::rotation (ang).translated (c));
}

LimailleEditor::LimailleEditor (LimailleProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&look);

    sections = {
        { juce::String::fromUTF8 (kTitreCorps),      { OscLevel, OscShape, Fold, Sub } },
        { juce::String::fromUTF8 (kTitreSpectre),    { PartLevel, Inharm, Bright, PartDecay, Drift, Flutter, Spread } },
        { juce::String::fromUTF8 (kTitreMatiere),    { Noise, Dust, Strike, Comb } },
        { juce::String::fromUTF8 (kTitreMutation),   { Ring, RingRatio, Crush, Drive } },
        { juce::String::fromUTF8 (kTitreFiltre),     { Cutoff, Reso, EnvAmt, FltDecay, Accent } },
        { juce::String::fromUTF8 (kTitreEnveloppe),  { Attack, Decay, Sustain, Release } },
        { juce::String::fromUTF8 (kTitreEspace), { BrumeMix, BrumeSize, Glide, Gain, Mono } },
        { juce::String::fromUTF8 (kTitreModulation), { Lfo1Rate, Lfo1Shape, Lfo1Depth, Lfo2Rate, Lfo2Shape, Lfo2Depth, ChaosRate, ChaosDepth } },
        { juce::String::fromUTF8 (kTitreMacros), { Macro1, Macro2, Macro3, Macro4, Macro5, Macro6, Macro7, Macro8 }, true },
    };
    rows = { { 0, 1, 2 }, { 3, 4, 5, 6 }, { 7 }, { 8 } };

    for (auto& s : sections)
        for (int id : s.params)
        {
            auto c = std::make_unique<Control>();
            c->param = id;
            const auto& d = kParams[id];
            if (id == Mono)
            {
                c->toggle = std::make_unique<juce::ToggleButton> (juce::String::fromUTF8 (nomDe (id)));
                c->ba = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, d.id, *c->toggle);
            }
            else if (d.numChoices > 0)
            {
                c->combo = std::make_unique<juce::ComboBox>();
                if (auto* ch = dynamic_cast<juce::AudioParameterChoice*> (proc.apvts.getParameter (d.id)))
                    c->combo->addItemList (ch->choices, 1);
                c->ca = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, d.id, *c->combo);
            }
            else
            {
                c->slider = std::make_unique<juce::Slider> (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow);
                c->slider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 14);
                c->slider->setPopupDisplayEnabled (false, false, nullptr);
                c->sa = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, d.id, *c->slider);
            }
            const auto name = juce::String::fromUTF8 (nomDe (id));
            c->label = std::make_unique<juce::Label> ("", name);
            c->label->setJustificationType (juce::Justification::centred);
            c->label->setFont (juce::FontOptions (s.big ? 13.f : 11.5f, s.big ? juce::Font::bold : juce::Font::plain));
            addAndMakeVisible (c->main());
            addAndMakeVisible (*c->label);
            controls[id] = std::move (c);
        }

    for (int i = 0; i < kNumPresets; ++i) presetBox.addItem (kPresets[i].name, i + 1);
    presetBox.setSelectedId (proc.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.onChange = [this] { proc.setCurrentProgram (presetBox.getSelectedId() - 1); };
    addAndMakeVisible (presetBox);

    setResizable (true, true);
    setResizeLimits (900, 600, 1800, 1200);
    setSize (1100, 720);
}

LimailleEditor::~LimailleEditor() { setLookAndFeel (nullptr); }

void LimailleEditor::paint (juce::Graphics& g)
{
    g.fillAll (col::bg);
    g.setColour (col::rust);
    g.setFont (juce::FontOptions (30.f, juce::Font::bold));
    g.drawText ("LIMAILLE", 20, 8, 300, 40, juce::Justification::centredLeft);
    g.setColour (col::metal);
    g.setFont (juce::FontOptions (12.f));
    g.drawText (juce::String::fromUTF8 ("textures étranges mais jouables"), 190, 8, 300, 40, juce::Justification::centredLeft);

    for (auto& s : sections)
    {
        g.setColour (s.big ? col::panel.brighter (0.06f) : col::panel);
        g.fillRoundedRectangle (s.bounds.toFloat(), 6.f);
        g.setColour (s.big ? col::rust : col::metal);
        g.setFont (juce::FontOptions (11.f, juce::Font::bold));
        g.drawText (s.title, s.bounds.reduced (10, 4).removeFromTop (16), juce::Justification::centredLeft);
    }
}

void LimailleEditor::resized()
{
    auto area = getLocalBounds().reduced (12);
    auto header = area.removeFromTop (44);
    presetBox.setBounds (header.removeFromRight (260).reduced (0, 8));

    const float weights[] = { 1.f, 1.f, 0.8f, 1.25f };
    float total = 0; for (float w : weights) total += w;
    const int gap = 8;
    const int avail = area.getHeight() - gap * ((int) rows.size() - 1);

    for (size_t r = 0; r < rows.size(); ++r)
    {
        auto rowArea = area.removeFromTop ((int) (avail * weights[r] / total));
        area.removeFromTop (gap);
        int cells = 0; for (int si : rows[r]) cells += (int) sections[(size_t) si].params.size();
        const int usable = rowArea.getWidth() - gap * ((int) rows[r].size() - 1);
        for (size_t k = 0; k < rows[r].size(); ++k)
        {
            auto& s = sections[(size_t) rows[r][k]];
            const int w = (k + 1 == rows[r].size()) ? rowArea.getWidth()
                                                    : usable * (int) s.params.size() / cells;
            s.bounds = rowArea.removeFromLeft (w);
            rowArea.removeFromLeft (gap);

            auto inner = s.bounds.reduced (6).withTrimmedTop (16);
            const int cw = inner.getWidth() / (int) s.params.size();
            for (int id : s.params)
            {
                auto cell = inner.removeFromLeft (cw).reduced (2);
                auto& c = *controls[id];
                c.label->setBounds (cell.removeFromTop (16));
                if (c.slider) c.slider->setBounds (cell);
                else c.main()->setBounds (cell.withSizeKeepingCentre (juce::jmin (cell.getWidth(), 90), 24));
            }
        }
    }
}
