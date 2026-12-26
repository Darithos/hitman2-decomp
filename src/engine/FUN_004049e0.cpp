// FUN_004049e0 -- 0x004049E0 -- configreader.cpp (census r1225, no Ghidra function): virtual method (refs: vtable tables 0x0063B5B0 / 0x0063B630, slot dwords 0x0063B5B4 /
// 0x0063B634 = slot 1 of both vtables). Looks an entry up through this->vf3(key) and returns its first dword, or the address 0x00680EBC (a .data default) when none.
//
//   uint32_t __thiscall FUN_004049e0(void* this, uint32_t key);   // RET 4; reads ECX (`mov eax,[ecx]`) and [esp+4]: thiscall, one stack argument
//
//   r = this->vf3(key);                  // call [vt+0xC]; slot 3 of 0x0063B5B0 and of 0x0063B630 is 0x00404AB0 (RET 4 on every exit)
//   return r ? *(uint32_t*)r : 0x00680EBC;
//
// Callee-EAX (R1): r is tested in full and dereferenced; a virtual callee may return without writing EAX, and EAX at the call is this's vtable pointer (`mov eax,[ecx]`), so the
// call goes through a naked preload thunk (Call3). vf3 pop count: frame evidence `ret 4` right after the call reads the return address at [esp]: the callee must pop its argument
// (4 bytes); agrees with 0x00404AB0's RET 4. Size 27 (0x004049E0..0x004049FA; capstone over the exe bytes, NOP filler follows the last RET 4).
// Verified in the function lab (tests/lab/FUN_004049e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; push key ; call [eax+0xC]   (EAX = this's vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_004049e0_Call3(void* /*self*/, uint32_t /*key*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004049e0(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t r = FUN_004049e0_Call3(self, key);
    if (r != 0u) return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680EBC)));
}

} // namespace h2::impl
