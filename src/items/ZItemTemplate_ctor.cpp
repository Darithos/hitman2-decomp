// ZItemTemplate constructor -- 0x004729F0 -- base constructor, vtable, five zeroed fields, a 0x1C-byte list sub-object, two registered message ids.
//
//   ZItemTemplate* __thiscall ZItemTemplate_ctor(ZItemTemplate* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x0043EFB0, this, a1, a2, a3);                    // base constructor (RET 12, result ignored)
//   [0x00] = 0x00648A00;  [0x5C] = [0x60] = [0x64] = [0x68] = [0x6C] = 0;      // all BEFORE the allocation
//   p = cdecl 0x004DFA10(0x1C);  p = p ? thiscall 0x005ADE50(p, 0x10, 1) : 0;   // list sub-object (RET 8): args (0x10, 1); its result (= its ECX) is what is stored
//   [0x70] = p;
//   engine = [g_pSysInterface 0x006A8C64] -> +0x98 (the global and the field are read afresh for each call);
//   [0x74] = (uint16_t) engine.thiscall 0x004206E0(0x00687268, 0, 0x0068727C, 0x160);       // RET 16, only AX stored (a WORD store)
//   [0x76] = (uint16_t) engine.thiscall 0x004206E0(0x00687254, 0, 0x0068727C, 0x161);
//   [0x78] = 0;  return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee-EAX: no callee result reaches EAX; 0x005ADE50 always ends with EAX = ECX.
// Globals: 0x006A8C64 (pointer, read twice, used unchecked); 0x00687268 / 0x00687254 / 0x0068727C are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZItemTemplate_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t G(uintptr_t addr) { return A(h2::gaddr(addr)); }
inline uint16_t getSetting(uint32_t nameAddr, uint32_t a4) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engine, G(nameAddr), 0u, G(0x0068727C), a4));
}
} // namespace

uint32_t __fastcall ZItemTemplate_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00648A00u);
    h2::wr<uint32_t>(self, 0x5C, 0u);
    h2::wr<uint32_t>(self, 0x60, 0u);
    h2::wr<uint32_t>(self, 0x64, 0u);
    h2::wr<uint32_t>(self, 0x68, 0u);
    h2::wr<uint32_t>(self, 0x6C, 0u);
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) {
        p = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x10u, 1u);
    }
    h2::wr<uint32_t>(self, 0x70, p);
    h2::wr<uint16_t>(self, 0x74, getSetting(0x00687268, 0x160u));
    h2::wr<uint16_t>(self, 0x76, getSetting(0x00687254, 0x161u));
    h2::wr<uint32_t>(self, 0x78, 0u);
    return A(self);
}

} // namespace h2::impl
