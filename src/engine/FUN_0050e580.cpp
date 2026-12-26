// FUN_0050e580 -- 0x0050E580 -- method of waypointfollow.cpp (thiscall, TWO stack arguments `id` and `out`, RET 8): look the object `o` up with 0x00424330([g_pSysInterface+0x98], id), let it fill a
// frame with slot 33 (+0x84, two stack arguments), ask slot 115 (+0x1CC, one stack argument 0x002000E1) and, when AL != 0, let 0x0050E3E0(o, A, B) adjust the frame; finally copy the 3-float vector
// at frame+0 to `out` (first float THROUGH THE x87, `fld ; fstp`: it quiets a signalling NaN; the other two as plain dwords) and return `out`.
//
//   uint32_t __thiscall FUN_0050e580(void* this, uint32_t id, void* out);    // RET 8; EAX = out
//
//   o = 0x00424330(eng, id);                                // eng = [[0x006A8C64]+0x98]; __thiscall, one stack argument (tail jump inside, RET 4); the result is a full pointer
//   o->vf33(&A, &B);                                        // `call [edx+0x84]`, two stack arguments (pushed &B then &A: arg1 = A = frame+0x0C, arg2 = B = frame+0x00)
//   if ((uint8_t)o->vf115(0x002000E1))                      // `call [edx+0x1CC]`, ONE stack argument; only AL is tested
//       0x0050E3E0(o, &A, &B);                              // pushes (esi, A, B) = THREE stack arguments, RET 12; ECX = this is loaded but the callee never reads it (its prefix writes ECX first)
//   *(float*)out = (x87 fld/fstp) B[0];  dword[out+4] = B[1];  dword[out+8] = B[2];  return out;
//
// LOCAL FRAME (R2): `sub esp,0x30` -> a 0x30-byte frame with the original's layout (B = +0x00 .. 0x0B, A = +0x0C .. 0x2F). Every push is popped by the call it precedes. RECEIVER of slots 33 / 115:
// the object returned by 0x00424330 (an engine object table lookup), class not visible here ("receiver unknown slot 33, 115"). EAX at the ret is `mov eax,[esp+0x40]` = out, a full write.
// x87: the float store keeps `fld dword ptr [src] ; fstp dword ptr [dst]` (a C++ float copy would not quiet a signalling NaN). Size 120. Verified in tests/lab/FUN_0050e580.cpp.
// Global: 0x006A8C64 (pointer, read once, unchecked). No direct caller (vtable slot only: none found). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(noinline) void FUN_0050e580_FloatCopy(void* dst, const void* src) {
    __asm {
        mov  eax, dword ptr [src]
        mov  edx, dword ptr [dst]
        fld  dword ptr [eax]
        fstp dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall FUN_0050e580(void* self, void* /*edx*/, uint32_t id, void* out) {
    alignas(16) uint8_t frame[0x30];
    void* const A = frame + 0x0C;
    void* const B = frame;
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, eng, id);
    h2::vcall<uint32_t>(o, 33, reinterpret_cast<uint32_t>(A), reinterpret_cast<uint32_t>(B));
    const uint32_t r = h2::vcall<uint32_t>(o, 115, 0x002000E1u);
    if ((r & 0xFFu) != 0u) h2::callThis<uint32_t>(0x0050E3E0, self, reinterpret_cast<uint32_t>(o), reinterpret_cast<uint32_t>(A), reinterpret_cast<uint32_t>(B));
    FUN_0050e580_FloatCopy(out, B);
    h2::wr<uint32_t>(out, 4, h2::rd<uint32_t>(B, 4));
    h2::wr<uint32_t>(out, 8, h2::rd<uint32_t>(B, 8));
    return reinterpret_cast<uint32_t>(out);
}

} // namespace h2::impl
