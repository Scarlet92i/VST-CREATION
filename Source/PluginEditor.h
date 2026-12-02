#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// Look provisoire dessiné en code. Il sera remplacé par les images faites main (voir docs/VISUELS.md).
class LimailleLook : public juce::LookAndFeel_V4
{
public:
    LimailleLook();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
};

class LimailleEditor : public juce::AudioProcessorEditor
{
public:
    explicit LimailleEditor (LimailleProcessor&);
    ~LimailleEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Control
    {
        int param = 0;
        std::unique_ptr<juce::Slider> slider;
        std::unique_ptr<juce::ComboBox> combo;
        std::unique_ptr<juce::ToggleButton> toggle;
        std::unique_ptr<juce::Label> label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sa;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> ca;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> ba;
        juce::Component* main() const { return slider ? (juce::Component*) slider.get() : combo ? (juce::Component*) combo.get() : (juce::Component*) toggle.get(); }
    };
    struct Section { juce::String title; std::vector<int> params; bool big = false; juce::Rectangle<int> bounds; };

    LimailleProcessor& proc;
    LimailleLook look;
    juce::ComboBox presetBox;
    std::vector<Section> sections;
    std::vector<std::vector<int>> rows;  // indices de sections par rangée
    std::map<int, std::unique_ptr<Control>> controls;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LimailleEditor)
};
