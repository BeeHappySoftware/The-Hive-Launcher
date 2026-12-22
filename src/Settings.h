#pragma once
// Included inside the launcher's private namespace.
constexpr uint32 kSettings = 'hSet';
constexpr uint32 kCommit = 'hCom';
constexpr uint32 kScope = 'hSco';
constexpr uint32 kChoice = 'hOpt';

class HiveSettings : public BWindow {
    BMessenger target;
    int tile;
    dock::Range range;
    BMenuField *style, *size, *gradient;
    BCheckBox *all, *magnify, *highlight, *spin;
    static BMenuField* Field(const char* name, const char* label,
        std::initializer_list<const char*> options, int current)
    {
        auto* popup = new BPopUpMenu(name, true, true);
        for (const char* option : options)
            popup->AddItem(new BMenuItem(option, new BMessage(kChoice)));
        popup->ItemAt(current)->SetMarked(true);
        auto* field = new BMenuField(name, label, popup);
        field->SetDivider(145);
        return field;
    }
    static int Choice(BMenuField* field)
    {
        return field->Menu()->IndexOf(field->Menu()->FindMarked());
    }
    void Refresh()
    {
        for (int i=0;i<5;++i)
            size->Menu()->ItemAt(i)->SetEnabled(all->Value() || (i>=range.low && i<=range.high));
        if (!all->Value() && Choice(size)<5)
            size->Menu()->ItemAt(std::clamp(Choice(size),range.low,range.high))->SetMarked(true);
    }
public:
    HiveSettings(BMessenger receiver,const dock::Grid& grid,int selected,int base,int finish,
        bool zoomOnHover, bool lightOnHover, bool spinOnPress)
        : BWindow(BRect(80,80,550,415),"The Hive Launcher - Settings",B_MODAL_WINDOW,
            B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS),
          target(receiver), tile(selected)
    {
        bool valid = tile>=0 && tile<int(grid.size());
        if (valid) range=dock::limits(grid,tile,base);
        style=Field("style","Render style",{"2D flat","3D raised","3D Haiku perspective"},finish);
        size=Field("size","Icon and hexagon",{"16 px","24 px","32 px","48 px","64 px","Keep existing sizes"},
            valid ? dock::indexOf(grid[tile],base) : dock::keepSize);
        gradient=Field("gradient","Background fill",{"Solid","Light from above","Light from left","Diagonal light","Keep existing fills"},
            valid ? grid[tile].gradient : dock::keepFill);
        all=new BCheckBox("scope","Apply size and fill to all hexagons",new BMessage(kScope));
        all->SetValue(valid ? B_CONTROL_OFF : B_CONTROL_ON);
        all->SetEnabled(valid);
        magnify = new BCheckBox("magnify", "Magnify on hover", new BMessage(kChoice));
        highlight = new BCheckBox("highlight", "Highlight on hover", new BMessage(kChoice));
        spin = new BCheckBox("spin", "Spin on press", new BMessage(kChoice));
        spin->SetValue(spinOnPress ? B_CONTROL_ON : B_CONTROL_OFF);
        magnify->SetValue(zoomOnHover ? B_CONTROL_ON : B_CONTROL_OFF);
        highlight->SetValue(lightOnHover ? B_CONTROL_ON : B_CONTROL_OFF);
        auto* ok=new BButton("apply","Apply",new BMessage(kCommit));
        BLayoutBuilder::Group<>(this,B_VERTICAL,10)
            .SetInsets(16)
            .Add(new BStringView("heading","Whole hive"))
            .Add(style)
            .AddGroup(B_HORIZONTAL,12)
                .Add(magnify).Add(highlight)
            .End()
            .Add(spin)
            .Add(new BStringView("tile",valid ? "Selected hexagon" : "All hexagons"))
            .Add(size).Add(gradient).Add(all)
            .Add(new BStringView("hint","Neighbours may differ by up to two size steps."))
            .AddGroup(B_HORIZONTAL,8)
                .AddGlue()
                .Add(new BButton("cancel","Cancel",new BMessage(B_QUIT_REQUESTED)))
                .Add(ok)
            .End();
        SetDefaultButton(ok);
        Refresh();
        CenterOnScreen();
    }
    void MessageReceived(BMessage* message) override
    {
        switch(message->what) {
            case kChoice: return;
            case kScope:
                size->Menu()->ItemAt(dock::keepSize)->SetMarked(true);
                gradient->Menu()->ItemAt(dock::keepFill)->SetMarked(true);
                Refresh();
                return;
            case kCommit: {
                BMessage change(kCommit);
                change.AddInt32("tile",all->Value() ? -1 : tile);
                change.AddInt32("style",Choice(style));
                change.AddInt32("preset",Choice(size));
                change.AddInt32("fill",Choice(gradient));
                change.AddBool("magnify", magnify->Value() == B_CONTROL_ON);
                change.AddBool("highlight", highlight->Value() == B_CONTROL_ON);
                change.AddBool("spinOnPress", spin->Value() == B_CONTROL_ON);
                target.SendMessage(&change);
                PostMessage(B_QUIT_REQUESTED);
                return;
            }
            default: BWindow::MessageReceived(message);
        }
    }
};
