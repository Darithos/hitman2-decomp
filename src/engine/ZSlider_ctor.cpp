// ZSlider_ctor -- 0x004C2EF0 -- constructor of ZSlider: run the ZCONTROL base constructor, initialise the slider fields, construct the sub-object at +0xC8 and install the vtable.
//
//   uint32_t __thiscall ZSlider_ctor(ZSlider* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12; EAX = this (the original ends in MOV EAX,ESI)
//
// 0x004BEF40(this, a1, a2, a3)                    (__thiscall, RET 12: base constructor; result ignored)
// dword[+0xA4] = 0; dword[+0xA8] = 1; dword[+0xB4] = 0; dword[+0xC0] = 0; dword[+0xC4] = 0;
// 0x005ADE50(this + 0xC8, 4, 0)                   (__thiscall, RET 8; result ignored)
// byte[+0xE8] = 0; dword[+0x00] = 0x00651B48 (ZSlider vtable);
// return this;
// The memory writes keep the original order: the five field stores come BEFORE the 0x005ADE50 call (it works on the object), the byte store and the vtable store AFTER it.
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0], the try-level stores) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZSlider_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSlider_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004BEF40, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0xA4, 0u);
    h2::wr<uint32_t>(self, 0xA8, 1u);
    h2::wr<uint32_t>(self, 0xB4, 0u);
    h2::wr<uint32_t>(self, 0xC0, 0u);
    h2::wr<uint32_t>(self, 0xC4, 0u);
    h2::callThis<uint32_t>(0x005ADE50, static_cast<uint8_t*>(self) + 0xC8, 4u, 0u);
    h2::wr<uint8_t>(self, 0xE8, 0u);
    h2::wr<uint32_t>(self, 0, 0x00651B48u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
