#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

// A web view that never leaves the built-in page (a dropped file must not replace it).
struct HarmonyBrowser : juce::WebBrowserComponent
{
    using WebBrowserComponent::WebBrowserComponent;
    bool pageAboutToLoad (const juce::String& url) override;
};

// Drop a melody MIDI (or MusicXML) file here, or click to choose one.
class MidiDropZone : public juce::Component,
                     public juce::FileDragAndDropTarget
{
public:
    std::function<void (const juce::File&)> onFile;

    void paint (juce::Graphics&) override;
    void mouseUp (const juce::MouseEvent&) override;
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void fileDragEnter (const juce::StringArray&, int, int) override { hover = true;  repaint(); }
    void fileDragExit (const juce::StringArray&) override             { hover = false; repaint(); }
    void filesDropped (const juce::StringArray& files, int, int) override;

    static bool isSupported (const juce::File& f);

private:
    bool hover = false;
    std::unique_ptr<juce::FileChooser> chooser;
};

// Drag from here into the DAW to drop the harmony MIDI file.
class DragOutZone : public juce::Component
{
public:
    void setFile (const juce::File& f, const juce::String& label);
    void paint (juce::Graphics&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override  { dragging = false; }
    const juce::File& getFile() const               { return file; }

private:
    juce::File file;
    juce::String text;
    bool dragging = false;
};

class HarmonyMakerEditor : public juce::AudioProcessorEditor,
                           private juce::ChangeListener
{
public:
    explicit HarmonyMakerEditor (HarmonyMakerProcessor&);
    ~HarmonyMakerEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void sendFileToPage (const juce::File&);
    void saveMidiAs();
    std::optional<juce::WebBrowserComponent::Resource> getResource (const juce::String& url);
    static juce::File getTempFolder();

    HarmonyMakerProcessor& processor;
    MidiDropZone dropZone;
    DragOutZone dragZone;
    juce::TextButton saveButton;
    std::unique_ptr<juce::FileChooser> saveChooser;
    std::unique_ptr<HarmonyBrowser> web;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HarmonyMakerEditor)
};
