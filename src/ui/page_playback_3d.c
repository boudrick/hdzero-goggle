#include "page_playback_3d.h"

#include <ctype.h>
#include <string.h>

#include "core/settings.h"

static void to_lower_str(char *dst, const char *src, size_t n) {
    size_t i = 0;
    for (; i + 1 < n && src[i]; i++)
        dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

static bool has_tag(const char *fname, const char *tag) {
    char a[256], b[64];
    to_lower_str(a, fname, sizeof(a));
    to_lower_str(b, tag, sizeof(b));
    return strstr(a, b) != NULL;
}

int playback_3d_resolve(const char *fname, int w, int h) {
    if (!fname)
        return 0;
    int cfg = (int)g_setting.playback.sbs_mode;
    if (cfg == SETTING_PLAYBACK_3D_SBS_HALF)
        return 1;
    if (cfg == SETTING_PLAYBACK_3D_SBS_FULL)
        return 2;
    if (cfg == SETTING_PLAYBACK_3D_OFF)
        return 0;

    // AUTO
    bool tag_sbs = has_tag(fname, "sbs") || has_tag(fname, "_3d") || has_tag(fname, "3d_") ||
                   has_tag(fname, "sidebyside") || has_tag(fname, "side by side");
    bool tag_full = has_tag(fname, "full") || has_tag(fname, "3840");
    bool tag_half = has_tag(fname, "half") || has_tag(fname, "960") || has_tag(fname, "h-sbs") ||
                    has_tag(fname, "hsbs");

    // Resolution heuristics (most reliable when demux info available)
    if (w >= 3500 && h <= 1200)
        return 2; // 3840x1080 SBS Full
    if ((w == 2560 && (h == 720 || h == 1080)) || (w == 1920 && h == 540))
        return 1; // common SBS Half containers

    if (tag_sbs || tag_full || tag_half) {
        if (tag_full)
            return 2;
        return 1;
    }
    return 0;
}

const char *playback_3d_label(int mode, bool swap) {
    if (mode == 2)
        return swap ? "3D SBS-F R<->L" : "3D SBS-F";
    if (mode == 1)
        return swap ? "3D SBS-H R<->L" : "3D SBS-H";
    return "2D";
}
