// ZHELPER_ctor -- 0x00441A70 -- constructor: run the base constructor 0x00455100 (ZSTDOBJ_ctor) with the three stack arguments passed through, initialise the ZHELPER fields,
// set the vtable pointer (this+0x00 = 0x641A68) and finally call 0x005BBFA0 on the object stored at this+0x08 with (0x40000, 0). EAX = this.
//
//   uint32_t __thiscall ZHELPER_ctor(void* this, uint32_t a0, uint32_t a1, uint32_t a2);        // RET 12; EAX = this (ESI)
//
// callThis(0x00455100, this, a0, a1, a2);                      // result ignored (RET 12)
// [+0x44] = 0; [+0x18] = 0; [+0x34] = 0;
// [+0x00] = 0x641A68;
// [+0x28] = [+0x2C] = [+0x30] = [+0x1C] = [+0x20] = [+0x24] = 0x3F800000 (1.0f);
// ecx = [+0x08] (read AFTER the stores above, ECX is the callee's this);
// [+0x3C] = 0xE53333;  [+0x40] = 0xE5E5E5;
// callThis(0x005BBFA0, ecx, 0x40000, 0);                       // RET 8, result ignored
// return this;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: not observable unless an exception propagates.
// Callee EAX: EAX at the RET is `mov eax,esi` after the last call, so no callee result is returned.
// Verified in the function lab (tests/lab/ZHELPER_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHELPER_ctor(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00455100, self, a0, a1, a2);
    h2::wr<uint32_t>(self, 0x44, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x34, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00641A68u);
    h2::wr<uint32_t>(self, 0x28, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x2C, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x30, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x1C, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x20, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x24, 0x3F800000u);
    const void* const sub = h2::rdp(self, 0x08);
    h2::wr<uint32_t>(self, 0x3C, 0x00E53333u);
    h2::wr<uint32_t>(self, 0x40, 0x00E5E5E5u);
    h2::callThis<uint32_t>(0x005BBFA0, sub, 0x00040000u, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
