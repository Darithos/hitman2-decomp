// ZItem constructor -- 0x004732E0 -- ZGROUP-derived base constructor, the ZItem vtable, four pointer fields cleared, four heap-allocated helper lists, three registered message ids.
//
//   ZItem* __thiscall ZItem_ctor(ZItem* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x0043EFB0, this, a1, a2, a3);                       // base constructor (RET 12, result ignored)
//   [0x00] = 0x00648D00;  [0x5C] = 0;  [0x64] = 0;  [0x60] = 0;  [0x68] = 0;
//   p = cdecl 0x004DFA10(0x2C);  [0x74] = p ? thiscall 0x005AF5A0(p, 8, 0) : 0;      // allocator (RET, caller pops); list ctor RET 8 (ends MOV EAX,ECX: full EAX); the STORED value is the ctor's result
//   p = cdecl 0x004DFA10(0x2C);  [0x78] = p ? thiscall 0x005AF5A0(p, 8, 0) : 0;
//   p = cdecl 0x004DFA10(0x1C);  [0x6C] = p ? thiscall 0x005ADE50(p, 8, 0) : 0;      // second list ctor, RET 8, also MOV EAX,ECX
//   p = cdecl 0x004DFA10(0x1C);  [0x70] = p ? thiscall 0x005ADE50(p, 8, 0) : 0;
//   engine = [0x006A8C64] -> +0x98 (the global and the field are re-read for EACH of the three calls)
//   [0x7C] = (uint16_t) engine.0x004206E0(0x00687268, 0, 0x0068727C, 0x2B2);          // thiscall, 4 stack args (RET 16); only AX is stored (WORD store)
//   [0x7E] = (uint16_t) engine.0x004206E0(0x006872F0, 0, 0x0068727C, 0x2B3);
//   [0x80] = (uint16_t) engine.0x004206E0(0x006872E4, 0, 0x0068727C, 0x2B4);
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret, no jump into the tail). Callee-EAX: no callee result reaches EAX; the list-constructor results are STORED, and both
// constructors end with `mov eax,ecx ... ret 8` (read: full EAX = this on their only path), so a plain call keeps them exact.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 3 times, used unchecked); 0x00687268 / 0x0068727C / 0x006872F0 / 0x006872E4 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZItem_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uint16_t regMsg(uint32_t name, uint32_t line) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engine, name, 0u, A(h2::gaddr(0x0068727C)), line));
}
} // namespace

uint32_t __fastcall ZItem_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00648D00u);
    h2::wr<uint32_t>(self, 0x5C, 0u);
    h2::wr<uint32_t>(self, 0x64, 0u);
    h2::wr<uint32_t>(self, 0x60, 0u);
    h2::wr<uint32_t>(self, 0x68, 0u);
    uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
    h2::wr<uint32_t>(self, 0x74, p != 0u ? h2::callThis<uint32_t>(0x005AF5A0, P(p), 8u, 0u) : 0u);
    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
    h2::wr<uint32_t>(self, 0x78, p != 0u ? h2::callThis<uint32_t>(0x005AF5A0, P(p), 8u, 0u) : 0u);
    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    h2::wr<uint32_t>(self, 0x6C, p != 0u ? h2::callThis<uint32_t>(0x005ADE50, P(p), 8u, 0u) : 0u);
    p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    h2::wr<uint32_t>(self, 0x70, p != 0u ? h2::callThis<uint32_t>(0x005ADE50, P(p), 8u, 0u) : 0u);
    h2::wr<uint16_t>(self, 0x7C, regMsg(A(h2::gaddr(0x00687268)), 0x2B2u));
    h2::wr<uint16_t>(self, 0x7E, regMsg(A(h2::gaddr(0x006872F0)), 0x2B3u));
    h2::wr<uint16_t>(self, 0x80, regMsg(A(h2::gaddr(0x006872E4)), 0x2B4u));
    return A(self);
}

} // namespace h2::impl
