// ZItemContainer constructor -- 0x00478D00 -- derived-from-ZItem constructor: base constructor, a byte flag, vtable, a 0x1C-byte list sub-object and one registered message id.
//
//   ZItemContainer* __thiscall ZItemContainer_ctor(ZItemContainer* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x004732E0, this, a1, a2, a3);                    // ZItem_ctor (RET 12, result ignored)
//   byte [0x8C] = 0;  [0x00] = 0x0064A348;                     // (the byte store comes before the vtable store)
//   p = cdecl 0x004DFA10(0x1C);  p = p ? thiscall 0x005ADE50(p, 8, 0) : 0;      // list sub-object (RET 8): args (8, 0); its result (= its ECX) is what is stored
//   [0x88] = p;
//   engine = [g_pSysInterface 0x006A8C64] -> +0x98  (read AFTER the store above);
//   [0x86] = (uint16_t) engine.thiscall 0x004206E0(0x00687308, 0, 0x0068727C, 0xD8F);       // RET 16, only AX stored (a WORD store)
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee-EAX: no callee result reaches EAX; 0x005ADE50 always ends with EAX = ECX.
// Globals: 0x006A8C64 (pointer, read once, used unchecked); 0x00687308 / 0x0068727C are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZItemContainer_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemContainer_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004732E0, self, a1, a2, a3);
    h2::wr<uint8_t>(self, 0x8C, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0064A348u);
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) {
        p = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8u, 0u);
    }
    h2::wr<uint32_t>(self, 0x88, p);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, engine, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00687308))), 0u,
                                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068727C))), 0xD8Fu);
    h2::wr<uint16_t>(self, 0x86, static_cast<uint16_t>(r));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
