
// FUN_005994b0 -- 0x005994B0 -- zpathfinder3.cpp: a rate-limit / time-slice check on the record o = this+0x44 (a pointer). If o is null or o+0x10 (byte) is 0, returns early. Otherwise
// now = g_pSysInterface->vf75(0x00696628, 0x3D) (call [vtable+0x12C] on the system interface object itself, two stack arguments, the callee pops them), fire = (now - o[0]) > o[4] (unsigned),
// and when fire o[0] = now. The result mixes the caller's ECX into EAX: the original keeps `this` (its `push ecx` at entry) in a stack slot whose low byte is overwritten with `fire`, then
// EAX = ((o'->0xC with AL = 0xFF if o'->0xC < o'->8 unsigned else 0) AND ((this & 0xFFFFFF00) | fire)), o' = this+0x44 re-read.
//
//   uint32_t __thiscall FUN_005994b0(void* this);        // plain RET, no stack argument
//   EAX AT THE RET: early exits: `xor al,al` with EAX = the value of this+0x44 (0 when null, else the pointer) -> EAX = (o & 0xFFFFFF00); normal exit: the AND expression above (full 32 bits).
//
// The virtual call goes through a naked preload thunk (EAX = the vtable pointer at the call, ECX = the system interface object): a virtual callee may return without writing EAX, and `now`
// is that EAX (stored into o[0] and compared). Slot 75 = 0x12C/4 of the system interface object's own vtable (receiver = g_pSysInterface; the wide pop set of slot 75 is {0,1,2,4}, here 2:
// the original reads the stack relative to ESP after the call, so only 2 fits; both pushes are popped by this single call, rule (m) not applied; receiver class not named).
// Global: g_pSysInterface 0x006A8C64 read once (unchecked), only on the non-early path.
// Verified in the function lab (tests/lab/FUN_005994b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,sys ; mov eax,[ecx] ; push 0x3d ; push 0x696628 ; call [eax+0x12c]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_005994b0_Call75(void* /*sys*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 3Dh
        push 696628h
        call dword ptr [eax + 12Ch]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005994b0(void* self, void* /*edx*/) {
    const uint32_t thisv = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t objp = h2::rd<uint32_t>(self, 0x44);
    if (objp == 0) return 0;
    if (h2::rd<uint8_t>(h2::rdp(self, 0x44), 0x10) == 0) return objp & 0xFFFFFF00u;
    const uint32_t now = FUN_005994b0_Call75(h2::gp(0x006A8C64));
    void* const o = h2::rdp(self, 0x44);
    const uint32_t last = h2::rd<uint32_t>(o, 0);
    const uint32_t diff = now - last;
    const uint32_t fire = diff > h2::rd<uint32_t>(o, 4) ? 1u : 0u;
    if (fire != 0) h2::wr<uint32_t>(o, 0, now);
    void* const o2 = h2::rdp(self, 0x44);
    const uint32_t a = h2::rd<uint32_t>(o2, 0xC);
    const uint32_t b = h2::rd<uint32_t>(o2, 8);
    const uint32_t mask = (thisv & 0xFFFFFF00u) | fire;
    const uint32_t v = (a & 0xFFFFFF00u) | (a < b ? 0xFFu : 0u);
    return v & mask;
}

} // namespace h2::impl
