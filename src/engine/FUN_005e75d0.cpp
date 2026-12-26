// FUN_005e75d0 -- 0x005E75D0 -- scriptvm.cpp (census r1225; referenced as a slot of the table at 0x006613B4 and by the data dword 0x006613CC; no direct caller):
// look up the record of `a1` in the list object [this+0x84]; when found, ask the global factory object (0x005DF570 = `mov eax,[0x006C6EA4] ; ret`) to make an
// object for (this, a1, record+8) through its virtual slot 17; when one is made, hand it (record, this) through ITS virtual slot 18; return the made object.
//
//   uint32_t __thiscall FUN_005e75d0(void* this, uint32_t a1);   // RET 4; ECX read first (`mov edi,ecx`): thiscall
//
//   rec = 0x005E9260([this+0x84], a1);         // __thiscall, RET 4 (writes all of EAX on every path: `xor eax,eax` or 0x005E9210's computed / zero result)
//   if (!rec) return 0;                         // `xor eax,eax`
//   v = [rec+8];                                // read BEFORE the next call (kept in ESI across it)
//   f = 0x005DF570();                           // no argument, plain RET, reads no register: `mov eax,[0x006C6EA4]`
//   r = f->vf17(this, a1, v);                   // [vtbl+0x44], 3 arguments; entered with EAX = f (the preload thunk below)
//   if (r) r->vf18(rec, this);                  // [vtbl+0x48], 2 arguments; result ignored
//   return r;
//
// Pop counts (rule az / bg, frame evidence per site): after slot 17 the path r == 0 goes straight to `mov eax,esi ; pop esi ; pop edi ; pop ebp ; pop ebx ;
// ret 4`, which restores the saved registers only if slot 17 popped its 12 pushed bytes; on the path r != 0 the same epilogue follows slot 18, so slot 18
// pops its 8. Receivers: f = the global [0x006C6EA4] (class unknown: receiver unknown slot 17), r = slot 17's result (receiver unknown slot 18).
// EAX AT THE RET: r = slot 17's EAX: callee-EAX rule: the call goes through a naked preload thunk that enters slot 17 with EAX = f, as the original
// (EAX = 0x005DF570's result at the call), so a slot that returns without writing EAX hands f back in both.
// Verified in the function lab (tests/lab/FUN_005e75d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// f->vf17(a, b, c) with EAX = f at the call (the original's EAX there); RET 12 as the slot.
__declspec(naked) uint32_t __fastcall FUN_005e75d0_V17(void* /*f*/, void* /*edx*/, void* /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x44]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005e75d0(void* self, void* /*edx*/, uint32_t a1) {
    void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005E9260, h2::rdp(self, 0x84), a1)));
    if (rec == nullptr) return 0u;
    const uint32_t v = h2::rd<uint32_t>(rec, 8);
    void* const f = h2::callCdecl<void*>(0x005DF570);
    const uint32_t r = FUN_005e75d0_V17(f, nullptr, self, a1, v);
    if (r != 0u) h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 18, rec, self);
    return r;
}

} // namespace h2::impl
