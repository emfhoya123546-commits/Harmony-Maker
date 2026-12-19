#include "PluginEditor.h"
#include "BinaryData.h"

using namespace juce;

static String ko (const char* s)   { return String::fromUTF8 (s); }

namespace Colours_
{
    const Colour strip  { 0xff1b212b };
    const Colour zone   { 0xff252d3a };
    const Colour zoneHi { 0xff2f3a4d };
    const Colour ink    { 0xffe5e9f0 };
    const Colour sub    { 0xffa3adbc };
    const Colour accent { 0xff7d96ff };
    const Colour pink   { 0xffff5fa2 };
}

//==============================================================================
bool HarmonyBrowser::pageAboutToLoad (const String& url)
{
    return url.startsWith (getResourceProviderRoot());
}

//==============================================================================
bool MidiDropZone::isSupported (const File& f)
{
    return f.hasFileExtension ("mid;midi;musicxml;xml;mxl");
}

bool MidiDropZone::isInterestedInFileDrag (const StringArray& files)
{
    for (auto& path : files)
        if (isSupported (File (path)))
            return true;

    return false;
}

void MidiDropZone::filesDropped (const StringArray& files, int, int)
{
    hover = false;
    repaint();

    for (auto& path : files)
    {
        File f (path);

        if (isSupported (f) && onFile != nullptr)
        {
            onFile (f);
            return;
        }
    }
}

void MidiDropZone::mouseUp (const MouseEvent& e)
{
    if (! e.mouseWasClicked())
        return;

    chooser = std::make_unique<FileChooser> (ko ("멜로디 MIDI 또는 악보 파일 열기"), File(), "*.mid;*.midi;*.musicxml;*.xml;*.mxl");

    chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
                          [this] (const FileChooser& fc)
                          {
                              auto f = fc.getResult();

                              if (f.existsAsFile() && onFile != nullptr)
                                  onFile (f);
                          });
}

void MidiDropZone::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (4.0f);
    g.setColour (hover ? Colours_::zoneHi : Colours_::zone);
    g.fillRoundedRectangle (r, 8.0f);

    g.setColour (hover ? Colours_::accent : Colours_::sub.withAlpha (0.6f));
    Path border;
    border.addRoundedRectangle (r.reduced (1.0f), 8.0f);
    float dashes[] = { 5.0f, 4.0f };
    PathStrokeType (1.5f).createDashedStroke (border, border, dashes, 2);
    g.fillPath (border);

    auto text = r.reduced (14.0f, 6.0f);
    g.setColour (Colours_::ink);
    g.setFont (FontOptions (15.0f, Font::bold));
    g.drawText (ko ("멜로디 넣기"), text.removeFromTop (text.getHeight() * 0.5f), Justification::bottomLeft);
    g.setColour (Colours_::sub);
    g.setFont (FontOptions (12.5f));
    g.drawText (ko ("Cubase의 멜로디 파트를 여기로 끌어다 놓거나, 눌러서 파일 열기"), text, Justification::topLeft);
}

//==============================================================================
void DragOutZone::setFile (const File& f, const String& label)
{
    file = f;
    text = label;
    repaint();
}

void DragOutZone::mouseDrag (const MouseEvent& e)
{
    if (dragging || ! file.existsAsFile() || e.getDistanceFromDragStart() < 5)
        return;

    dragging = true;
    DragAndDropContainer::performExternalDragDropOfFiles ({ file.getFullPathName() }, false, this,
                                                          [safe = SafePointer<DragOutZone> (this)]
                                                          {
                                                              if (safe != nullptr)
                                                                  safe->dragging = false;
                                                          });
}

void DragOutZone::paint (Graphics& g)
{
    const bool ready = file.existsAsFile();
    auto r = getLocalBounds().toFloat().reduced (4.0f);

    g.setColour (ready ? Colours_::pink : Colours_::zone);
    g.fillRoundedRectangle (r, 8.0f);

    auto area = r.reduced (14.0f, 6.0f);
    g.setColour (ready ? Colour (0xff1a0610) : Colours_::sub);
    g.setFont (FontOptions (15.0f, Font::bold));
    g.drawText (ready ? ko ("화음 MIDI 끌어가기") : ko ("화음이 아직 없어요"),
                area.removeFromTop (area.getHeight() * 0.5f), Justification::bottomLeft);

    String detail;

    if (! ready)
        detail = ko ("멜로디를 넣고 화음을 고르면 여기에 생겨요");
    else if (text.isNotEmpty())
        detail = text + ko (" · 여기를 잡고 Cubase로 끌어다 놓기");
    else
        detail = ko ("여기를 잡고 Cubase로 끌어다 놓기");

    g.setFont (FontOptions (12.5f));
    g.drawText (detail, area, Justification::topLeft);
}

//==============================================================================
static const char* mimeFor (const String& name)
{
    if (name.endsWithIgnoreCase (".html")) return "text/html";
    if (name.endsWithIgnoreCase (".js"))   return "text/javascript";
    if (name.endsWithIgnoreCase (".css"))  return "text/css";
    if (name.endsWithIgnoreCase (".mp3"))  return "audio/mpeg";
    return "application/octet-stream";
}

std::optional<WebBrowserComponent::Resource> HarmonyMakerEditor::getResource (const String& url)
{
    auto path = url.upToFirstOccurrenceOf ("?", false, false);
    auto wanted = (path == "/" || path.isEmpty()) ? String ("index.html")
                                                  : path.fromLastOccurrenceOf ("/", false, false);

    for (int i = 0; i < BinaryData::namedResourceListSize; ++i)
    {
        const auto* resName = BinaryData::namedResourceList[i];

        if (wanted != BinaryData::getNamedResourceOriginalFilename (resName))
            continue;

        int size = 0;
        const auto* data = BinaryData::getNamedResource (resName, size);

        if (data == nullptr)
            return std::nullopt;

        std::vector<std::byte> bytes ((size_t) size);
        std::memcpy (bytes.data(), data, (size_t) size);
        return WebBrowserComponent::Resource { std::move (bytes), String (mimeFor (wanted)) };
    }

    return std::nullopt;
}

File HarmonyMakerEditor::getTempFolder()
{
    auto dir = File::getSpecialLocation (File::tempDirectory).getChildFile ("HarmonyMaker");
    dir.createDirectory();
    return dir;
}

HarmonyMakerEditor::HarmonyMakerEditor (HarmonyMakerProcessor& p)
    : AudioProcessorEditor (p), processor (p)
{
    auto options = WebBrowserComponent::Options{}
        .withBackend (WebBrowserComponent::Options::Backend::webview2)
        .withWinWebView2Options (WebBrowserComponent::Options::WinWebView2{}
                                     .withUserDataFolder (getTempFolder().getChildFile ("webview"))
                                     .withStatusBarDisabled())
        .withNativeIntegrationEnabled()
        .withKeepPageLoadedWhenBrowserIsHidden()
        .withResourceProvider ([this] (const String& url) { return getResource (url); })
        .withNativeFunction ("getState", [this] (const Array<var>&, WebBrowserComponent::NativeFunctionCompletion complete)
        {
            complete (processor.getEditorState());
        })
        .withNativeFunction ("saveState", [this] (const Array<var>& args, WebBrowserComponent::NativeFunctionCompletion complete)
        {
            if (args.size() > 0)
                processor.setEditorState (args[0].toString());

            complete (true);
        })
        .withNativeFunction ("setDragMidi", [ed = this] (const Array<var>& args, WebBrowserComponent::NativeFunctionCompletion complete)
        {
            if (args.size() < 3)
            {
                complete (false);
                return;
            }

            MemoryOutputStream decoded;

            if (args[0].toString().isEmpty() || ! Base64::convertFromBase64 (decoded, args[0].toString()))
            {
                MessageManager::callAsync ([safe = SafePointer<HarmonyMakerEditor> (ed)]
                {
                    if (safe != nullptr)
                        safe->dragZone.setFile ({}, {});
                });
                complete (false);
                return;
            }

            auto name = File::createLegalFileName (args[1].toString());

            if (! name.endsWithIgnoreCase (".mid"))
                name << ".mid";

            auto f = HarmonyMakerEditor::getTempFolder().getChildFile (name);
            const bool ok = f.replaceWithData (decoded.getData(), decoded.getDataSize());
            auto label = args[2].toString();

            MessageManager::callAsync ([safe = SafePointer<HarmonyMakerEditor> (ed), f, label, ok]
            {
                if (safe != nullptr)
                {
                    safe->dragZone.setFile (ok ? f : File(), label);
                    safe->saveButton.setEnabled (ok);
                }
            });

            complete (ok);
        });

    web = std::make_unique<HarmonyBrowser> (options);
    addAndMakeVisible (*web);
    addAndMakeVisible (dropZone);
    addAndMakeVisible (dragZone);

    saveButton.setButtonText (ko ("MIDI 파일로 저장"));
    saveButton.setEnabled (false);
    saveButton.onClick = [this] { saveMidiAs(); };
    addAndMakeVisible (saveButton);

    dropZone.onFile = [this] (const File& f) { sendFileToPage (f); };

    processor.addChangeListener (this);

    setResizable (true, true);
    setResizeLimits (900, 560, 3000, 2000);
    setSize (1320, 820);

    web->goToURL (WebBrowserComponent::getResourceProviderRoot());
}

HarmonyMakerEditor::~HarmonyMakerEditor()
{
    processor.removeChangeListener (this);
}

void HarmonyMakerEditor::changeListenerCallback (ChangeBroadcaster*)
{
    auto* obj = new DynamicObject();
    obj->setProperty ("json", processor.getEditorState());
    web->emitEventIfBrowserIsVisible ("hmHostState", var (obj));
}

void HarmonyMakerEditor::sendFileToPage (const File& f)
{
    MemoryBlock data;

    if (! f.loadFileAsData (data) || data.getSize() == 0)
        return;

    auto* obj = new DynamicObject();
    obj->setProperty ("name", f.getFileName());
    obj->setProperty ("b64", Base64::toBase64 (data.getData(), data.getSize()));
    web->emitEventIfBrowserIsVisible ("hmMidiIn", var (obj));
}

void HarmonyMakerEditor::saveMidiAs()
{
    auto src = dragZone.getFile();

    if (! src.existsAsFile())
        return;

    saveChooser = std::make_unique<FileChooser> (ko ("화음 MIDI 저장"),
                                                 File::getSpecialLocation (File::userDocumentsDirectory).getChildFile (src.getFileName()),
                                                 "*.mid");

    saveChooser->launchAsync (FileBrowserComponent::saveMode | FileBrowserComponent::warnAboutOverwriting,
                              [src] (const FileChooser& fc)
                              {
                                  auto dest = fc.getResult();

                                  if (dest != File())
                                      src.copyFileTo (dest.withFileExtension ("mid"));
                              });
}

void HarmonyMakerEditor::paint (Graphics& g)
{
    g.fillAll (Colours_::strip);
}

void HarmonyMakerEditor::resized()
{
    auto r = getLocalBounds();
    auto strip = r.removeFromBottom (72).reduced (8, 6);
    web->setBounds (r);

    auto saveArea = strip.removeFromRight (150);
    saveButton.setBounds (saveArea.reduced (4, 14));
    dropZone.setBounds (strip.removeFromLeft (strip.getWidth() / 2));
    dragZone.setBounds (strip);
}
