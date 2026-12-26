// ZVehicle -- constructor 0x00595090 -- run the base constructor, construct three embedded sub-objects, install the ZVehicle vtable, clear the vehicle state, look up nine 16-bit ids by name through the
// engine object and store the constants.
//
//   ZVehicle* __thiscall ZVehicle_ctor(ZVehicle* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 0xC; EAX = this on every path (`mov eax,esi`)
//   (MSVC SEH frame `push -1; push 0x637DB2; fs:[0]` with state bytes 0..3 written between the calls: not observable, not reproduced)
//
// 0x00591E50(ECX = this, a1, a2, a3);                                        (the base constructor, RET 12; result ignored)
// 0x00591C40(ECX = this+0x2EE, 8, 0x40400000);  0x00591C40(ECX = this+0x302, 8, 0x40400000);  0x00591C40(ECX = this+0x316, 4, 0x40400000);     (__thiscall RET 8: first argument 8 / 8 / 4, second the float 3.0f's bits)
// [this] = 0x0065E338 (vtable);  [this+0x1A3] = 0   (dword, unaligned);
// word [this+0x24A] = (uint16)0x004206E0(EO, 0x00696520, 0, 0x00696530, 0x1B)       EO = [[0x006A8C64]+0x98] RE-READ before every lookup; ONLY AX is stored (0x004206E0 ends in `mov ax,..`, one `ret`)
// word [this+0x24E] = ...(0x00696510, 0, 0x00696530, 0x1C);   word [this+0x24C] = ...(0x00687EE0, 0, 0x00696530, 0x1D);   word [this+0x250] = ...(0x0068619C, 0, 0x00696530, 0x1E);
// word [this+0x252] = ...(0x00696500, 0, 0x00696530, 0x1F);   word [this+0x254] = ...(0x006964EC, 0, 0x00696530, 0x20);   word [this+0x256] = ...(0x006964D4, 0, 0x00696530, 0x21);
// word [this+0x258] = ...(0x006964C0, 0, 0x00696530, 0x22);
// byte [this+0x1A7] = 1;  [this+0x1C0] = 0;  [this+0x1F4] = 0x40600000 (3.5f);
// ax = 0x004206E0(EO, 0x006964B0, 0, 0x00696530, 0x2B)                       (the result stays in AX across the stores below)
// [this+0x240] = [this+0x244] = [this+0x25A] = [this+0x25E] = [this+0x262] = [this+0x266] = [this+0x26A] = 0 (dwords);  word [this+0x248] = ax;  [this+0x32A] = 0x7E967699;
// return this;
//
// EAX AT THE RET: `this` (mov eax,esi; a full write). The lookups' EAX is never used beyond its low word; 0x004206E0 defines AX on every path (single `ret`, preceded by `mov ax,si` / `mov ax,bx`),
// so no EAX preload is needed. Address-of: 0x00696530 (file name, x9), the nine name strings and the file are passed as immediate addresses (h2::gaddr) like the original's `push imm`.
// The order of the stores relative to the calls is the original's (the lab mocks write into `this` between the calls).
// Unchecked by the lab: the real callees (mocked), the SEH unwind.
// Verified in the function lab (tests/lab/ZVehicle_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* engineObj() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
uint16_t lookup(uint32_t nameAddr, uint32_t line) {
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineObj(), bitsOf(h2::gaddr(nameAddr)), 0u, bitsOf(h2::gaddr(0x00696530)), line));
}
} // namespace

uint32_t __fastcall ZVehicle_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00591E50, self, a1, a2, a3);
    h2::callThis<uint32_t>(0x00591C40, t + 0x2EE, 8u, 0x40400000u);
    h2::callThis<uint32_t>(0x00591C40, t + 0x302, 8u, 0x40400000u);
    h2::callThis<uint32_t>(0x00591C40, t + 0x316, 4u, 0x40400000u);
    h2::wr<uint32_t>(self, 0x00, 0x0065E338u);
    h2::wr<uint32_t>(self, 0x1A3, 0u);
    h2::wr<uint16_t>(self, 0x24A, lookup(0x00696520, 0x1Bu));
    h2::wr<uint16_t>(self, 0x24E, lookup(0x00696510, 0x1Cu));
    h2::wr<uint16_t>(self, 0x24C, lookup(0x00687EE0, 0x1Du));
    h2::wr<uint16_t>(self, 0x250, lookup(0x0068619C, 0x1Eu));
    h2::wr<uint16_t>(self, 0x252, lookup(0x00696500, 0x1Fu));
    h2::wr<uint16_t>(self, 0x254, lookup(0x006964EC, 0x20u));
    h2::wr<uint16_t>(self, 0x256, lookup(0x006964D4, 0x21u));
    h2::wr<uint16_t>(self, 0x258, lookup(0x006964C0, 0x22u));
    h2::wr<uint8_t>(self, 0x1A7, 1);
    h2::wr<uint32_t>(self, 0x1C0, 0u);
    h2::wr<uint32_t>(self, 0x1F4, 0x40600000u);
    const uint16_t ax = lookup(0x006964B0, 0x2Bu);
    h2::wr<uint32_t>(self, 0x240, 0u);
    h2::wr<uint32_t>(self, 0x244, 0u);
    h2::wr<uint32_t>(self, 0x25A, 0u);
    h2::wr<uint32_t>(self, 0x25E, 0u);
    h2::wr<uint32_t>(self, 0x262, 0u);
    h2::wr<uint32_t>(self, 0x266, 0u);
    h2::wr<uint32_t>(self, 0x26A, 0u);
    h2::wr<uint16_t>(self, 0x248, ax);
    h2::wr<uint32_t>(self, 0x32A, 0x7E967699u);
    return bitsOf(self);
}

} // namespace h2::impl
