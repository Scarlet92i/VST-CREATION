#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "dsp/Presets.h"
#include "Noms.h"

using namespace limaille;

juce::AudioProcessorValueTreeState::ParameterLayout LimailleProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (int p = 0; p < NumParams; ++p)
    {
        const auto& d = kParams[p];
        const juce::ParameterID id { d.id, 1 };
        const auto name = juce::String::fromUTF8 (nomDe (p));
        if (d.numChoices == 2 && p == Mono)
        {
            layout.add (std::make_unique<juce::AudioParameterBool> (id, name, d.def > 0.5f));
        }
        else if (d.numChoices > 0)
        {
            juce::StringArray names;
            const char* const* src = (p == Lfo1Shape || p == Lfo2Shape) ? kShapeNames : kRateNames;
            for (int i = 0; i < d.numChoices; ++i) names.add (src[i]);
            layout.add (std::make_unique<juce::AudioParameterChoice> (id, name, names, (int) d.def));
        }
        else
        {
            juce::NormalisableRange<float> range (d.min, d.max, 0.f, d.skew);
            auto attrs = juce::AudioParameterFloatAttributes().withStringFromValueFunction ([p] (float v, int)
            {
                if (p == Cutoff) return v >= 1000.f ? juce::String (v / 1000.f, 1) + " kHz" : juce::String ((int) v) + " Hz";
                if (p == Attack || p == Decay || p == Release || p == FltDecay)
                    return v < 1.f ? juce::String ((int) (v * 1000.f)) + " ms" : juce::String (v, 2) + " s";
                if (p == RingRatio) return "x" + juce::String (v, 2);
                if (p == EnvAmt) return juce::String ((int) std::round (v * 100.f)) + " %";
                return juce::String ((int) std::round (v * 100.f));
            });
            layout.add (std::make_unique<juce::AudioParameterFloat> (id, name, range, d.def, attrs));
        }
    }
    return layout;
}

LimailleProcessor::LimailleProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "LIMAILLE", createLayout())
{
    for (int p = 0; p < NumParams; ++p)
        raw[(size_t) p] = apvts.getRawParameterValue (kParams[p].id);
}

bool LimailleProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void LimailleProcessor::prepareToPlay (double sampleRate, int)
{
    engine.prepare (sampleRate);
}

void LimailleProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    for (int p = 0; p < NumParams; ++p)
        engine.setParam (p, raw[(size_t) p]->load());

    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
            engine.setTransport (pos->getBpm().orFallback (174.0),
                                 pos->getPpqPosition().orFallback (0.0),
                                 pos->getIsPlaying() && pos->getPpqPosition().hasValue());

    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    int pos = 0;
    const int n = buffer.getNumSamples();

    for (const auto meta : midi)
    {
        const int t = juce::jlimit (0, n, meta.samplePosition);
        if (t > pos) { engine.process (L + pos, R + pos, t - pos); pos = t; }
        const auto m = meta.getMessage();
        if (m.isNoteOn())                         engine.noteOn (m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isNoteOff())                   engine.noteOff (m.getNoteNumber());
        else if (m.isAllNotesOff() || m.isAllSoundOff()) engine.allNotesOff();
    }
    if (pos < n) engine.process (L + pos, R + pos, n - pos);
}

int LimailleProcessor::getNumPrograms() { return kNumPresets; }

const juce::String LimailleProcessor::getProgramName (int index)
{
    return juce::isPositiveAndBelow (index, kNumPresets) ? juce::String (kPresets[index].name) : juce::String();
}

void LimailleProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, kNumPresets)) return;
    currentProgram = index;
    applyPreset (index, [this] (int p, float v)
    {
        if (auto* param = apvts.getParameter (kParams[p].id))
            param->setValueNotifyingHost (param->convertTo0to1 (v));
    });
}

void LimailleProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("program", currentProgram, nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, destData);
}

void LimailleProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            currentProgram = tree.getProperty ("program", 0);
            apvts.replaceState (tree);
        }
}

juce::AudioProcessorEditor* LimailleProcessor::createEditor() { return new LimailleEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new LimailleProcessor(); }
