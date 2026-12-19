#include "PluginProcessor.h"
#include "PluginEditor.h"

HarmonyMakerProcessor::HarmonyMakerProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

bool HarmonyMakerProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();

    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet() == out;
}

void HarmonyMakerProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    // Pass audio through unchanged; clear any extra output channels.
    for (auto ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());
}

juce::AudioProcessorEditor* HarmonyMakerProcessor::createEditor()
{
    return new HarmonyMakerEditor (*this);
}

void HarmonyMakerProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream out (destData, false);
    out.writeInt (1);                 // state format version
    out.writeString (getEditorState());
}

void HarmonyMakerProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    juce::MemoryInputStream in (data, (size_t) sizeInBytes, false);

    if (sizeInBytes < 4 || in.readInt() != 1)
        return;

    {
        const juce::ScopedLock sl (stateLock);
        editorState = in.readString();
    }

    sendChangeMessage();   // an open editor reloads the page state
}

juce::String HarmonyMakerProcessor::getEditorState() const
{
    const juce::ScopedLock sl (stateLock);
    return editorState;
}

void HarmonyMakerProcessor::setEditorState (const juce::String& json)
{
    const juce::ScopedLock sl (stateLock);
    editorState = json;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HarmonyMakerProcessor();
}
