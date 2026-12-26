// Create -- 0x0042C130 -- factory: allocate a 12-byte object, run the 3-dword base constructor 0x005ADD00 on it, then store the vtable pointer 0x0063B280.
//
//   void* __cdecl Create(void);      // no arguments, ECX/EDX at entry are not read; plain RET; EAX = the new object, or 0 when the allocation returned 0
//
// p = 0x004DFA10(12)                 (__cdecl, one stack argument popped by the caller; the allocator wrapper, it always writes all of EAX itself)
// if (p == 0) return 0               (`xor eax,eax; ret`: all of EAX is 0)
// 0x005ADD00(p)                      (__thiscall, no stack arguments, plain RET; writes the vtable pointer 0x0065EF70 at +0 and zero at +4 and +8; result ignored)
// *(uint32_t*)p = 0x0063B280         (the final vtable pointer, stored AFTER the base constructor)
// return p                           (`mov eax,esi`)
// Neither callee result reaches EAX except through the null test (0x004DFA10's EAX is only compared with 0).
// Verified in the function lab (tests/lab/Create.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall Create(void* /*ecx*/, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 12u);
    if (p == 0) return 0u;
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(p));
    h2::callThis<uint32_t>(0x005ADD00, obj);
    wr<uint32_t>(obj, 0, 0x0063B280u);
    return p;
}

} // namespace h2::impl
