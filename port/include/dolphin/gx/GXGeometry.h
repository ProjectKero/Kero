/* Port overlay: Kero calls the SDK's three-argument GXSetArray. Aurora's
 * takes the array's size and byte order too. Size 0 means "unknown": the
 * patched Aurora sizes the upload from the indices each draw uses. The
 * arrays are in native byte order, because the port converts the disc data
 * when it loads (the game reads the same vertices on the CPU). */
#ifndef KERO_PORT_GXGEOMETRY_H
#define KERO_PORT_GXGEOMETRY_H
#include <dolphin/gx/GXStruct.h>
#include_next <dolphin/gx/GXGeometry.h>

#define GXSetArray(attr, data, stride) GXSetArray((attr), (data), 0, (stride), true)
#endif
