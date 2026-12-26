// ZEngineDataBase::UpdateListUserInfoEditor -- 0x0041F0E0 -- replace the user-info list object at this+0x5D1F: destroy and free the old one, allocate a new one (0x61 bytes) and construct it
// from the REFTAB argument.
//
//   void* __thiscall ZEngineDataBase::UpdateListUserInfoEditor(ZEngineDataBase* this, REFTAB* tab);      // RET 4; EAX = the new list (0 when the allocation failed)
//
//   old = *(uint32_t*)(this+0x5D1F);                          // unaligned dword
//   if (old) { callThis(0x0042A210, old);                     // destructor body of the old list (RET 0)
//              callCdecl(0x004029D0, old); }                  // free (cdecl, one argument, caller pops; result dead)
//   mem = callCdecl(0x004DFA10, 0x61);                        // allocate 0x61 bytes (cdecl)
//   r = mem ? callThis(0x0042A2A0, mem, tab) : 0;             // constructor (RET 4); the result (= mem, `mov eax,edi`) is stored
//   *(uint32_t*)(this+0x5D1F) = r;                            // also stored when null
//   return r;
//
// EAX AT THE RET: the result of the constructor 0x0042A2A0, or 0 (`xor eax,eax`) when the allocation returned null. Callee-EAX: 0x0042A2A0 ends in `mov eax,edi; ret 4` (its result is also
// stored, so a leaked EAX would be visible in memory too); 0x004029D0's result (a call with a leaky tail, audit_callee_eax) is dead: EAX is overwritten by the allocator result before use.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its try-level stores are not reproduced (not observable). No globals are touched by this function itself (0x004029D0 /
// 0x004DFA10 read 0x006A8C58 inside). Verified in the function lab (tests/lab/ZEngineDataBase_UpdateListUserInfoEditor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_UpdateListUserInfoEditor(void* self, void* /*edx*/, void* tab) {
    const uint32_t old = rd<uint32_t>(self, 0x5D1F);
    if (old) {
        h2::callThis<uint32_t>(0x0042A210, P(old));
        h2::callCdecl<uint32_t>(0x004029D0, old);
    }
    const uint32_t mem = h2::callCdecl<uint32_t>(0x004DFA10, 0x61u);
    uint32_t r = 0u;
    if (mem) r = h2::callThis<uint32_t>(0x0042A2A0, P(mem), A(tab));
    wr<uint32_t>(self, 0x5D1F, r);
    return r;
}

} // namespace h2::impl
