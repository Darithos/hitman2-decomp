// FUN_005b48d0 -- 0x005B48D0 -- iozip.cpp: writes one zip entry's data to the archive file: stored entries (method 0) in one write, deflated entries (method 8) through a zlib deflate stream in 16 KB chunks.
// Updates the entry's compressed size at [hdr+0x10] and reports short writes through the system log object.
//
//   uint32_t __thiscall FUN_005b48d0(void* this, void* hdr, const void* src);   // RET 8
//   `this` + 0x11 = the file handle value, + 0x15 = the file object (vtable slot 6 (+0x18) = write(buf, count, handle), 3 stack arguments), + 0x1D = the deflate level.
//   hdr: word [hdr+6] = compression method, dword [hdr+0x10] = compressed size so far, dword [hdr+0x14] = uncompressed size.
//
//   method 0:  w = file->vf6(src, [hdr+0x14], [this+0x11]);   if ((int)w < (int)[hdr+0x14]) log(0x00699A38);   [hdr+0x10] = [hdr+0x14];   return [hdr+0x14];
//   method other than 8: return method;
//   method 8:  z_stream zs (0x38 bytes on the stack): next_in = src, avail_in = [hdr+0x14], zalloc = zfree = 0 (the other fields uninitialised);  out = a 0x4000-byte stack buffer (+ the 0x3C bytes of frame);
//       r = 0x005CF090(&zs, [this+0x1D], 0x00699A9C /* zlib version string */, 0x38) [deflateInit_, stdcall, RET 16];   if (r != 0) return r;
//       skip = 2;                                                  // the 2-byte zlib header of the first chunk is not written
//       do { zs.next_out = out;  zs.avail_out = 0x4000;
//            r = 0x005CF330(&zs, 4 /* Z_FINISH */) [deflate, stdcall, RET 8];
//            count = 0x4000 - zs.avail_out - skip;   [hdr+0x10] += count;
//            if (file->vf6(out + skip, count, [this+0x11]) != count) { 0x005CF680(&zs) [deflateEnd, stdcall, RET 4];  log(0x00699A6C); }        // a short write is logged, the loop goes on
//            skip = 0;
//       } while (r != 1 /* Z_STREAM_END */);
//       return 0x005CF680(&zs);                                    // EAX = deflateEnd's result
//   log(s) = sys->vf13(sys, s) with sys = [0x006A8C5C] (read through the .rdata dword 0x006643D0): a `__cdecl` slot with two stack arguments (`add esp,8`), ECX = the address of the global (not read by the callee: as in CSharedCom_GetVal).
// EAX AT THE RET: method 0: [hdr+0x14] (re-read); other methods: the method word; init failure: its result; success: deflateEnd's result; no virtual call result reaches EAX.
// Convention: ECX = this (moved to EBP), two stack arguments, RET 8; callers FUN_005b4a10 (0x005B4D5F, 0x005B4DB2). The original calls 0x005A1750 (_chkstk, EAX = 0x403C) for its 16 KB frame; the compiler's own
// __chkstk covers the C++ version (not called here). Filler: `lea ebx,[ebx]` at 0x005B493A (6 bytes: pad 0x005B493A(6 bytes, skipped: dead alignment before the loop head).
// Receivers: the file object at [this+0x15] and the log object [0x006A8C5C], classes unknown (slot 6 pops 12 and slot 13 is cdecl with 2 arguments, both read from the call sites; audited centrally).
// Verified in the function lab (tests/lab/FUN_005b48d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// sys->vf13(sys, text): __cdecl, 2 stack arguments (the caller pops them).
inline void F48d0_Log(uint32_t text) {
    void* const sys = h2::gp(0x006A8C5C);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(sys, 0)));
    reinterpret_cast<uint32_t(__cdecl*)(void*, uint32_t)>(vt[13])(sys, text);
}
} // namespace

uint32_t __fastcall FUN_005b48d0(void* self, void* /*edx*/, void* hdr, void* src) {
    uint8_t out[0x4000];
    uint32_t zs[14];   // z_stream, 0x38 bytes: next_in, avail_in, total_in, next_out, avail_out, total_out, msg, state, zalloc, zfree, opaque, data_type, adler, reserved
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint8_t* const h = static_cast<uint8_t*>(hdr);
    const uint32_t srcp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
    const uint32_t method = rd<uint16_t>(h, 6);
    if (method == 0u) {
        const uint32_t w = vcall<uint32_t>(rdp(s, 0x15), 6, srcp, rd<uint32_t>(h, 0x14), rd<uint32_t>(s, 0x11));
        if (static_cast<int>(w) < static_cast<int>(rd<uint32_t>(h, 0x14))) F48d0_Log(0x00699A38u);
        wr<uint32_t>(h, 0x10, rd<uint32_t>(h, 0x14));
        return rd<uint32_t>(h, 0x14);
    }
    if (method != 8u) return method;
    zs[0] = srcp;
    zs[8] = 0u;
    zs[9] = 0u;
    zs[1] = rd<uint32_t>(h, 0x14);
    const uint32_t strm = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(zs));
    const uint32_t outp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    const int initRes = callStd<int>(0x005CF090, strm, rd<uint32_t>(s, 0x1D), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00699A9C))), 0x38u);
    if (initRes != 0) return static_cast<uint32_t>(initRes);
    uint32_t skip = 2u;
    int r;
    do {
        zs[3] = outp;
        zs[4] = 0x4000u;
        r = callStd<int>(0x005CF330, strm, 4u);
        const uint32_t count = 0x4000u - zs[4] - skip;
        wr<uint32_t>(h, 0x10, rd<uint32_t>(h, 0x10) + count);
        const uint32_t w = vcall<uint32_t>(rdp(s, 0x15), 6, outp + skip, count, rd<uint32_t>(s, 0x11));
        if (w != count) {
            callStd<uint32_t>(0x005CF680, strm);
            F48d0_Log(0x00699A6Cu);
        }
        skip = 0u;
    } while (r != 1);
    return callStd<uint32_t>(0x005CF680, strm);
}

} // namespace h2::impl
