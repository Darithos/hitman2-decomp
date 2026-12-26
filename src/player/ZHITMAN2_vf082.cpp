// ZHITMAN2 vtable slot 82 -- 0x00513280 -- reset: call 0x0045C410(this), clear two fields, a no-op assertion stub, this->vf143(0), then TAIL-JUMP to 0x00528250(this->0x108C).
//
//   uint32_t __thiscall ZHITMAN2_vf082(ZHITMAN2* this);      // RET 0; EAX = the result of 0x00528250 (the tail jump's RET 0 is ours)
//
//   0x0045C410(this);                                                  // __thiscall, no stack args, result ignored
//   *(uint32_t*)(this + 0xB7D) = 0;                                    // unaligned dword store
//   eng = *(void**)(g_pSysInterface + 0x98);                           // g_pSysInterface = [0x006A8C64], read ONCE
//   0x00418C50(eng /*ECX*/, 0x0068F308, 0x0068F2CC, 0x435);            // an empty assertion stub (`ret 0xC`): three stack args pushed 0x435, 0x68F2CC, 0x68F308 (the C argument order is the reverse of the pushes)
//   vt = *(void***)this;  *(uint8_t*)(this + 0x11D3) = 0;  this->vf143(0);        // vtable +0x23C, 1 stack arg, result ignored; the vtable was read BEFORE the byte store
//   return 0x00528250(*(void**)(this + 0x108C));                       // `mov ecx,[esi+0x108C]` AFTER the virtual call (re-read), then `pop esi ; jmp 0x00528250`
//
// EAX at the RET: 0x00528250 (RET 0) ends with `mov [esi+0xC],eax` where eax is the result of its last call (0x00424330), and starts with `mov eax,[0x6A8C64]`: it writes EAX before it
// can read it, so nothing the original had in EAX when jumping (the result of vf143, which the original received with EAX = g_pSysInterface because the empty stub 0x00418C50 does not touch EAX)
// can reach the caller (tools/audit_callee_eax.py: 0x00528250 is not leaky); a plain call is exact. The result of vf143 and of the two earlier calls never reaches EAX.
// The three string/handler constants 0x0068F2CC / 0x0068F308 are addresses of .data strings (passed, never dereferenced here).
// Global read: 0x006A8C64 (pointer, once). Verified in the function lab (tests/lab/ZHITMAN2_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0045C410, self);
    h2::wr<uint32_t>(self, 0xB7D, 0u);
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    h2::callThis<uint32_t>(0x00418C50, eng, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068F308))),
                           static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068F2CC))), 0x435u);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
    h2::wr<uint8_t>(self, 0x11D3, 0u);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(vt[0x23C / 4])(self, 0u);
    return h2::callThis<uint32_t>(0x00528250, h2::rdp(self, 0x108C));
}

} // namespace h2::impl
