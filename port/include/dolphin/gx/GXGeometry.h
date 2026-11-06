/* Port overlay: Kero calls the SDK's three-argument GXSetArray. Aurora's
 * takes the array's size and byte order too; size 0 means "unknown" (the
 * patched Aurora sizes the upload from the indices each draw uses) and the
 * arrays come straight from big-endian disc data. */
#ifndef KERO_PORT_GXGEOMETRY_H
#define KERO_PORT_GXGEOMETRY_H
#include <dolphin/gx/GXStruct.h>
#include_next <dolphin/gx/GXGeometry.h>

#define GXSetArray(attr, data, stride) GXSetArray((attr), (data), 0, (stride), false)
#endif
