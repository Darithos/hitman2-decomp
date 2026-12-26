// FUN_005b4e20 -- 0x005B4E20 -- iozip.cpp: reads one zip entry's data into `dst`: stored entries (method 0) are read straight from the file object, deflated entries (method 8) are read in 128 KB chunks and
// inflated through a raw-deflate zlib stream. Returns `dst` on success, 0 on failure.
//
//   uint32_t __thiscall FUN_005b4e20(void* this, void* hdr, void* dst, uint32_t /*arg3, never read*/, uint32_t dstSize);   // RET 16
//   `this` + 0x11 = the file handle value, + 0x15 = the file object (vtable slot 5 (+0x14) = read(buf, count, handle), 3 stack arguments), + 0x4 = the last zlib result.
//   hdr: word [hdr+4] = compression method, dword [hdr+0xE] = compressed size.
//
//   method == 0:  file->vf5(dst, dstSize, [this+0x11]);  return dst;
//   method != 8:  return 0                                    (the original also stores 0 into its own argument slot: writes own arg slot)
//   method == 8:  z_stream zs (0x38 bytes on the stack): next_out = dst, avail_out = dstSize, zalloc = zfree = 0 (the other fields are left uninitialised);
//       r = 0x005D0490(&zs, -15, 0x00699A9C /* the zlib version string */, 0x38) [inflateInit2_, stdcall, RET 16];  [this+4] = r;  if (r != 0) return 0;     // no inflateEnd on this path
//       remaining = [hdr+0xE];   do { chunk = min(remaining, 0x20000);  zs.next_in = buf;  zs.avail_in = file->vf5(buf, chunk, [this+0x11]);       // buf = the 128 KB stack buffer (chkstk with EAX = 0x20000)
//                     r = 0x005D05A0(&zs, chunk < remaining ? 1 : 4) [inflate, stdcall, RET 8];  [this+4] = r;  remaining -= chunk; } while (remaining != 0);      // the result of an inflate call never ends the loop
//       0x005D0440(&zs) [inflateEnd, stdcall, RET 4];   last = [this+4] (re-read);
//       return (last == 1 || (last == -5 && zs.avail_out == 0)) ? dst : 0;           // the original's third test `ebx == edi` compares remaining with 0 and is always true here (the loop only ends at 0)
// EAX = dst or 0 on every path (set after the last call: no call result reaches EAX). Convention: ECX = this (moved to ESI first), four stack arguments, RET 16; callers 0x005B5769 and 0x005B66A0 (not read).
// WHY the C++ is not naked: EBP frame with a 128 KB local that the compiler's own __chkstk covers (the original calls 0x005A1750 = _chkstk with EAX = 0x20000 and is not called here), no x87, no computed jump.
// Filler: `nop` at 0x005B4E9F (pad 0x005B4E9F(1 byte, skipped). Receiver of the read slot: the file object at [this+0x15], class unknown (slot 5, 3 args, pops 12 inferred from the call site; audited centrally).
// Verified in the function lab (tests/lab/FUN_005b4e20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b4e20(void* self, void* /*edx*/, void* hdr, void* dst, uint32_t /*arg3*/, uint32_t dstSize) {
    uint8_t buf[0x20000];
    uint32_t zs[14];   // z_stream, 0x38 bytes: next_in, avail_in, total_in, next_out, avail_out, total_out, msg, state, zalloc, zfree, opaque, data_type, adler, reserved
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t dstp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
    const uint32_t method = rd<uint16_t>(hdr, 4);
    if (method == 0u) {
        vcall<uint32_t>(rdp(s, 0x15), 5, dstp, dstSize, rd<uint32_t>(s, 0x11));
        return dstp;
    }
    if (method != 8u) return 0u;
    uint32_t remaining = rd<uint32_t>(hdr, 0xE);
    zs[3] = dstp;
    zs[4] = dstSize;
    zs[8] = 0u;
    zs[9] = 0u;
    const uint32_t strm = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(zs));
    const uint32_t bufp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
    const int initRes = callStd<int>(0x005D0490, strm, -15, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00699A9C))), 0x38u);
    wr<uint32_t>(s, 4, static_cast<uint32_t>(initRes));
    if (initRes != 0) return 0u;
    while (remaining != 0u) {
        zs[0] = bufp;
        const uint32_t chunk = remaining > 0x20000u ? 0x20000u : remaining;
        zs[1] = vcall<uint32_t>(rdp(s, 0x15), 5, bufp, chunk, rd<uint32_t>(s, 0x11));
        const int r = callStd<int>(0x005D05A0, strm, chunk < remaining ? 1u : 4u);
        wr<uint32_t>(s, 4, static_cast<uint32_t>(r));
        remaining -= chunk;
    }
    callStd<uint32_t>(0x005D0440, strm);
    const int last = rd<int>(s, 4);
    if (last == 1 || (last == -5 && zs[4] == 0u)) return dstp;
    return 0u;
}

} // namespace h2::impl
