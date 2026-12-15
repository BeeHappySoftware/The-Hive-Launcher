#pragma once
// Manual and About windows. Included in the private UI namespace.
constexpr uint32 kManual = 'hMan';
constexpr uint32 kAbout = 'hAbt';

void ShowManual()
{
    auto* window = new BWindow(BRect(70,70,630,600), "The Hive Launcher — User manual",
        B_TITLED_WINDOW, B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_ASYNCHRONOUS_CONTROLS);
    BRect area = window->Bounds();
    area.right -= B_V_SCROLL_BAR_WIDTH;
    BRect text = area;
    text.InsetBy(20, 16);
    auto* reader = new BTextView(area, "Manual", text, B_FOLLOW_ALL, B_WILL_DRAW);
    reader->MakeEditable(false);
    reader->SetWordWrap(true);
    reader->SetStylable(true);
    reader->SetText(kManualText);
    BFont heading(be_bold_font);
    heading.SetSize(15);
    for (int32 start = 0; start < reader->TextLength();) {
        int32 end = start;
        while (end < reader->TextLength() && kManualText[end] != '\n') ++end;
        if (start == 0 || (end-start > 2 && kManualText[start+2] == '|'))
            reader->SetFontAndColor(start, end, &heading);
        start = end + 1;
    }
    window->AddChild(new BScrollView("Scroll manual", reader, B_FOLLOW_ALL,
        0, false, true, B_NO_BORDER));
    window->CenterOnScreen();
    window->Show();
}

class BeeBanner : public BView {
public:
    BeeBanner()
        : BView(BRect(0,0,383,215), "Bee Happy Software", B_FOLLOW_NONE,
            B_WILL_DRAW | B_PULSE_NEEDED),
          fBitmap(BRect(0,0,383,215), B_RGB32)
    {
        SetViewColor(244,243,237);
        Decode();
    }
    void Pulse() override
    {
        fIndex = (fIndex + 1) % (sizeof(beeFrames) / sizeof(beeFrames[0]));
        Decode();
        Invalidate();
    }
    void Draw(BRect) override
    {
        if (fReady) DrawBitmap(&fBitmap, BPoint(0,0));
        else DrawString("Bee Happy Software", BPoint(110,110));
    }
private:
    void Decode()
    {
        if (fBitmap.InitCheck() != B_OK) return;
        const BeeFrame& frame = beeFrames[fIndex];
        uLongf length = fBitmap.BitsLength();
        fReady = uncompress(static_cast<Bytef*>(fBitmap.Bits()), &length,
            reinterpret_cast<const Bytef*>(frame.bytes), frame.length) == Z_OK
            && length == 384*216*4;
    }
    BBitmap fBitmap;
    size_t fIndex = 0;
    bool fReady = false;
};

class BrandPanel : public BView {
public:
    BrandPanel() : BView(BRect(0,216,383,376), "Publisher",
        B_FOLLOW_NONE, B_WILL_DRAW)
    {
        SetViewColor(24,41,54);
        AddChild(new BButton(BRect(54,112,210,145), "guide",
            "User manual", new BMessage(kManual)));
        AddChild(new BButton(BRect(222,112,330,145), "close",
            "Close", new BMessage(B_QUIT_REQUESTED)));
    }
    void Draw(BRect) override
    {
        SetHighColor(255,189,50);
        FillRect(BRect(0,0,383,3));
        Line("BEE HAPPY SOFTWARE", 26, 12);
        SetHighColor(255,253,247);
        Line("The Hive Launcher", 60, 25);
        Line("Version " HIVE_VERSION "   /   Haiku OS", 88, 13);
    }
private:
    void Line(const char* text, float y, float size)
    {
        BFont font(be_bold_font);
        font.SetSize(size);
        SetFont(&font);
        DrawString(text, BPoint((384 - StringWidth(text))/2, y));
    }
};

class AboutWindow : public BWindow {
public:
    AboutWindow() : BWindow(BRect(100,100,483,476), "About The Hive Launcher",
        B_TITLED_WINDOW, B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_ASYNCHRONOUS_CONTROLS)
    {
        AddChild(new BeeBanner());
        AddChild(new BrandPanel());
        SetPulseRate(100000);
        CenterOnScreen();
    }
    void MessageReceived(BMessage* msg) override
    {
        if (msg->what == kManual) ShowManual();
        else BWindow::MessageReceived(msg);
    }
};

void ShowAbout()
{
    (new AboutWindow())->Show();
}

