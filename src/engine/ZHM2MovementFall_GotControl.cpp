// ZHM2MovementFall_GotControl -- 0x0052BC50 -- vtable method of ZHM2MovementFall: the movement got control. Fetch a dword through the base helper 0x00457C70 (it writes it into a local
// and returns a pointer to it) and copy it to this+0x82F, then set the flag bytes +0x828 = 1 and +0x82A = 0.
//
//   uint32_t __thiscall ZHM2MovementFall_GotControl(void* this);       // plain RET, no stack argument; EAX = the result of 0x00457C70 in full (a pointer)
//
//   uint32_t local;                                   // `push ecx` = 4 bytes of frame; 0x00457C70 writes exactly one dword through its argument
//   p = 0x00457C70(this, &local)                      // __thiscall, ONE stack argument (RET 4), reads ECX first (this->0x14 or the sysinterface's +0x38); it returns &local
//   if (this+0x82F != p) dword [this+0x82F] = dword [p]      // unaligned destination; the source is read AFTER the call
//   byte [this+0x828] = 1 ; byte [this+0x82A] = 0
//   return p
//
// EAX AT THE RET: the callee's result (nothing in between touches EAX: `lea ecx`, `cmp`, `mov edx,[eax]`). Callee-EAX rule: 0x00457C70 is `mov ecx,[ecx+0x14] ; test ecx,ecx ; jnz L ;
// mov eax,[0x6A8C64] ; mov ecx,[eax+0x38] ; L: mov eax,[esp+4] ; mov [eax],ecx ; ret 4`: EAX is written on EVERY path (= its argument), so a plain call keeps the result. (The real result is a
// stack address; the compare against this+0x82F can never be equal with the real callee, the lab mock drives the alias path too.)
// No direct caller (vtable slot only): convention from the asm (`mov esi,ecx`, nothing read from the stack, plain `ret`).
// Verified in the function lab (tests/lab/ZHM2MovementFall_GotControl.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementFall_GotControl(void* self, void* /*edx*/) {
    uint32_t local[1];
    local[0] = 0u;
    const uint32_t p = h2::callThis<uint32_t>(0x00457C70, self, &local[0]);
    void* const dst = reinterpret_cast<uint8_t*>(self) + 0x82F;
    if (reinterpret_cast<uintptr_t>(dst) != p) {
        const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
        h2::wr<uint32_t>(dst, 0, v);
    }
    h2::wr<uint8_t>(self, 0x828, 1u);
    h2::wr<uint8_t>(self, 0x82A, 0u);
    return p;
}

} // namespace h2::impl
