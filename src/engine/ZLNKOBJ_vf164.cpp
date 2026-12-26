// ZLNKOBJ vtable slot 164 -- 0x0047D0C0 -- look up one byte of a table returned by a virtual call on g_pSysInterface's sub-object chain.
//
//   uint32_t __thiscall ZLNKOBJ_vf164(ZLNKOBJ* this, uint32_t a1);   // RET 4; EAX = 0xFFFFFFFF or a zero-extended byte
//
// bl = (uint8_t)a1;                                  // only the low byte of the argument is used (MOV BL,[ESP+8])
// if (bl == 0) return 0xFFFFFFFF;
// obj8 = this->0x08;
// sys  = [0x006A8C64];                               // g_pSysInterface (global POINTER, used unchecked)
// a    = sys->0x18A0;
// arg  = obj8->0x68;
// b    = a->0x18;
// r    = vcall(b, slot 40 /* [vtable+0xA0] */, arg);
// v    = *(uint8_t*)(r + bl);                        // MOV AL,[ECX+EAX*1] with ECX = BL
// return v == 0xFF ? 0xFFFFFFFF : v;                 // CMP AL,0xFF / MOVZX EAX,AL
// Callee-EAX: the virtual callee's EAX is only used as a base address; the final EAX is always written by the byte load (AL) and the MOVZX / the -1 constant,
// so no entry-EAX or callee-EAX bit survives to the result (no thunk needed). The callee is a virtual method of an unknown class (any slot-40 target).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf164.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf164(void* self, void* /*edx*/, uint32_t a1) {
    const uint8_t bl = static_cast<uint8_t>(a1);
    if (bl == 0) return 0xFFFFFFFFu;
    const void* const obj8 = h2::rdp(self, 0x08);
    const void* const sys = h2::gp(0x006A8C64);
    const void* const a = h2::rdp(sys, 0x18A0);
    const uint32_t arg = h2::rd<uint32_t>(obj8, 0x68);
    const void* const b = h2::rdp(a, 0x18);
    const uint32_t r = h2::vcall<uint32_t>(b, 0xA0 / 4, arg);
    const uint8_t v = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), bl);
    if (v == 0xFFu) return 0xFFFFFFFFu;
    return static_cast<uint32_t>(v);
}

} // namespace h2::impl
