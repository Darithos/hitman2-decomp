// ZSaveGame::Alloc(unsigned int) -- 0x0042AC70 -- allocate a block for the save: from the save heap object when there is one, else from the global allocator.
//
//   uint32_t __thiscall ZSaveGame_Alloc(ZSaveGame* this, uint32_t size);   // RET 4; EAX = the allocated block (heap path: block + 4)
//
// heap = this->0x4;
// if (heap != 0) { n = size + 4;  p = heap.0x005B07F0(n, 1) [__thiscall, RET 8];  *(uint32_t*)p = n;  return p + 4; }   // a 4-byte size header precedes the block
// return 0x004DFA10(size)                                                                                            // __cdecl, one stack argument
// Verified in the function lab (tests/lab/ZSaveGame_Alloc.cpp). HOOKED in the played set.
//
// EAX AUDIT (2026-10-11, tools/audit_callee_eax.py flagged the direct call 0x005B07F0 at 0x0042AC82, whose EAX at the call is the size argument): FALSE POSITIVE, no preload thunk needed.
// The audit treats `or eax,0xFFFFFFFF` (0x005B0833, the "not found" exit) as a read-modify-write of EAX, but OR with all ones sets every bit whatever EAX held. The other two `ret 8`
// of 0x005B07F0 (0x005B0858 after `mov eax,[edx]` at 0x005B083B, 0x005B086F after `mov eax,[esi]` at 0x005B085B) also write EAX completely, so the callee's result never depends on the
// caller's EAX and the plain callThis returns exactly what the original returns (0x004DFA10 on the other path loads EAX itself before anything else, and the audit does not flag it).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_Alloc(void* self, void* /*edx*/, uint32_t size) {
    void* const heap = h2::rdp(self, 4);
    if (heap != nullptr) {
        const uint32_t n = size + 4;
        const uint32_t p = h2::callThis<uint32_t>(0x005B07F0, heap, n, 1u);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, n);
        return p + 4;
    }
    return h2::callCdecl<uint32_t>(0x004DFA10, size);
}

} // namespace h2::impl
