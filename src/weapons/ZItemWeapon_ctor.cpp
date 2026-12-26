// ZItemWeapon -- constructor 0x004759D0 -- run the ZItem base constructor, install the ZItemWeapon vtable, clear the weapon state fields, look up five 16-bit ids by name through the engine
// object, and allocate the 0x1C-byte list object that goes into this+0xBB.
//
//   ZItemWeapon* __thiscall ZItemWeapon_ctor(ZItemWeapon* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 0xC; EAX = this on every path (`mov eax,esi`)
//   (MSVC SEH frame `push -1; push 0x62DD93; fs:[0]`: not observable, not reproduced)
//
// 0x004732E0(ECX = this, a1, a2, a3);                                       (the base constructor, RET 12; result ignored: EAX is rewritten by the `lea eax,[esi+0xA2]` below)
// [this+0xA2] = 0;  [this+0] = 0x00649388 (vtable);  [this+0x96] = 0;
// byte [this+0xF1],[0xF2],[0xEF],[0xF0],[0xF3],[0xED] = 0;  [this+0x9A] = 0;  [this+0x9E] = 0;  [this+0x86] = [0x8A] = [0x8E] = 0;  [this+0x82] = 0;
// `cmp (this+0xA2), &a3slot ; jz ; mov [this+0xA2],0`                       (the inlined copy of a stack object: the address of the caller-pushed argument slot is never this+0xA2, so the store always runs,
//                                                                           and it only repeats the zero stored first: a redundant store, done here as well)
// byte [this+0xA6] = 0;  byte [this+0xF4] = 0;  dwords [this+0xAB],[0xAF],[0xB3],[0xCF],[0xD3],[0xD7],[0xB7],[0xBF],[0xC3],[0xDB],[0xDF] = 0;        (unaligned dword stores, in this order)
// EO = [[0x006A8C64]+0x98]  (RE-READ before every one of the five lookups)
// word [this+0xE3] = (uint16)0x004206E0(EO, 0x0068559C, 0, 0x0068727C, 0x80E);   (__thiscall RET 16: args name, 0, file, line; ONLY AX is stored)
// word [this+0xE9] = (uint16)0x004206E0(EO, 0x006874F8, 0, 0x0068727C, 0x80F);
// word [this+0xEB] = (uint16)0x004206E0(EO, 0x006874EC, 0, 0x0068727C, 0x810);
// word [this+0xE5] = (uint16)0x004206E0(EO, 0x006874E0, 0, 0x0068727C, 0x811);
// word [this+0xE7] = (uint16)0x004206E0(EO, 0x006874D4, 0, 0x0068727C, 0x812);
// p = 0x004DFA10(0x1C);                                                     (__cdecl, `add esp,4`: the allocator; result p)
// [this+0xBB] = p ? 0x005ADE50(ECX = p, 8, 0) : 0;                          (__thiscall RET 8, the list constructor; its EAX (= p) is stored)
// return this;
//
// EAX AT THE RET: `this` (full write). The five lookup results: 0x004206E0 has ONE `ret` and ends in `mov ax,si` / `mov ax,bx`, so AX (the only part stored) is always defined by the callee; the
// upper 16 bits of its EAX are never used here, so no EAX preload is needed. The allocator and 0x005ADE50 results are stored in full / tested in full; both write all of EAX (the list
// constructor starts with `mov eax,ecx`).
// Address-of: the string / file pointers 0x0068559C, 0x0068727C, 0x006874D4..0x006874F8 are passed as immediate addresses (h2::gaddr), exactly like the original's `push imm`.
// Unchecked by the lab: the real callees (all mocked), the SEH unwind, the (impossible) case this+0xA2 == &a3slot.
// Verified in the function lab (tests/lab/ZItemWeapon_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptrOf(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
void* engineObj() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZItemWeapon_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004732E0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0xA2, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00649388u);
    h2::wr<uint32_t>(self, 0x96, 0u);
    h2::wr<uint8_t>(self, 0xF1, 0);
    h2::wr<uint8_t>(self, 0xF2, 0);
    h2::wr<uint8_t>(self, 0xEF, 0);
    h2::wr<uint8_t>(self, 0xF0, 0);
    h2::wr<uint8_t>(self, 0xF3, 0);
    h2::wr<uint8_t>(self, 0xED, 0);
    h2::wr<uint32_t>(self, 0x9A, 0u);
    h2::wr<uint32_t>(self, 0x9E, 0u);
    h2::wr<uint32_t>(self, 0x86, 0u);
    h2::wr<uint32_t>(self, 0x8A, 0u);
    h2::wr<uint32_t>(self, 0x8E, 0u);
    h2::wr<uint32_t>(self, 0x82, 0u);
    h2::wr<uint32_t>(self, 0xA2, 0u);                    // the `cmp ... jz` guarded store (always executed)
    h2::wr<uint8_t>(self, 0xA6, 0);
    h2::wr<uint8_t>(self, 0xF4, 0);
    h2::wr<uint32_t>(self, 0xAB, 0u);
    h2::wr<uint32_t>(self, 0xAF, 0u);
    h2::wr<uint32_t>(self, 0xB3, 0u);
    h2::wr<uint32_t>(self, 0xCF, 0u);
    h2::wr<uint32_t>(self, 0xD3, 0u);
    h2::wr<uint32_t>(self, 0xD7, 0u);
    h2::wr<uint32_t>(self, 0xB7, 0u);
    h2::wr<uint32_t>(self, 0xBF, 0u);
    h2::wr<uint32_t>(self, 0xC3, 0u);
    h2::wr<uint32_t>(self, 0xDB, 0u);
    h2::wr<uint32_t>(self, 0xDF, 0u);
    const uint32_t file = bitsOf(h2::gaddr(0x0068727C));
    h2::wr<uint16_t>(self, 0xE3, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineObj(), bitsOf(h2::gaddr(0x0068559C)), 0u, file, 0x80Eu)));
    h2::wr<uint16_t>(self, 0xE9, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineObj(), bitsOf(h2::gaddr(0x006874F8)), 0u, file, 0x80Fu)));
    h2::wr<uint16_t>(self, 0xEB, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineObj(), bitsOf(h2::gaddr(0x006874EC)), 0u, file, 0x810u)));
    h2::wr<uint16_t>(self, 0xE5, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineObj(), bitsOf(h2::gaddr(0x006874E0)), 0u, file, 0x811u)));
    h2::wr<uint16_t>(self, 0xE7, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineObj(), bitsOf(h2::gaddr(0x006874D4)), 0u, file, 0x812u)));
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p != 0u) h2::wr<uint32_t>(self, 0xBB, h2::callThis<uint32_t>(0x005ADE50, ptrOf(p), 8u, 0u));
    else         h2::wr<uint32_t>(self, 0xBB, 0u);
    return bitsOf(self);
}

} // namespace h2::impl
