// FUN_00408660 -- 0x00408660 -- look up the entry for the key at 0x00681228 in the action table (0x00409150) and call 0x004086A0 twice with two pointers computed from the entry's first dword.
//
//   uint32_t __thiscall FUN_00408660(void* this);                   // plain RET, no stack argument (caller: `mov ecx,esi ; call 0x00408660`); EAX = the result of the second 0x004086A0
//
//   e   = 0x00409150(0x00681228)             // __stdcall RET 4, no ECX: returns &entry (0x006820C0 + 16*i) or 0. The original dereferences it UNCHECKED (null = crash, page 0)
//   n   = *(uint32_t*)e
//   0x004086A0(this /*ECX*/, this->4 + (n*5 + 0x19)*2)               // __thiscall RET 4
//   0x004086A0(this /*ECX*/, this->4 + (n*5 + 0x1E)*2)               // this->4 is RE-READ after the first call (the callee may change it)
//   return the second call's result
// Callee-EAX: 0x004086A0 starts with `mov eax,[esp+4]`, i.e. EAX is written in full on every path, so its result is returned as is.
// The null result of 0x00409150 (an unknown key) crashes the original on `mov edi,[eax]`; page 0 cannot be mapped in the lab, so that path is not driven and not guarded here either.
// Verified in the function lab (tests/lab/FUN_00408660.cpp: 0x00409150 and 0x004086A0 mocked; the mock of 0x004086A0 rewrites this->4 to prove the re-read). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00408660(void* self, void* /*edx*/) {
    const uint32_t e = h2::callStd<uint32_t>(0x00409150, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00681228))));
    const uint32_t n = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 0);
    const uint32_t a1 = h2::rd<uint32_t>(self, 4) + (n + n * 4u + 0x19u) * 2u;
    h2::callThis<uint32_t>(0x004086A0, self, a1);
    const uint32_t a2 = h2::rd<uint32_t>(self, 4) + (n + n * 4u + 0x1Eu) * 2u;
    return h2::callThis<uint32_t>(0x004086A0, self, a2);
}

} // namespace h2::impl
