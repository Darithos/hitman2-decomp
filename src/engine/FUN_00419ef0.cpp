// FUN_00419ef0 -- 0x00419EF0 -- sysinterfacewintel.cpp (module guess): slot 72 of the vtable 0x0063BEC0 (the vtable the constructor at 0x004166AF stores:
// `mov dword ptr [esi],0x0063BEC0`; slot = (0x0063BFE0 - 0x0063BEC0) / 4 = 72). Draws the next 15-bit random number from the object's linear
// congruential generator and writes it to the object's own stream: seed = seed * 0x10DCD + 1 (dword [this+0x1948]); r = (seed >> 8) & 0x7FFF
// (`sar` then mask: the same bits as an unsigned shift); this->vf94(&r, 4, 1, a, b) (+0x178, slot 94 of the same vtable: target 0x00419F70, RET 0x14);
// returns r.
// Census r1225 (no Ghidra function); referenced only by the vtable slot (no direct caller).
//
//   uint32_t __thiscall FUN_00419ef0(void* this, uint32_t a, uint32_t b);   // RET 8; ECX read first
//
// EAX AT THE RET: r (0..0x7FFF, all 32 bits). vf94's result is ignored.
// vf94's pop count: 5 dwords, from its own RET 0x14 (vtable 0x0063BEC0 slot 94 = 0x00419F70) and the original's frame (after the call: `mov eax,esi ;
// pop esi ; pop ecx ; ret 8` balance only if the callee popped all five pushes).
// The 4-byte local r lives in the original's single frame dword (`push ecx`); its address goes to vf94 (frame room 4 bytes = what vf94 is told: size 4).
// Verified in the function lab (tests/lab/FUN_00419ef0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00419ef0(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint32_t seed = h2::rd<uint32_t>(self, 0x1948) * 0x10DCDu + 1u;
    h2::wr<uint32_t>(self, 0x1948, seed);
    uint32_t r = (uint32_t)((int32_t)seed >> 8) & 0x7FFFu;
    const uint32_t result = r;
    h2::vcall<uint32_t>(self, 94, &r, 4u, 1u, a, b);
    return result;
}

} // namespace h2::impl
