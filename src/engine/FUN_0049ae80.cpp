// FUN_0049ae80 -- 0x0049AE80 -- eventsbase.cpp: toggle the option byte this+0x7B, hand the new value to every entry of the engine's object list that matches a flag test (0x005BC450, RET 4,
// thiscall on the entry) and mirror the byte into the engine object at +0xB99.
//
//   uint32_t __thiscall FUN_0049ae80(void* this);      // plain RET, no stack argument; EAX = [g_pSysInterface] (the last `mov eax,[g]` before the mirror store), on every path
//
//   byte[this+0x7B] = (byte[this+0x7B] == 0);                 // `test cl,cl ; setz al`
//   list = [[[g_pSysInterface]+0x98]+0xAD8];  it = [list+8];            // local at the leading `push ecx`
//   while (it != 0) {                                                  // `test ecx,ecx ; jz`, the loop test sits at the bottom
//       w = [it+0x54];  if (([w ? [[w+0xC]+0x23] : 0x00200002]) & 0x00800000) 0x005BC450(it, zero-extended byte[this+0x7B]);
//       [[[g]+0x98]+0xAD8]->vf21(&it);                                  // call [eax+0x54], 1 stack arg (the local); list re-read through the global every time
//   }
//   byte[[[g]+0x98]+0xB99] = byte[this+0x7B];   return [g];
//
// Receiver of slot 21: the list object at engine+0xAD8 (class unidentified, result ignored): `receiver unknown slot 21`, one stack argument popped by the callee. 0x005BC450 RET 4. The original
// has a 4-byte filler `lea esp,[esp]` in front of the loop (0x0049AEAC): pad 0049AEAC(4 bytes, skipped). The global is read for every use, as in the original.
// Verified in the function lab (tests/lab/FUN_0049ae80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049ae80(void* self, void* /*edx*/) {
    const uint8_t f0 = h2::rd<uint8_t>(self, 0x7B);
    h2::wr<uint8_t>(self, 0x7B, (f0 == 0) ? 1 : 0);
    const void* const list0 = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    uint32_t it = h2::rd<uint32_t>(list0, 8);
    while (it != 0) {
        const void* const e = reinterpret_cast<const void*>(static_cast<uintptr_t>(it));
        const void* const w = h2::rdp(e, 0x54);
        const uint32_t flags = (w != nullptr) ? h2::rd<uint32_t>(h2::rdp(w, 0x0C), 0x23) : 0x00200002u;
        if ((flags & 0x00800000u) != 0u) h2::callThis<uint32_t>(0x005BC450, e, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x7B)));
        const void* const list = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
        h2::vcall<uint32_t>(list, 21, reinterpret_cast<uint32_t>(&it));
    }
    const void* const sys = h2::gp(0x006A8C64);
    const uint8_t v = h2::rd<uint8_t>(self, 0x7B);
    h2::wr<uint8_t>(h2::rdp(sys, 0x98), 0xB99, v);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys));
}

} // namespace h2::impl
