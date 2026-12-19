#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

// Harmony Maker: audio passes through untouched. The plugin exists for its editor,
// which works out harmony lines for a dropped melody and lets you drag them back
// into the DAW. The editor's whole working state is kept here as a JSON string so
// it is saved inside the host project.
class HarmonyMakerProcessor : public juce::AudioProcessor,
                              public juce::ChangeBroadcaster
{
public:
    HarmonyMakerProcessor();
    ~HarmonyMakerProcessor() override = default;

    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                         { return true; }

    const juce::String getName() const override             { return "Harmony Maker"; }
    bool acceptsMidi() const override                       { return false; }
    bool producesMidi() const override                      { return false; }
    bool isMidiEffect() const override                      { return false; }
    double getTailLengthSeconds() const override            { return 0.0; }

    int getNumPrograms() override                           { return 1; }
    int getCurrentProgram() override                        { return 0; }
    void setCurrentProgram (int) override                   {}
    const juce::String getProgramName (int) override        { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::String getEditorState() const;
    void setEditorState (const juce::String& json);   // from the editor, no change message

private:
    mutable juce::CriticalSection stateLock;
    juce::String editorState;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HarmonyMakerProcessor)
};
