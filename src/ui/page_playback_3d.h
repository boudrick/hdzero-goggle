#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

// 0=2D, 1=SBS Half, 2=SBS Full
int playback_3d_resolve(const char *fname, int w, int h);
const char *playback_3d_label(int mode, bool swap);

#ifdef __cplusplus
}
#endif
