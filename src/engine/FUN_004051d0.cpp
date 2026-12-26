// FUN_004051d0 -- 0x004051D0 -- configreader.cpp (module guess): a virtual method (the dwords 0x0063B60C / 0x0063B68C of the tables 0x0063B5B0 / 0x0063B630;
// no direct caller): pass one argument on to the member object at this+0xC8 (its slot 28, `call [vt+0x70]`), the member object at this+0xAC (its slot 30,
// `call [vt+0x78]`) and the system interface g_pSysInterface (0x006A8C64, its slot 22, `call [vt+0x58]`), in that order; return the last call's result.
//
//   uint32_t __thiscall FUN_004051d0(void* this, uint32_t a);    // RET 4; ECX read first (`mov esi,ecx`)
//
//   (this+0xC8)->vf28(a);  (this+0xAC)->vf30(a);  return g_pSysInterface->vf22(a);     // each vtable read just before its call; the global read after the 2nd call
//
// EAX: the result of g_pSysInterface->vf22 (callee-EAX rule: the slot is entered with EAX = the interface's vtable pointer, `mov eax,[ecx]`, as in the original,
// through a naked thunk that `jmp`s to the slot at the original's stack depth).
// Pop counts (receiver unknown slot 28 / slot 30 / slot 22: the member objects' classes and the interface's class are not identified here): 1 dword each. Frame
// evidence: one `push edi` before each call, no `add esp`, and the epilogue `pop edi ; pop esi ; ret 4` after the third call needs exactly 3 dwords popped by the
// three calls together; that sum does not split per site by itself (rule (bg)): the per-site count of 1 is the uniform one-push shape, not proven.
// Verified in the function lab (tests/lab/FUN_004051d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// sys->vf22(a) entered with EAX = sys's vtable pointer: `mov eax,[ecx] ; jmp [eax+0x58]` (the slot pops a).
__declspec(naked) uint32_t __fastcall FUN_004051d0_Vf22(void* /*sys*/, void* /*edx*/, uint32_t /*a*/) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x58]
    }
}
} // namespace

uint32_t __fastcall FUN_004051d0(void* self, void* /*edx*/, uint32_t a) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(s + 0xC8, 28, a);
    h2::vcall<uint32_t>(s + 0xAC, 30, a);
    void* const sys = h2::gp(0x006A8C64);
    return FUN_004051d0_Vf22(sys, nullptr, a);
}

} // namespace h2::impl
