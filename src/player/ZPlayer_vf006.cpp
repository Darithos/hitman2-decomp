// ZPlayer vtable slot 6 -- 0x0045BC30 -- load the player's saved state from a stream object (the counterpart of a save routine).
//
//   uint32_t __thiscall ZPlayer_vf006(ZPlayer* this, ZStream* stream);     // RET 4
//
// r = 0x00480830(this /*ECX*/, stream);                    // __thiscall, 1 stack arg; the base-class loader (always ends with `mov al,1`, upper EAX = the stream pointer)
// if (AL(r) == 0) return r;                                // early RET 4: EAX is the callee's full EAX
// then ~30 stream reads in a fixed order: 0x0042BDE0(stream, this+off) [4 bytes], 0x0042BE20 [1 byte], 0x0042BEA0 [12 bytes], 0x0042BEE0 [36 bytes];
// this+0x585 = 0x420C0000, this+0x589 = 0x42C80000, this+0x58D = 0x420C0000;
// this.vf380();                                            // vtable +0x5F0, no arguments (result ignored, EAX is overwritten later)
// count = [this+0x9B5]; for (i = 1; i <= count; ++i)       // count re-read after every call; unsigned compare, count == 0 skips the loop
//     if (obj = [this+0x9BD + 4*(i-1)]) obj.vf14(stream);  // vtable +0x38, 1 stack arg (result ignored)
// 0x0042BDE0(stream, this+0x9B1);
// [this+0x43B] = 1;
// sys = [0x006A8C64];                                      // g_pSysInterface (global POINTER, used unchecked)
// p = sys + 0x38; eax = p; if (this+0xAD6 != p) { eax = [p]; [this+0xAD6] = eax; }
// return (eax & 0xFFFFFF00) | 1;                           // `mov al,1`: bits 8..31 of EAX are &sys->0x38 or the value stored there
//
// EAX at the final RET: the upper 24 bits come from the last `lea eax,[edx+0x38]` / `mov eax,[eax]` (a callee result is overwritten on every path); the early
// path returns the result of 0x00480830 (which always writes the whole EAX: `...; mov al,1` after 0x0042BDE0 returned its ECX).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZPlayer_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x00480830, self, stream);
    if ((r & 0xFFu) == 0) return r;
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0x43C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0x440);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0x578);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0x591);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0x5A1);
    h2::callThis<uint32_t>(0x0042BEE0, stream, s + 0xA39);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0xA5D);
    h2::callThis<uint32_t>(0x0042BEE0, stream, s + 0xA69);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0xA8D);
    h2::callThis<uint32_t>(0x0042BEE0, stream, s + 0xA99);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0xABD);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0xAC9);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0xAD5);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xAD6);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xADA);
    h2::callThis<uint32_t>(0x0042BEE0, stream, s + 0xADE);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0xB02);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0xB0E);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0xB0F);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0xB10);
    h2::callThis<uint32_t>(0x0042BE20, stream, s + 0xB11);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xB22);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xB26);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xB2A);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xB2E);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0xB12);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0xB1E);
    h2::wr<uint32_t>(self, 0x585, 0x420C0000u);
    h2::wr<uint32_t>(self, 0x589, 0x42C80000u);
    h2::wr<uint32_t>(self, 0x58D, 0x420C0000u);
    h2::vcall<uint32_t>(self, 0x5F0 / 4);
    uint32_t i = 1;
    if (h2::rd<uint32_t>(self, 0x9B5) >= i) {
        uint32_t off = 0x9BD;
        do {
            void* const obj = h2::rdp(self, off);
            if (obj) h2::vcall<uint32_t>(obj, 0x38 / 4, stream);
            ++i;
            off += 4;
        } while (i <= h2::rd<uint32_t>(self, 0x9B5));
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0x9B1);
    h2::wr<uint8_t>(self, 0x43B, 1);
    const uint32_t sys = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gp(0x006A8C64)));
    uint32_t eax = sys + 0x38;
    const uint32_t ebx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s + 0xAD6));
    if (ebx != eax) {
        eax = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 0);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ebx)), 0, eax);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
