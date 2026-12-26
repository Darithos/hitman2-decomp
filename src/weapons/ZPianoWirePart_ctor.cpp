// ZPianoWirePart_ctor -- 0x00504EC0 -- constructor: run the ZSTDOBJ base constructor (0x00455100), install the vtable 0x006573E8, clear the byte at +0x18 and the dword at +0x19, and fetch two
// 16-bit values from the engine object at g_pSysInterface+0x98 with 0x004206E0 (one string key each), stored at this+0x1D and this+0x1F.
//
//   ZPianoWirePart* __thiscall ZPianoWirePart_ctor(ZPianoWirePart* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this
//
// callThis(0x00455100, this, a1, a2, a3);                                    // ZSTDOBJ_ctor (RET 12; it returns this), result dead
// [0] = vtable 0x006573E8;  byte[0x18] = 0;  dword[0x19] = 0;                // the dword store is unaligned and ends right before +0x1D (the word stored below)
// eng = [g_pSysInterface 0x006A8C64] + 0x98;                                 // the global pointer is used unchecked
// word[0x1D] = (uint16_t)callThis(0x004206E0, eng, &0x0068DA28, 0, &0x0068D954, 0x24F);   // __thiscall, FOUR stack args (RET 16); only AX is stored (the global is the ADDRESS of a string)
// eng = [g_pSysInterface] + 0x98;                                            // the global AND the field are RE-READ after the first call (mov ecx,[0x6A8C64]; mov ecx,[ecx+0x98])
// word[0x1F] = (uint16_t)callThis(0x004206E0, eng, &0x0068DA10, 0, &0x0068D954, 0x250);
// return this;                                                               // `mov eax,esi`
//
// Callee-EAX: the callee result is stored only as a WORD, so its upper bits are irrelevant; the return value is `this` (ESI) on the single ret. The globals 0x0068D954 / 0x0068DA10 /
// 0x0068DA28 are passed by ADDRESS (h2::gaddr). The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZPianoWirePart_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPianoWirePart_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x006573E8u);
    wr<uint8_t>(self, 0x18, 0);
    wr<uint32_t>(self, 0x19, 0u);
    const void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x004206E0, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068DA28))), 0u,
                                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068D954))), 0x24Fu);
    wr<uint16_t>(self, 0x1D, static_cast<uint16_t>(r1));
    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004206E0, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068DA10))), 0u,
                                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068D954))), 0x250u);
    wr<uint16_t>(self, 0x1F, static_cast<uint16_t>(r2));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
