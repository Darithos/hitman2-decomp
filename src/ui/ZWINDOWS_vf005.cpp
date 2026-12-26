// ZWINDOWS vtable slot 5 -- 0x004BCBC0 -- save the window to a stream (the writer counterpart of vf006): parent save, then fields / the three embedded containers' contents.
// Returns 1 (a full EAX: every reachable path leaves EAX = 0 before `mov al,1`).
//
//   uint32_t __thiscall ZWINDOWS_vf005(ZWINDOWS* this, ZSaveGame* stream);        // RET 4
//
// 0x0043F0B0(this, stream);                            // parent (ZGROUP) saver, __thiscall RET 4, result dead
// a = 0x00424310(sys->+0x98, this->+0x68);             // GeomPtrToRef (`mov ecx,[ecx+4]; jmp 0x004283E0`), __thiscall RET 4; g_pSysInterface read #1
// b = 0x00424310(sys->+0x98, this->+0x1D4);            // g_pSysInterface RE-READ (#2), this+0x1D4 read after the first call
// stream << a;  stream << this->+0x6C;  stream << b;   // 0x0042BDC0(stream, value): __thiscall RET 4 (`stream.vf4(&value, 4)`), result dead
// stream << (uint8)this->+0x5F4;  << (uint8)+0x5F5;  << (uint8)+0x5F3;                          // 0x0042BE00(stream, zero-extended byte): RET 4
// stream << this->+0x90;
// for obj in { this+0x1A0, this+0xC4 }:                // two embedded containers (vtables 0x0065F098 / 0x0063B4B0), vtable pointer re-read before EVERY call
//     r = obj.vf5();                                   // [vt+0x14], no stack argument; stream << r (the full EAX is pushed)
//     if (obj != 0) {                                  // always true (this + const), kept
//         obj.vf18(&F0);                               // [vt+0x48], 1 arg: begin(&cursor)
//         r = obj.vf20(&F0);                           // [vt+0x50], 1 arg: next(&cursor), EAX = the element
//         if (F0 != 0) do { stream << r;  r = obj.vf20(&F0); } while (F0 != 0);     // F0 is re-read from the frame after each call
//     }
// obj = this + 0x98 (the original keeps ONLY this pointer from here on):
//     r = obj.vf5();  stream << r;
//     if (obj != 0) {                                  // always true
//         obj.vf18(&F0);
//         e = obj.vf21(&F0);                           // [vt+0x54], 1 arg: next element pointer (0 ends the loop)
//         while (e != 0) {
//             stream << e->[0];                        // ecx = [ebx] read before the push
//             stream << (float) obj.vf33(e);           // [vt+0x84], 1 arg, float in ST0; `push ecx; fstp [esp]`: ONE x87 store (rounds to single), the stream sees the 4 bytes
//             stream.vf4(e + 4, 0xD);                  // [stream vt+0x10]: stream vtable re-read here; args (e+4, 13)
//             e = obj.vf21(&F0);
//         }
//     }
// return 1;                                            // `mov al,1`; EAX was 0 on every reachable path (= the null result of the last vf21 / the loop exit test `mov ebx,eax; test`)
//
// Frame (sub esp,0xC): only F0 is used (the address given to vf18 / vf20 / vf21); the local here is the whole 0xC-byte frame (volatile, mocks may write all of it).
// Callee-EAX: 0x00424310 / 0x0042BDC0 / 0x0042BE00 / 0x0043F0B0 and every container slot used (5 -> 0x005AEF60, 18 -> 0x005AF310, 20 -> 0x005AE2D0, 21 -> 0x005AF350, 33 -> 0x005AF840 / 0x005ADEC0) are
// clean (tools/audit_callee_eax.py logic): a full EAX that is pushed as a value (slot 5, 20) comes unchanged from the callee. The EAX at the ret does not depend on any callee.
// Unreachable path: `test edi,edi; jz` for this+0x98 == 0 (never: this+const); the original would then return the stream reader's EAX (| 1). Reproduced below, not driven by the lab.
// Globals: 0x006A8C64 (pointer, read twice). Unchecked by the lab: all callees are mocks; the real containers' cursor semantics; ST0 values the real vf33 leaves beyond float range.
// Verified in the function lab (tests/lab/ZWINDOWS_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t* ZWINDOWS_vf005_P(volatile uint32_t& v) { return const_cast<uint32_t*>(&v); }
inline uint32_t ZWINDOWS_vf005_U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZWINDOWS_vf005(void* self, void* /*edx*/, void* stream) {
    volatile uint32_t F[3];                                           // the original's 0xC-byte frame; F[0] is the cursor
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0043F0B0, self, stream);
    const uint32_t a = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x68));
    const uint32_t d1d4 = h2::rd<uint32_t>(self, 0x1D4);
    const uint32_t b = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), d1d4);
    h2::callThis<uint32_t>(0x0042BDC0, stream, a);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x6C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, b);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x5F4)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x5F5)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x5F3)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x90));
    for (int which = 0; which < 2; ++which) {
        uint8_t* const obj = t + (which == 0 ? 0x1A0 : 0xC4);
        uint32_t r = h2::vcall<uint32_t>(obj, 0x14 / 4);
        h2::callThis<uint32_t>(0x0042BDC0, stream, r);
        if (reinterpret_cast<uintptr_t>(obj) != 0) {
            h2::vcall<uint32_t>(obj, 0x48 / 4, ZWINDOWS_vf005_P(F[0]));
            r = h2::vcall<uint32_t>(obj, 0x50 / 4, ZWINDOWS_vf005_P(F[0]));
            if (F[0] != 0) {
                do {
                    h2::callThis<uint32_t>(0x0042BDC0, stream, r);
                    r = h2::vcall<uint32_t>(obj, 0x50 / 4, ZWINDOWS_vf005_P(F[0]));
                } while (F[0] != 0);
            }
        }
    }
    uint8_t* const obj3 = t + 0x98;
    const uint32_t r5 = h2::vcall<uint32_t>(obj3, 0x14 / 4);
    const uint32_t rs = h2::callThis<uint32_t>(0x0042BDC0, stream, r5);
    if (reinterpret_cast<uintptr_t>(obj3) == 0) return (rs & 0xFFFFFF00u) | 1u;          // unreachable (this + 0x98 == 0)
    h2::vcall<uint32_t>(obj3, 0x48 / 4, ZWINDOWS_vf005_P(F[0]));
    uint8_t* e = static_cast<uint8_t*>(h2::vcall<void*>(obj3, 0x54 / 4, ZWINDOWS_vf005_P(F[0])));
    while (e != nullptr) {
        h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(e, 0));
        const float f = h2::vcall<float>(obj3, 0x84 / 4, ZWINDOWS_vf005_U(e));
        h2::callThis<uint32_t>(0x0042BDC0, stream, f);
        h2::vcall<uint32_t>(stream, 0x10 / 4, ZWINDOWS_vf005_U(e + 4), 0xDu);
        e = static_cast<uint8_t*>(h2::vcall<void*>(obj3, 0x54 / 4, ZWINDOWS_vf005_P(F[0])));
    }
    return 1u;
}

} // namespace h2::impl
