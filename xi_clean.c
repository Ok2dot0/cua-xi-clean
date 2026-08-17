// xi_clean.c — remove leaked "CUA ..." virtual master pointer/keyboard pairs.
// Keeps the core pointer/keyboard and all slave devices. Only touches
// devices whose name starts with "CUA ".
#include <stdio.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/extensions/XInput2.h>
#include <X11/extensions/XI2.h>

int main(void) {
    Display *d = XOpenDisplay(NULL);
    if (!d) { fprintf(stderr, "cannot open display\n"); return 1; }

    int ndev = 0;
    XIDeviceInfo *info = XIQueryDevice(d, XIAllDevices, &ndev);

    int removed = 0;
    for (int pass = 0; pass < 3; pass++) {
        info = XIQueryDevice(d, XIAllDevices, &ndev);
        int changed = 0;
        for (int i = 0; i < ndev; i++) {
            if (strncmp(info[i].name, "CUA ", 4) != 0) continue;
            if (info[i].use != XIMasterPointer) continue;
            XIAnyHierarchyChangeInfo change;
            memset(&change, 0, sizeof(change));
            change.type = XIRemoveMaster;
            change.remove.deviceid = info[i].deviceid;
            change.remove.return_mode = XIFloating;
            change.remove.return_pointer = 2;
            change.remove.return_keyboard = 3;
            XIChangeHierarchy(d, &change, 1);
            printf("removed master id=%d name='%s'\n",
                   info[i].deviceid, info[i].name);
            removed++;
            changed = 1;
        }
        XSync(d, False);
        XIFreeDeviceInfo(info);
        if (!changed) break;
    }
    XCloseDisplay(d);
    printf("done, removed %d master pairs\n", removed);
    return 0;
}
