// Install and verify both Tracker icon sizes in resources and BFS attributes.
#include <Application.h>
#include <AppFileInfo.h>
#include <Bitmap.h>
#include <File.h>
#include <Screen.h>
#include <cstdio>
#include <cstring>
#include "IconData.h"

static bool install(BAppFileInfo& info, BScreen& screen, int size,
    icon_size which, const unsigned char* rgba)
{
    BRect bounds(0,0,size-1,size-1);
    BBitmap icon(bounds, B_CMAP8), readback(bounds, B_CMAP8);
    if (icon.InitCheck()!=B_OK || readback.InitCheck()!=B_OK) return false;
    for (int y=0; y<size; ++y) {
        uint8* row = static_cast<uint8*>(icon.Bits()) + y*icon.BytesPerRow();
        for (int x=0; x<size; ++x, rgba+=4)
            row[x] = rgba[3]<128 ? B_TRANSPARENT_MAGIC_CMAP8
                : screen.IndexForColor(rgba[0],rgba[1],rgba[2]);
    }
    if (info.SetIcon(&icon,which)!=B_OK) return false;
    return info.GetIcon(&readback,which)==B_OK
        && std::memcmp(icon.Bits(),readback.Bits(),icon.BitsLength())==0;
}

int main(int argc, char** argv)
{
    if (argc!=2) return 2;
    BApplication app("application/x-vnd.BeeHappy-HiveIconBuilder");
    BScreen screen;
    BFile file(argv[1],B_READ_WRITE);
    BAppFileInfo info(&file);
    if (!screen.IsValid() || info.InitCheck()!=B_OK || !info.IsUsingResources()
        || !install(info,screen,16,B_MINI_ICON,icon16)
        || !install(info,screen,32,B_LARGE_ICON,icon32)) {
        std::fprintf(stderr,"Cannot embed or verify the Tracker icons in %s\n",argv[1]);
        return 1;
    }
    return 0;
}
