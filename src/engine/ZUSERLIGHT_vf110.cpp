// ZUSERLIGHT vtable slot 110 -- 0x00443970 -- load (deserialize) the user light from the stream edi and push it to the light pool; x87 code.
//
//   uint32_t __thiscall ZUSERLIGHT_vf110(ZUSERLIGHT* this, void* stream);    // RET 4; EAX = 0, or the EAX of this->slot0() (see below)
//
//   0x00442B80(this, stream);                                                // base-class load, result ignored
//   stream.read(this+0x1C, 1) ... (this+0x20, 1), (this+0x24, 1) via 0x005C0240;  (this+0x28, 1) ... (this+0x3C, 1) via 0x005C0150 (6 calls)   // thiscall(stream, ptr, 1), RET 8
//   0x005BF900(stream);                                                      // RET 0, result ignored
//   switch (this->0x1C) {                                                    // bounds check `cmp eax,3; ja end`, jump table at 0x443BA4
//     case 0..2:  pool = [[[0x6A8C64]+0x18A0]+0x18];  0x005BAA20(this->0x08, pool->slot21(1));
//                 buf[0x44] (the original's whole frame): +0x18 = this->0x20, +0x1C = this->0x28, +0x20 = this->0x2C, +0x24 = this->0x30
//                 case 1, 2: +0x30 = (float)(this->0x34 * 0.0174532924f), +0x2C = (float)(this->0x38 * ...)         // [0x640838], FLD/FMUL/FSTP
//                 case 2:    +0x40 = this->0x3C
//                 pool(g re-read)->slot28 / 30 / 32 (this->0x08->0x68, &buf)                    // 0x70 / 0x78 / 0x80
//     case 3:     fn = [0x6A8C88]; if (fn) fn(); else int3;                                      // INT3 (debug break) when the hook is not set
//   }
//   if ([[[0x6A8C64]+0x98]+0x5D1F] != 0) { r = this->slot0(); this->0x18 |= 8; return r; }       // `mov eax,[esi]; call [eax]`: the entry EAX is the vtable pointer
//   return 0;                                                                // EAX = the tested value = 0
//
// EAX AT THE RET: 0, or this->slot0()'s EAX: ZUSERLIGHT_vf000 may return `obj` or the last call's EAX and a subclass may differ, so the call goes through a preload thunk (ECX = this,
// EAX = EDX = vtable like the original). Nothing after the call writes EAX (`or [esi+0x18],8` touches only memory).
// R2: the local buffer passed to the pool methods is the original's whole frame (`sub esp,0x44`): 0x44 bytes; only the fields listed above are written by the function.
// Globals: 0x006A8C64 (pointer, read at each use), 0x006A8C88 (a function pointer, read once on case 3).
// NOT DRIVEN BY THE LAB AS A COMPARISON: none; the INT3 path is driven with a vectored handler that skips the breakpoint (the reimplementation executes __debugbreak() too).
// Verified in the function lab (tests/lab/ZUSERLIGHT_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; call fn   (callee RET 0)
__declspec(naked) uint32_t __stdcall ZUSERLIGHT_vf110_V0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// *(float*)dst = (float)(*(float*)src * [0x640838])   (FLD / FMUL m32 / FSTP m32)
inline void FMulStore(const void* src, void* dst) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fld  dword ptr [eax]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZUSERLIGHT_vf110(void* self, void* /*edx*/, void* stream) {
    alignas(4) uint8_t buf[0x44];
    const uint32_t s = P(self);
    h2::callThis<uint32_t>(0x00442B80, self, P(stream));
    h2::callThis<uint32_t>(0x005C0240, stream, s + 0x1Cu, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, s + 0x20u, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, s + 0x24u, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x28u, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x2Cu, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x30u, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x34u, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x38u, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, s + 0x3Cu, 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    const uint32_t sel = h2::rd<uint32_t>(self, 0x1C);
    if (sel <= 3u) {
        if (sel == 3u) {
            const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
            if (fn != 0u) reinterpret_cast<void(*)()>(static_cast<uintptr_t>(fn))();
            else __debugbreak();
        } else {
            const void* pool = PP(h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18));
            const uint32_t sub = h2::rd<uint32_t>(self, 0x08);
            h2::callThis<uint32_t>(0x005BAA20, PP(sub), h2::vcall<uint32_t>(pool, 21, 1u));
            if (sel == 0u) {
                h2::wr<uint32_t>(buf, 0x18, h2::rd<uint32_t>(self, 0x20));
                h2::wr<uint32_t>(buf, 0x1C, h2::rd<uint32_t>(self, 0x28));
                h2::wr<uint32_t>(buf, 0x20, h2::rd<uint32_t>(self, 0x2C));
                h2::wr<uint32_t>(buf, 0x24, h2::rd<uint32_t>(self, 0x30));
                const void* const pool2 = PP(h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18));
                h2::vcall<uint32_t>(pool2, 28, h2::rd<uint32_t>(h2::rdp(self, 8), 0x68), P(buf));
            } else {
                FMulStore(static_cast<const uint8_t*>(self) + 0x34, buf + 0x30);
                h2::wr<uint32_t>(buf, 0x18, h2::rd<uint32_t>(self, 0x20));
                h2::wr<uint32_t>(buf, 0x1C, h2::rd<uint32_t>(self, 0x28));
                const uint32_t a2c = h2::rd<uint32_t>(self, 0x2C);
                FMulStore(static_cast<const uint8_t*>(self) + 0x38, buf + 0x2C);
                h2::wr<uint32_t>(buf, 0x20, a2c);
                h2::wr<uint32_t>(buf, 0x24, h2::rd<uint32_t>(self, 0x30));
                if (sel == 2u) h2::wr<uint32_t>(buf, 0x40, h2::rd<uint32_t>(self, 0x3C));
                const void* const pool2 = PP(h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18));
                h2::vcall<uint32_t>(pool2, sel == 1u ? 30u : 32u, h2::rd<uint32_t>(h2::rdp(self, 8), 0x68), P(buf));
            }
        }
    }
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t w = h2::rd<uint32_t>(eng, 0x5D1F);
    if (w == 0u) return w;
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r = ZUSERLIGHT_vf110_V0(h2::rd<uint32_t>(PP(vt), 0), s, vt, vt);
    h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(self, 0x18) | 8u);
    return r;
}

} // namespace h2::impl
