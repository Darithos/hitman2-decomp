// FUN_005d6200 -- 0x005D6200 -- (scriptdll) allocate a 0x14-byte list node, initialise its payload and link it in front of the node found by 0x005D6250.
//
//   uint32_t __thiscall FUN_005d6200(void* this, uint32_t a1);   // RET 4, ECX = this
//   local = 0 (4-byte stack slot); 0x005D6250(this, &local);      // __thiscall RET 4, fills local with a node pointer L
//   n = 0x005C9380(this, 0x14);                                    // __thiscall (callee ignores ECX) RET 4, returns the new node
//   0x005D6750 as __fastcall(ECX = n+8, EDX = a1);                // register convention, RET 0, result dead (EAX is overwritten below)
//   n[0] = L; n[4] = L[4]; L[4][0] = n; L[4] = n;                  // L re-read from the stack slot before every use; L[4] re-read
//   return L;                                                      // EAX = the stack slot (mov eax,[esp+4])
//
// Verified in the function lab (tests/lab/FUN_005d6200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6200(void* self, void* /*edx*/, uint32_t a1) {
    volatile uint32_t local;
    h2::callThis<uint32_t>(0x005D6250, self, (uint32_t)(uintptr_t)&local);
    const uint32_t n = h2::callThis<uint32_t>(0x005C9380, self, 0x14u);
    typedef void(__fastcall * Fn)(void*, uint32_t);
    ((Fn)h2::resolveCall(0x005D6750))((void*)(uintptr_t)(n + 8), a1);
    void* const nd = (void*)(uintptr_t)n;
    h2::wr<uint32_t>(nd, 0, local);
    h2::wr<uint32_t>(nd, 4, h2::rd<uint32_t>((void*)(uintptr_t)local, 4));
    h2::wr<uint32_t>((void*)(uintptr_t)h2::rd<uint32_t>((void*)(uintptr_t)local, 4), 0, n);
    h2::wr<uint32_t>((void*)(uintptr_t)local, 4, n);
    return local;
}

} // namespace h2::impl
