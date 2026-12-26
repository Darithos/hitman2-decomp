// ZSNDOBJ vtable slot 111 -- 0x004549D0 -- copy-from: run the base copy (0x0043C870), and when the source object `a1` has the property 0x00200012 copy its flag byte (+0x20) and, if the sound
// system exists and this object has a sound handle (+0x18), copy a1's sound state through 0x00454300 (a TAIL call).
//
//   uint32_t __thiscall ZSNDOBJ_vf111(ZSNDOBJ* this, ZSNDOBJ* a1);        // RET 4; EAX: see below
//
// thiscall 0x0043C870(this, a1);                                   // the ZGEOM vf111 thunk (RET 4), result ignored (EAX is reloaded from [a1] next)
// r = a1->vf115(0x00200012);        [EAX = a1's vtable pointer]    // [vt]+0x1CC, __thiscall, ONE stack argument (RET 4; 0x0043E880 in all 114 vtables), only AL is tested
// if ((uint8_t)r == 0) return r;                                   // exit 1: EAX = the full result of vf115
// *(uint8_t*)(this + 0x20) = *(uint8_t*)(a1 + 0x20);               // mov cl,[edi+0x20]; mov [esi+0x20],cl: a BYTE copy
// s = *(uint32_t*)([0x006A8C64] + 0x189C);                         // g_pSysInterface (global POINTER, unchecked); s is the last value written to EAX before exits 2 and 3
// if (s == 0) return 0;                                            // exit 2: EAX = 0
// t = *(uint32_t*)(this + 0x18);
// if (t == 0) return s;                                            // exit 3: EAX = s (a non-zero dword: the original never overwrites it)
// return thiscall 0x00454300(t, *(uint32_t*)(a1 + 0x18));          // TAIL JUMP: `mov [esp+4],eax; jmp 0x454300` with ECX = t, RET 4, the callee's EAX is ours
// EAX AT THE RET: exit 1 = the vf115 result, exit 2 = 0, exit 3 = the dword read from sysif+0x189C, tail = the EAX of 0x00454300 (its first instruction `mov eax,[esp+4]` overwrites EAX: not
// leaky, a plain call is exact; it ends with `mov eax,[eax+0x34]`). The vf115 call (receiver `a1`, any class; the single target 0x0043E880 exists in every vtable that has the slot) goes through a
// naked preload thunk with EAX = a1's vtable pointer like the original. 0x00454300 does not touch the stack arguments of its caller beyond its own (RET 4).
// Global read: 0x006A8C64 (pointer). Unchecked by the lab: the real callees (mocked).
// Verified in the function lab (tests/lab/ZSNDOBJ_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSNDOBJ_vf111_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZSNDOBJ_vf111(void* self, void* /*edx*/, void* a1) {
    h2::callThis<uint32_t>(0x0043C870, self, a1);
    const uint32_t vt = h2::rd<uint32_t>(a1, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x1CC);
    const uint32_t r = ZSNDOBJ_vf111_CallEax1(static_cast<uintptr_t>(fn), ptrBits(a1), vt, 0x00200012u);
    if ((r & 0xFFu) == 0u) return r;
    h2::wr<uint8_t>(self, 0x20, h2::rd<uint8_t>(a1, 0x20));
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t s = h2::rd<uint32_t>(sys, 0x189C);
    if (s == 0u) return 0u;
    const uint32_t t = h2::rd<uint32_t>(self, 0x18);
    if (t == 0u) return s;
    return h2::callThis<uint32_t>(0x00454300, reinterpret_cast<const void*>(static_cast<uintptr_t>(t)), h2::rd<uint32_t>(a1, 0x18));
}

} // namespace h2::impl
