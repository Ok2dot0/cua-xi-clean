// xi_list.c — list XInput2 devices (find leaked cua-driver virtual masters)
#include <stdio.h>
#include <X11/Xlib.h>
#include <X11/extensions/XInput2.h>

static const char *use_name(int use) {
    switch (use) {
    case XIMasterPointer:   return "MASTER_POINTER";
    case XIMasterKeyboard:  return "MASTER_KEYBOARD";
    case XISlavePointer:    return "SLAVE_POINTER";
    case XISlaveKeyboard:   return "SLAVE_KEYBOARD";
    case XIFloatingSlave:   return "FLOATING_SLAVE";
    default:                return "?";
    }
}

int main(void) {
    Display *d = XOpenDisplay(NULL);
    if (!d) { fprintf(stderr, "cannot open display\n"); return 1; }
    int ndev = 0;
    XIDeviceInfo *info = XIQueryDevice(d, XIAllDevices, &ndev);
    for (int i = 0; i < ndev; i++)
        printf("id=%d use=%d(%s) attached_to=%ld name='%s'\n",
               info[i].deviceid, info[i].use, use_name(info[i].use),
               (long)info[i].attachment, info[i].name);
    XIFreeDeviceInfo(info);
    XCloseDisplay(d);
    return 0;
}
