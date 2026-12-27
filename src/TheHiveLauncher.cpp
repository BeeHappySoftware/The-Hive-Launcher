// The Hive Launcher by Bee Happy Software - native Haiku honeycomb launcher.
// Build on Haiku: make
#include "Geometry.h"
#include "Hover.h"
#include "ShortcutTitle.h"
#include "Spin.h"
#include "Drag.h"
#include <MessageRunner.h>
#include "Version.h"
#include "SettingsFile.h"
#include "Layout.h"
#include "TileStyle.h"
#include <MenuField.h>
#include <CheckBox.h>
#include <StringView.h>
#if __has_include(<GradientLinear.h>)
#include <GradientLinear.h>
#else
#include <Gradient.h>
#endif
#include <initializer_list>
#include "Perspective.h"
#include "Manual.h"
#include "BeeFrames.h"
#include <zlib.h>
#include <TextView.h>
#include <ScrollView.h>
#include <ScrollBar.h>
#include <Font.h>
#include <Menu.h>
#include <Application.h>
#include <Archivable.h>
#include <Dragger.h>
#include <OS.h>
#include <Alert.h>
#include <TranslationUtils.h>
#include <Button.h>
#include <ColorControl.h>
#include <LayoutBuilder.h>
#include <Bitmap.h>
#include <Entry.h>
#include <File.h>
#include <FilePanel.h>
#include <FindDirectory.h>
#include <InterfaceDefs.h>
#include <MenuItem.h>
#include <Message.h>
#include <Messenger.h>
#include <NodeInfo.h>
#include <Path.h>
#include <Point.h>
#include <PopUpMenu.h>
#include <Roster.h>
#include <String.h>
#include <View.h>
#include <Window.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

namespace {
#include "HelpWindows.h"

constexpr uint32 kSpinTick = 'hSpn';
constexpr uint32 kHoverTick = 'hHvr';
constexpr uint32 kAdd = 'hAdd';
constexpr uint32 kRemove = 'hRem';
constexpr float kSqrt3 = hex::root3;
constexpr float kPi = 3.14159265358979323846f;

using dock::Slot;
constexpr uint32 kExtend = 'hExt';
constexpr uint32 kDeleteTile = 'hDel';

static std::string SettingsPath()
{
    BPath path;
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK)
        return "";
    path.Append("HexDock_settings");
    return path.Path();
}

constexpr uint32 kPickIcon = 'hPic';
constexpr uint32 kIconChosen = 'hCho';
constexpr uint32 kResetIcon = 'hDef';

static std::unique_ptr<BBitmap> LoadImage(const std::string& file)
{
    if (file.empty()) return nullptr;
    std::unique_ptr<BBitmap> image(BTranslationUtils::GetBitmapFile(file.c_str()));
    if (!image || image->InitCheck() != B_OK || !image->Bounds().IsValid())
        return nullptr;
    return image;
}

constexpr uint32 kFolder = 'hFld';
constexpr uint32 kColour = 'hClr';
constexpr uint32 kApplyColour = 'hApp';
static rgb_color RGB(int value)
{
    return {uint8(value >> 16), uint8(value >> 8), uint8(value), 255};
}

#include "Settings.h"

class ColourWindow : public BWindow {
public:
    ColourWindow(BMessenger target, int index, int initial)
        : BWindow(BRect(100,100,480,300), "Hexagon colour", B_MODAL_WINDOW,
            B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS),
          fTarget(target), fIndex(index)
    {
        fPicker = new BColorControl(BPoint(0,0), B_CELLS_32x8, 6,
            "colour", nullptr);
        fPicker->SetValue(RGB(initial));
        auto* cancel = new BButton("cancel", "Cancel", new BMessage(B_QUIT_REQUESTED));
        auto* apply = new BButton("apply", "Apply", new BMessage(kApplyColour));
        BLayoutBuilder::Group<>(this, B_VERTICAL, 10)
            .SetInsets(12)
            .Add(fPicker)
            .AddGroup(B_HORIZONTAL, 8)
                .AddGlue().Add(cancel).Add(apply)
            .End();
        SetDefaultButton(apply);
        CenterOnScreen();
    }
    void MessageReceived(BMessage* msg) override
    {
        if (msg->what != kApplyColour) {
            BWindow::MessageReceived(msg);
            return;
        }
        rgb_color c = fPicker->ValueAsColor();
        BMessage result(kColour);
        result.AddInt32("tile", fIndex);
        result.AddInt32("rgb", (c.red << 16) | (c.green << 8) | c.blue);
        fTarget.SendMessage(&result);
        PostMessage(B_QUIT_REQUESTED);
    }
private:
    BColorControl* fPicker;
    BMessenger fTarget;
    int fIndex;
};

constexpr const char* kSignature = "application/x-vnd.HexDock";
} // namespace

// Global, externally visible class for Haiku's archive loader.
class HexDockView : public BView {
public:
    explicit HexDockView(BRect frame);
    explicit HexDockView(BMessage* archive);
    static BArchivable* Instantiate(BMessage* archive);
    status_t Archive(BMessage* archive, bool deep = true) const override;
    void AttachedToWindow() override;
    void Save();
    void Restore();
    void Draw(BRect update) override;
    void MouseDown(BPoint where) override;
    void MouseMoved(BPoint where, uint32 transit, const BMessage* dragMessage) override;
    void MouseUp(BPoint where) override;
    void MessageReceived(BMessage* message) override;
    void FrameResized(float width, float height) override;

    int Hit(BPoint p) const;
    BPoint Center(const Slot& s, float pitch, const dock::Bounds& box) const;
    float LayoutScale() const;
    void BeginAdd(int target);
    void SetIconPixels(float pixels);
    void ClearIconCache();

    std::vector<Slot> slots;
    int selected = -1;
    int sizeIndex = 2;
    hive::Style appearance = hive::Flat;
    int hover = -1;
    std::string fHoverTip;
    bool fMagnify = true;
    bool fHighlight = true;
    bool fSpinOnPress = true;
    int fSpinning = -1;
    bigtime_t fSpinStart = 0;
    std::unique_ptr<BMessageRunner> fSpinTimer;
    void StartSpin(int index);
    void StopSpin();
    bigtime_t fHoverStart = 0;
    std::unique_ptr<BMessageRunner> fHoverTimer;
    void SetHover(int index);

private:
    bool fReplica = false;
    int64 fReplicaID = 0;
    // Never write a desktop copy over the setup window’s settings.
    std::string StatePath() const
    {
        std::string path = SettingsPath();
        if (fReplica && !path.empty())
            path += "_replicant_" + std::to_string(fReplicaID);
        return path;
    }
    void FitReplica();
    void StoreState(BMessage& settings) const;
    void ApplyState(const BMessage& settings);
    BPoint fMouseDown;
    BPoint fDragPoint;
    int fPressed = -1;
    int fDropTarget = -1;
    bool fDragging = false;
    std::vector<std::unique_ptr<BBitmap>> fIcons;
    void DrawHex(BPoint center, float radius, int colour, int gradient, bool selected, bool drop, bool lit);
    void EnsureIcons();
public:
    ~HexDockView() override { delete fPanel; delete fFolderPanel; delete fIconPanel; }

private:
    void DispatchDockMessage(BMessage* message)
    {
        switch (message->what) {
            case kManual: ShowManual(); break;
            case B_ABOUT_REQUESTED:
            case kAbout: ShowAbout(); break;
            case kPickIcon:
            case kResetIcon: {
                int32 index;
                if (message->FindInt32("tile", &index) != B_OK || !Valid(index)
                    || slots[index].path.empty()) break;
                if (message->what == kResetIcon) {
                    slots[index].iconPath.clear();
                    ClearIconCache();
                    Save();
                    break;
                }
                if (fIconPanel && fIconPanel->IsShowing()) break;
                BMessage reply(kIconChosen);
                reply.AddInt32("tile", index);
                reply.AddString("shortcut", slots[index].path.c_str());
                if (!fIconPanel) {
                    BMessenger receiver(this);
                    fIconPanel = new BFilePanel(B_OPEN_PANEL, &receiver, nullptr,
                        B_FILE_NODE | B_SYMLINK_NODE, false, &reply, nullptr, true);
                    fIconPanel->SetButtonLabel(B_DEFAULT_BUTTON, "Use icon");
                } else fIconPanel->SetMessage(&reply);
                fIconPanel->Show();
                break;
            }
            case kIconChosen: {
                int32 index;
                const char* shortcut = nullptr;
                entry_ref ref;
                if (message->FindInt32("tile", &index) != B_OK || !Valid(index)
                    || message->FindString("shortcut", &shortcut) != B_OK
                    || slots[index].path != shortcut
                    || message->FindRef("refs", &ref) != B_OK) break;
                BEntry entry(&ref, true);
                BPath file;
                if (entry.GetPath(&file) != B_OK || !LoadImage(file.Path())) {
                    (new BAlert("The Hive Launcher", "Cannot read that image. Try a PNG file. "
                        "Your previous icon is unchanged.", "OK"))->Go();
                    break;
                }
                slots[index].iconPath = file.Path();
                ClearIconCache();
                Save();
                break;
            }
            case kFolder: PickFile(selected, true); break;
            case kColour: {
                int32 index, rgb;
                if (message->FindInt32("tile", &index) != B_OK || !Valid(index)
                    || message->FindInt32("rgb", &rgb) != B_OK) break;
                Slot& tile = slots[index];
                if (rgb == -2) {
                    (new ColourWindow(BMessenger(this), index, dock::background(tile)))->Show();
                } else {
                    tile.colour = dock::validColour(rgb);
                    Invalidate();
                    Save();
                }
                break;
            }
            case kSettings:
                (new HiveSettings(BMessenger(this),slots,selected,sizeIndex,appearance,fMagnify,fHighlight,fSpinOnPress))->Show();
                break;
            case kCommit: {
                int32 tile, mode, preset, fill;
                if (message->FindInt32("tile", &tile) != B_OK
                    || message->FindInt32("style", &mode) != B_OK
                    || message->FindInt32("preset", &preset) != B_OK
                    || message->FindInt32("fill", &fill) != B_OK
                    || (tile != -1 && !Valid(tile)))
                    break;
                message->FindBool("magnify", &fMagnify);
                message->FindBool("highlight", &fHighlight);
                message->FindBool("spinOnPress", &fSpinOnPress);
                appearance = hive::style(mode, false);
                dock::applyStyle(slots, sizeIndex, tile, preset, fill);
                SetIconPixels(hex::sizes[sizeIndex]);
                Save();
                break;
            }
            case kExtend:
            case kDeleteTile: {
                int32 index = -1, side = -1;
                message->FindInt32("tile", &index);
                auto& grid = slots;
                if (message->what == kExtend) {
                    message->FindInt32("side", &side);
                    if (!dock::extend(grid, index, side)) break;
                    selected = int(grid.size()) - 1;
                    dock::fitNew(grid,sizeIndex);
                    SetIconPixels(hex::sizes[sizeIndex]);
                } else {
                    if (!dock::removeTile(grid, index)) break;
                    if (fPendingSlot == index) fPendingSlot = -1;
                    else if (fPendingSlot > index) --fPendingSlot;
                    selected = -1;
                    ClearIconCache();
                }
                Save();
                break;
            }
            case kAdd: BeginAdd(selected); break;
            case kRemove:
                if (Valid(selected)) {
                    dock::clearShortcut(slots[selected]);
                    ClearIconCache();
                    Save();
                }
                break;
            case B_SIMPLE_DATA:
            case B_REFS_RECEIVED: {
                // Tracker sends screen coordinates. File panels have their
                // own pending target and must not redirect a Tracker drop.
                const bool dropped = message->WasDropped();
                if (message->what == B_SIMPLE_DATA && !dropped) {
                    BView::MessageReceived(message);
                    return;
                }
                int preferred = fPendingSlot;
                if (dropped) {
                    BPoint point = message->DropPoint();
                    ConvertFromScreen(&point);
                    preferred = Hit(point);
                    fDropTarget = -1;
                    Invalidate();
                    if (preferred < 0) return;
                }
                entry_ref ref;
                int index = 0;
                bool changed = false;
                while (message->FindRef("refs", index++, &ref) == B_OK) {
                    BEntry entry(&ref, true);
                    BPath path;
                    if (entry.GetPath(&path) != B_OK)
                        continue;
                    int target = preferred;
                    if (!Valid(target) || !slots[target].path.empty())
                        target = FirstEmpty();
                    if (target < 0) {
                        slots.push_back(dock::next(slots));
                        dock::fitNew(slots,sizeIndex);
                        target = static_cast<int>(slots.size()) - 1;
                    }
                    slots[target].path = path.Path();
                    selected = target;
                    preferred = -1;
                    if (!dropped) fPendingSlot = -1;
                    changed = true;
                }
                if (changed) {
                    SetIconPixels(hex::sizes[sizeIndex]);
                    Save();
                }
                break;
            }
            default: BView::MessageReceived(message);
        }
    }

    void PickFile(int target, bool folders = false)
    {
        if (fPanel && fPanel->IsShowing()) { fPanel->Show(); return; }
        if (fFolderPanel && fFolderPanel->IsShowing()) { fFolderPanel->Show(); return; }
        fPendingSlot = target;
        BFilePanel*& panel = folders ? fFolderPanel : fPanel;
        if (!panel) {
            BMessenger receiver(this);
            panel = new BFilePanel(B_OPEN_PANEL, &receiver, nullptr,
                folders ? B_DIRECTORY_NODE : (B_FILE_NODE | B_SYMLINK_NODE), true);
            if (folders) panel->SetButtonLabel(B_DEFAULT_BUTTON, "Add folder");
        }
        panel->Show();
    }

    void LaunchSlot(int index)
    {
        if (!Valid(index)) return;
        BEntry entry(slots[index].path.c_str(), true);
        entry_ref ref;
        if (entry.GetRef(&ref) == B_OK) {
            if (entry.IsDirectory()) {
                BMessage open(B_REFS_RECEIVED);
                open.AddRef("refs", &ref);
                be_roster->Launch("application/x-vnd.Be-TRAK", &open);
            } else
                be_roster->Launch(&ref);
        }
    }

    void SwapSlots(int from, int to)
    {
        if (Valid(from) && Valid(to) && from != to) {
            dock::swapShortcuts(slots[from], slots[to]);
            selected = to;
            ClearIconCache();
            Save();
        }
    }

    int FirstEmpty() const
    {
        for (size_t i = 0; i < slots.size(); ++i)
            if (slots[i].path.empty()) return static_cast<int>(i);
        return -1;
    }

private:

    BFilePanel* fPanel = nullptr;
    BFilePanel* fFolderPanel = nullptr;
    BFilePanel* fIconPanel = nullptr;
    int fPendingSlot = -1;

    bool Valid(int index) const
    {
        return index >= 0 && index < static_cast<int>(slots.size());
    }

};

HexDockView::HexDockView(BRect frame)
    : BView(frame, "The Hive Launcher", B_FOLLOW_ALL, B_WILL_DRAW | B_FRAME_EVENTS)
{
    SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
    BRect handle = Bounds();
    handle.left = handle.right - 7;
    handle.top = handle.bottom - 7;
    AddChild(new BDragger(handle, this, B_FOLLOW_RIGHT | B_FOLLOW_BOTTOM));
}

HexDockView::HexDockView(BMessage* archive)
    : BView(archive), fReplica(true)
{
    SetResizingMode(B_FOLLOW_NONE);
    SetViewColor(B_TRANSPARENT_COLOR);
    if (archive->FindInt64("hex:id", &fReplicaID) != B_OK || fReplicaID <= 0)
        fReplicaID = system_time();
    BMessage state;
    BFile file(StatePath().c_str(), B_READ_ONLY);
    if (file.InitCheck() != B_OK || state.Unflatten(&file) != B_OK
        || state.what != 'hcfg') {
        state.MakeEmpty();
        archive->FindMessage("hex:state", &state);
    }
    ApplyState(state);
    FitReplica();
}

void HexDockView::AttachedToWindow()
{
    BView::AttachedToWindow();
    if (fReplica) {
        SetViewColor(B_TRANSPARENT_COLOR);
        FitReplica();
    }
}

BArchivable* HexDockView::Instantiate(BMessage* archive)
{
    if (!validate_instantiation(archive, "HexDockView")) return nullptr;
    return new HexDockView(archive);
}

status_t HexDockView::Archive(BMessage* archive, bool deep) const
{
    status_t result = BView::Archive(archive, deep);
    if (result != B_OK) return result;
    result = archive->AddString("add_on", kSignature);
    if (result != B_OK) return result;
    int64 id = fReplica ? fReplicaID : int64(real_time_clock()) * 1000000
        + system_time() % 1000000;
    result = archive->AddInt64("hex:id", id);
    if (result != B_OK) return result;
    BMessage state('hcfg');
    StoreState(state);
    return archive->AddMessage("hex:state", &state);
}

void HexDockView::Save()
{
    if (fReplica) FitReplica();
    std::string filePath = StatePath();
    if (filePath.empty()) return;
    BMessage settings('hcfg');
    StoreState(settings);
    const ssize_t size = settings.FlattenedSize();
    if (size <= 0) return;
    std::vector<char> bytes(size);
    if (settings.Flatten(bytes.data(), size) != B_OK ||
        !hive::replaceSettings(filePath, [&](int fd) {
            return hive::writeAll(fd, bytes.data(), bytes.size());
        })) {
        std::fprintf(stderr, "The Hive Launcher could not save %s\n", filePath.c_str());
    }
}

void HexDockView::StoreState(BMessage& settings) const
{
    // Older HexDock builds read this flag instead of the three-way style.
    settings.AddBool("magnify", fMagnify);
    settings.AddBool("highlight", fHighlight);
    settings.AddBool("spinOnPress", fSpinOnPress);
    settings.AddBool("raised", appearance != hive::Flat);
    settings.AddInt32("appearance", appearance);
    settings.AddBool("emptyGrid", slots.empty());
    settings.AddInt32("iconPixels", hex::sizes[sizeIndex]);

    if (!fReplica && Window()) settings.AddRect("window", Window()->Frame());
    for (const Slot& s : slots) {
        BMessage item('slot');
        item.AddInt32("q", s.q);
        item.AddInt32("r", s.r);
        item.AddInt32("preset",s.preset);
        item.AddInt32("gradient",s.gradient);
        item.AddInt32("colour", s.colour);
        if (!s.iconPath.empty()) item.AddString("iconPath", s.iconPath.c_str());
        item.AddString("path", s.path.c_str());
        settings.AddMessage("slot", &item);
    }
}

void HexDockView::Restore()
{
    slots = {{0,0,""}, {0,-1,""}, {1,-1,""}, {1,0,""},
        {0,1,""}, {-1,1,""}, {-1,0,""}};
    std::string path = SettingsPath();
    if (path.empty()) return;
    BFile file(path.c_str(), B_READ_ONLY);
    if (file.InitCheck() != B_OK) return;
    BMessage settings;
    if (settings.Unflatten(&file) != B_OK || settings.what != 'hcfg') return;
    ApplyState(settings);
}

void HexDockView::ApplyState(const BMessage& settings)
{

    settings.FindBool("magnify", &fMagnify);
    settings.FindBool("highlight", &fHighlight);
    settings.FindBool("spinOnPress", &fSpinOnPress);
    bool legacyRaised = false;
    int32 mode = -1;
    settings.FindBool("raised", &legacyRaised);
    settings.FindInt32("appearance", &mode);
    appearance = hive::style(mode, legacyRaised);
    bool empty = false;
    if (settings.FindBool("emptyGrid", &empty) == B_OK && empty)
        slots.clear();
    int32 pixels = 32;
    float oldZoom = 1;
    if (settings.FindInt32("iconPixels", &pixels) == B_OK)
        sizeIndex = hex::nearest(pixels);
    else if (settings.FindFloat("zoom", &oldZoom) == B_OK)
        sizeIndex = hex::nearest(32 * oldZoom);
    BRect saved;
    if (!fReplica && Window() && settings.FindRect("window", &saved) == B_OK
        && saved.Width() >= 120 && saved.Height() >= 110
        && saved.Width() <= 3000 && saved.Height() <= 2500)
        Window()->MoveTo(saved.LeftTop()), Window()->ResizeTo(saved.Width(), saved.Height());
    BMessage item;
    std::vector<Slot> restored;
    for (int i = 0; settings.FindMessage("slot", i, &item) == B_OK; ++i) {
        int32 q = 0, r = 0;
        const char* p = "";
        if (item.FindInt32("q", &q) == B_OK && item.FindInt32("r", &r) == B_OK
            && item.FindString("path", &p) == B_OK && q > -1000000 && q < 1000000 && r > -1000000 && r < 1000000) {
            bool duplicate = false;
            for (const Slot& s : restored)
                if (s.q == q && s.r == r) duplicate = true;
            if (!duplicate) {
                int32 colour = -1;
                item.FindInt32("colour", &colour);
                restored.push_back({q,r,p,dock::validColour(colour)});
                int32 preset=-1,gradient=0;
                item.FindInt32("preset",&preset);
                item.FindInt32("gradient",&gradient);
                restored.back().preset=preset;
                restored.back().gradient=gradient;
                const char* image = nullptr;
                if (*p && item.FindString("iconPath", &image) == B_OK)
                    restored.back().iconPath = image;
            }
        }
    }
    if (!restored.empty()) slots = std::move(restored);
    dock::ensureTile(slots);
    dock::normalise(slots,sizeIndex);
}

float HexDockView::LayoutScale() const
{
    auto box = dock::measure(slots);
    float furthestX = kSqrt3 * box.halfWidth, furthestY = 1.5f * box.halfHeight;
    return hex::fit(hex::sizes[dock::largest(slots,sizeIndex)], Bounds().Width(), Bounds().Height(),
        furthestX, furthestY);
}

BPoint HexDockView::Center(const Slot& s, float pitch, const dock::Bounds& box) const
{
    const float radius = pitch;
    const float x = kSqrt3 * radius * (s.q + s.r / 2.0f - box.x);
    const float y = 1.5f * radius * (s.r - box.y);
    return BPoint(Bounds().Width() / 2.0f + x, Bounds().Height() / 2.0f + y);
}

void HexDockView::DrawHex(BPoint center, float radius, int colour, int gradient, bool active, bool drop, bool lit)
{
    BPoint pts[6];
    for (int i = 0; i < 6; ++i) {
        float a = kPi / 180.0f * (60.0f * i - 30.0f);
        pts[i] = BPoint(center.x + radius * std::cos(a),
            center.y + radius * std::sin(a));
    }
    rgb_color fill = RGB(colour);
    if (drop) fill = {75, 146, 126, 255};
    auto paint = [&](BPoint* face) {
        if (!gradient || drop) {
            SetHighColor(fill);
            FillPolygon(face,6);
            return;
        }
        float dx = gradient==1 ? 0 : radius*0.86f;
        float dy = gradient==2 ? 0 : radius;
        BGradientLinear blend(BPoint(center.x-dx,center.y-dy),
            BPoint(center.x+dx,center.y+dy));
        auto light=[](int v) { return uint8(v+(255-v)*0.36f); };
        auto dark=[](int v) { return uint8(v*0.63f); };
        blend.AddColor(rgb_color{light(fill.red),light(fill.green),light(fill.blue),255},0);
        blend.AddColor(fill,128);
        blend.AddColor(rgb_color{dark(fill.red),dark(fill.green),dark(fill.blue),255},255);
        FillPolygon(face,6,blend);
    };
    paint(pts);
    if (appearance == hive::Perspective) {
        BPoint front[6];
        for (int i = 0; i < 6; ++i) {
            float scale = hive::faceScale(i, radius);
            front[i] = BPoint(center.x + (pts[i].x-center.x)*scale,
                center.y + (pts[i].y-center.y)*scale);
        }
        for (int i = 0; i < 6; ++i) {
            int j = (i+1)%6;
            BPoint edge[] = {pts[i],pts[j],front[j],front[i]};
            SetHighColor(hive::facet(fill.red,i), hive::facet(fill.green,i),
                hive::facet(fill.blue,i));
            FillPolygon(edge,4);
        }
        paint(front);
        SetHighColor(hive::facet(fill.red,5), hive::facet(fill.green,5),
            hive::facet(fill.blue,5));
        StrokeLine(front[4],front[5]);
        StrokeLine(front[5],front[0]);
    } else if (appearance == hive::Raised) {
        // Clockwise facets, illuminated from the upper left.
        const int shade[] = {-24, -42, -28, 29, 64, 36};
        float inset = 1 - std::min(0.16f, 3.0f / radius);
        BPoint inner[6];
        for (int i = 0; i < 6; ++i)
            inner[i] = BPoint(center.x + (pts[i].x-center.x)*inset,
                center.y + (pts[i].y-center.y)*inset);
        for (int i = 0; i < 6; ++i) {
            int j = (i+1)%6;
            BPoint face[] = {pts[i], pts[j], inner[j], inner[i]};
            auto tone = [&](int value) { return uint8(std::clamp(value+shade[i],0,255)); };
            SetHighColor(tone(fill.red), tone(fill.green), tone(fill.blue));
            FillPolygon(face, 4);
        }
    }
    if (lit) {
        // A dark keyline keeps the honey-coloured rim visible on pale tiles.
        SetPenSize(4);
        SetHighColor(78, 53, 13);
        StrokePolygon(pts, 6, true);
        SetPenSize(2);
        SetHighColor(255, 196, 57);
        StrokePolygon(pts, 6, true);
        SetPenSize(1);
        return;
    }
    SetPenSize(active ? 2 : 1);
    SetHighColor(active ? rgb_color{23,150,219,255} : rgb_color{101,111,120,255});
    StrokePolygon(pts, 6, true);
    SetPenSize(1);
}

void HexDockView::EnsureIcons()
{
    if (fIcons.size() == slots.size()) return;
    fIcons.clear();
    for (const Slot& slot : slots) {
        auto icon = LoadImage(slot.iconPath);
        if (!icon && !slot.path.empty()) {
            BEntry entry(slot.path.c_str(), true);
            entry_ref ref;
            if (entry.GetRef(&ref) == B_OK) {
                int edge = dock::indexOf(slot,sizeIndex) == 0 ? 15 : 31;
                icon.reset(new BBitmap(BRect(0,0,edge,edge), B_CMAP8));
                if (icon->InitCheck() != B_OK
                    || BNodeInfo::GetTrackerIcon(&ref, icon.get(), edge == 15 ? B_MINI_ICON : B_LARGE_ICON) != B_OK)
                    icon.reset();
            }
        }
        fIcons.push_back(std::move(icon));
    }
}

void HexDockView::Draw(BRect)
{
    if (!fReplica) {
        SetHighColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        FillRect(Bounds());
    }
    // Draw and Hit share the same pitch. Individual radii leave smaller tiles
    // with extra room while preventing large neighbouring tiles from overlapping.
    const auto box = dock::measure(slots);
    EnsureIcons();
    const float scale = LayoutScale();
    const float pitch = hex::pitch(hex::sizes[dock::largest(slots,sizeIndex)]) * scale;
    const int hot = !fDragging && Valid(hover) ? hover : -1;
    const float progress = fHoverTimer ? hive::hoverProgress(system_time()-fHoverStart) : 1.0f;
    for (size_t pass = 0; pass < slots.size(); ++pass) {
        size_t i = hive::paintIndex(pass, slots.size(), static_cast<size_t>(hot));
        bool over = static_cast<int>(i) == hot;
        BPoint c = Center(slots[i], pitch, box);
        float pixels = hex::sizes[dock::indexOf(slots[i],sizeIndex)];
        auto painted = hive::hoverSize(pixels, scale, over && fMagnify ? progress : 0);
        const float side = painted.side;
        const float radius = painted.radius;
        bool occupied = !slots[i].path.empty();
        int colour = dock::background(slots[i]);
        DrawHex(c, radius, colour, slots[i].gradient, selected == static_cast<int>(i),
            fDropTarget == static_cast<int>(i), over && fHighlight);
        if (!occupied || !fIcons[i]) {
            float arm = std::min(6.0f, pixels * scale / 4) * (over && fMagnify ? 1.0f + 0.2f * progress : 1.0f);
            SetHighColor(dock::light(colour) ? RGB(0x273440) : RGB(0xffffff));
            if (occupied && slots[i].colour < 0) SetHighColor(255, 210, 80);
            SetPenSize(2);
            StrokeLine(BPoint(c.x-arm,c.y), BPoint(c.x+arm,c.y));
            if (!occupied) StrokeLine(BPoint(c.x,c.y-arm), BPoint(c.x,c.y+arm));
            SetPenSize(1);
            continue;
        }
        if (fDragging && fPressed == static_cast<int>(i)) continue;
        BRect src = fIcons[i]->Bounds();
        auto size = dock::fitIcon(src.Width()+1, src.Height()+1, side);
        float w = std::round(size.width)-1, h = std::round(size.height)-1;
        float left = std::round(c.x-w/2), top = std::round(c.y-h/2);
        SetDrawingMode(B_OP_ALPHA);
        if (static_cast<int>(i) == fSpinning) {
            const double angle = hive::spinAngle(system_time() - fSpinStart);
            auto pivot = hive::spinCentre(left+w/2, top+h/2, angle);
            BRect destination(0, 0, w, h);
            destination.OffsetTo(pivot.x-w/2, pivot.y-h/2);
            PushState();
            RotateBy(angle);
            DrawBitmap(fIcons[i].get(), src, destination);
            PopState();
        } else {
            DrawBitmap(fIcons[i].get(), src, BRect(left, top, left+w, top+h));
        }
        SetDrawingMode(B_OP_COPY);
    }
    if (fDragging && Valid(fPressed) && fIcons[fPressed]) {
        auto* bitmap = fIcons[fPressed].get();
        BRect src = bitmap->Bounds();
        float pixels = hex::sizes[dock::indexOf(slots[fPressed],sizeIndex)];
        auto size = dock::fitIcon(src.Width()+1, src.Height()+1, pixels*scale);
        BRect ghost(0,0,size.width-1,size.height-1);
        ghost.OffsetTo(fDragPoint.x-ghost.Width()/2, fDragPoint.y-ghost.Height()/2);
        SetDrawingMode(B_OP_ALPHA);
        DrawBitmap(bitmap,src,ghost);
        SetDrawingMode(B_OP_COPY);
    }
}

int HexDockView::Hit(BPoint p) const
{
    const auto box = dock::measure(slots);
    float scale = LayoutScale();
    float pitch = hex::pitch(hex::sizes[dock::largest(slots,sizeIndex)]) * scale;
    for (int i = static_cast<int>(slots.size()) - 1; i >= 0; --i) {
        BPoint c = Center(slots[i], pitch, box);
        float rad=hex::radius(hex::sizes[dock::indexOf(slots[i],sizeIndex)])*scale;
        if (hex::inside(p.x-c.x, p.y-c.y, rad)) return i;
    }
    return -1;
}

void HexDockView::StopSpin()
{
    if (fSpinning < 0) return;
    fSpinTimer.reset();
    fSpinning = -1;
    Invalidate();
}

void HexDockView::StartSpin(int index)
{
    if (!fSpinOnPress || !Valid(index) || slots[index].path.empty()) return;
    fSpinning = index;
    fSpinStart = system_time();
    BMessage tick(kSpinTick);
    // A finite timer belongs only to this view, including inside Tracker.
    fSpinTimer.reset(new BMessageRunner(BMessenger(this), &tick, 16667, 21));
    if (fSpinTimer->InitCheck() != B_OK) StopSpin();
}

void HexDockView::MouseDown(BPoint where)
{
    StopSpin();
    fPressed = fDropTarget = -1;
    fDragging = false;
    BMessage* current = Window()->CurrentMessage();
    int32 buttons = 0;
    if (current) current->FindInt32("buttons", &buttons);
    selected = Hit(where);
    Invalidate();
    if ((buttons & B_SECONDARY_MOUSE_BUTTON) != 0) {
        SetHover(-1);
        BPopUpMenu* menu = new BPopUpMenu("The Hive Launcher options", false, false);
        BMenu* actions = new BMenu("Shortcuts");
        actions->AddItem(new BMenuItem("Add application or file...", new BMessage(kAdd)));
        actions->AddItem(new BMenuItem("Add folder...", new BMessage(kFolder)));
        if (selected >= 0 && !slots[selected].path.empty()) {
            BMessage* choose = new BMessage(kPickIcon);
            choose->AddInt32("tile", selected);
            actions->AddItem(new BMenuItem("Use own icon...", choose));
            BMessage* reset = new BMessage(kResetIcon);
            reset->AddInt32("tile", selected);
            auto* restore = new BMenuItem("Restore Tracker icon", reset);
            restore->SetEnabled(!slots[selected].iconPath.empty());
            actions->AddItem(restore);
        }
        BMenuItem* remove = new BMenuItem("Remove shortcut", new BMessage(kRemove));
        remove->SetEnabled(selected >= 0 && !slots[selected].path.empty());
        actions->AddItem(remove);
        actions->SetTargetForItems(this);
        menu->AddItem(actions);
        menu->AddSeparatorItem();
        if (selected >= 0) {
            BMenu* colours = new BMenu("Background colour");
            struct Choice { const char* label; int rgb; };
            const Choice options[] = {
                {"Default",-1}, {"Slate",0x36414d}, {"Silver",0xc8cfd5},
                {"Red",0xb94542}, {"Orange",0xe78328}, {"Honey",0xf6c343},
                {"Green",0x39845c}, {"Teal",0x187c85}, {"Blue",0x316bb0},
                {"Purple",0x7953a6}, {"Rose",0xc65b84}, {"Custom...",-2}
            };
            bool matched = false;
            for (const auto& option : options) {
                BMessage* msg = new BMessage(kColour);
                msg->AddInt32("tile", selected);
                msg->AddInt32("rgb", option.rgb);
                auto* item = new BMenuItem(option.label, msg);
                bool mark = option.rgb == slots[selected].colour;
                item->SetMarked(mark || (option.rgb == -2 && !matched));
                matched |= mark;
                colours->AddItem(item);
            }
            colours->SetTargetForItems(this);
            menu->AddItem(colours);
            BMenu* sides = new BMenu("Add hexagon");
            for (int side = 0; side < 6; ++side) {
                BMessage* add = new BMessage(kExtend);
                add->AddInt32("tile", selected);
                add->AddInt32("side", side);
                BMenuItem* item = new BMenuItem(dock::names[side], add);
                item->SetEnabled(dock::vacant(slots, dock::neighbor(slots[selected], side)));
                sides->AddItem(item);
            }
            sides->SetTargetForItems(this);
            menu->AddItem(sides);
            BMessage* erase = new BMessage(kDeleteTile);
            erase->AddInt32("tile", selected);
            auto* deleteTile = new BMenuItem(slots[selected].path.empty()
                ? "Remove hexagon" : "Remove hexagon and shortcut", erase);
            deleteTile->SetEnabled(dock::canRemove(slots, selected));
            menu->AddItem(deleteTile);
        }
        menu->AddSeparatorItem();
        menu->AddItem(new BMenuItem("Settings...",new BMessage(kSettings)));
        auto* help=new BMenu("Help");
        help->AddItem(new BMenuItem("User manual",new BMessage(kManual)));
        help->AddItem(new BMenuItem("About The Hive Launcher...",new BMessage(kAbout)));
        help->SetTargetForItems(this);
        menu->AddItem(help);
        menu->SetTargetForItems(this);
        menu->SetAsyncAutoDestruct(true);
        ConvertToScreen(&where);
        menu->Go(where, true, true, true);
        return;
    }
    if (buttons & B_PRIMARY_MOUSE_BUTTON) StartSpin(selected);
    fPressed = selected;
    fMouseDown = where;
    fDragging = false;
    fDropTarget = -1;
    if (selected >= 0) SetMouseEventMask(B_POINTER_EVENTS, B_LOCK_WINDOW_FOCUS);
}

void HexDockView::SetHover(int index)
{
    if (hover == index) return;
    fHoverTimer.reset();
    hover = index;
    fHoverTip = index < 0 ? std::string() : hive::shortcutTip(slots[index].path);
    SetToolTip(index < 0 ? nullptr : fHoverTip.c_str());
    if (index >= 0 && fMagnify) {
        fHoverStart = system_time();
        BMessage tick(kHoverTick);
        // Target this view. Tracker owns the host window in replicant mode.
        fHoverTimer.reset(new BMessageRunner(BMessenger(this), &tick, 16667, 7));
        if (fHoverTimer->InitCheck() != B_OK) fHoverTimer.reset();
    }
    Invalidate();
}

void HexDockView::MouseMoved(BPoint where, uint32 transit, const BMessage* drag)
{
    const bool outside = transit == B_EXITED_VIEW || transit == B_OUTSIDE_VIEW;
    const int hit = outside ? -1 : Hit(where);
    if (!Valid(fPressed)) {
        const int target = drag && drag->HasRef("refs") ? hit : -1;
        if (target != fDropTarget) {
            fDropTarget = target;
            Invalidate();
        }
        SetHover(drag ? -1 : hit);
        return;
    }
    if (!fDragging && !slots[fPressed].path.empty()
        && hive::moved(where.x-fMouseDown.x, where.y-fMouseDown.y)) {
        fDragging = true;
        StopSpin();
        SetHover(-1);
    }
    if (fDragging) {
        fDragPoint = where;
        fDropTarget = hit;
        Invalidate();
    }
}

void HexDockView::MouseUp(BPoint where)
{
    int pressed = fPressed;
    int released = Hit(where);
    bool dragged = fDragging;
    fPressed = fDropTarget = -1;
    fDragging = false;
    if (!Valid(pressed)) {
        Invalidate();
        return;
    }
    bool occupied = !slots[pressed].path.empty();
    auto action = hive::releaseAction(pressed, released, occupied, dragged);
    if (action != hive::Release::Activate) StopSpin();
    if (action == hive::Release::Transfer)
        SwapSlots(pressed, released);
    else if (action == hive::Release::Activate) {
        if (occupied) LaunchSlot(pressed);
        else BeginAdd(pressed);
    }
    SetHover(released);
    Invalidate();
}

void HexDockView::BeginAdd(int target) { PickFile(target); }
void HexDockView::FitReplica()
{
    const auto box = dock::measure(slots);
    auto size = hex::compact(hex::sizes[dock::largest(slots,sizeIndex)], box.halfWidth, box.halfHeight);
    if (Bounds().Width() != size.width || Bounds().Height() != size.height)
        ResizeTo(size.width, size.height);
}

void HexDockView::SetIconPixels(float value)
{
    const int next = hex::nearest(value);
    dock::shift(slots, sizeIndex, next);
    sizeIndex = next;
    if (fReplica) FitReplica();
    else if (Window()) {
        const auto box = dock::measure(slots);
        auto size = hex::compact(hex::sizes[dock::largest(slots,sizeIndex)], box.halfWidth, box.halfHeight);
        if (size.width > Bounds().Width() || size.height > Bounds().Height())
            Window()->ResizeTo(std::max(size.width, Bounds().Width()),
                std::max(size.height, Bounds().Height()));
    }
    ClearIconCache();
}
void HexDockView::ClearIconCache()
{
    StopSpin();
    SetHover(-1);
    fIcons.clear();
    Invalidate();
}

void HexDockView::FrameResized(float, float) { SetHover(-1); Invalidate(); }
void HexDockView::MessageReceived(BMessage* message)
{
    if (message->what == kSpinTick) {
        if (fSpinning >= 0) {
            if (system_time() - fSpinStart >= hive::spinDuration) StopSpin();
            else Invalidate();
        }
        return;
    }
    if (message->what == kHoverTick) {
        if (fHoverTimer) {
            if (system_time() - fHoverStart >= hive::hoverDuration)
                fHoverTimer.reset();
            Invalidate();
        }
        return;
    }
    if (message->what == B_MOUSE_WHEEL_CHANGED) {
        float dy = 0;
        if (message->FindFloat("be:wheel_delta_y", &dy) == B_OK) {
            if (dy == 0) return;
            const int next = std::clamp(sizeIndex + (dy > 0 ? -1 : 1), 0, 4);
            if (next == sizeIndex) return;
            SetIconPixels(hex::sizes[next]);
            Save();
        }
        return;
    }
    DispatchDockMessage(message);
}

namespace {
class DockWindow : public BWindow {
public:
    DockWindow()
        : BWindow(BRect(140, 110, 330, 290), "The Hive Launcher", B_TITLED_WINDOW,
            B_ASYNCHRONOUS_CONTROLS | B_QUIT_ON_WINDOW_CLOSE)
    {
        fDock = new HexDockView(Bounds());
        AddChild(fDock);
        SetSizeLimits(120, 3000, 110, 2500);
        fDock->Restore();
        Show();
    }
    bool QuitRequested() override
    {
        fDock->Save();
        return true;
    }
private:
    HexDockView* fDock;
};

class DockApp : public BApplication {
public:
    DockApp() : BApplication(kSignature) {}
    void AboutRequested() override { ShowAbout(); }
    void ReadyToRun() override { new DockWindow(); }
};
}  // namespace

int main()
{
    DockApp app;
    app.Run();
    return 0;
}
