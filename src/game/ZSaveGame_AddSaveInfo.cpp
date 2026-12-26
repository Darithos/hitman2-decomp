// ZSaveGame::AddSaveInfo -- 0x0042B170 -- adds `size` bytes and one entry to the per-class record of this save game's class table (this->0x20), creating the table on first use.
//
//   uint32_t __thiscall ZSaveGame_AddSaveInfo(ZSaveGame* this, ZCLASSINFO* classInfo, uint32_t size);    // RET 8; EAX = the record pointer
//
//   if (this->0x20 == 0) {                                   // dword at +0x20
//       mem = cdecl 0x004DFA10(0x1C);                        // allocator (caller pops the argument)
//       this->0x20 = mem ? thiscall 0x005ADE50(mem, 0x80, 2) : 0;     // list constructor: push 2; push 0x80 -> arguments (0x80, 2); RET 8; returns `mem`
//   }
//   t = this->0x20;                                          // RE-READ
//   rec = t.vf11(classInfo);                                 // [vtable+0x2C]: lookup, ONE stack argument (0x005AE130, RET 4)
//   if (rec == 0) {
//       t = this->0x20;                                      // re-read again
//       rec = t.vf1(classInfo) - 4;                          // [vtable+0x04]: ZWINOBJSPRITEHOLDER-style add (0x005ADEC0, RET 4) returns a pointer 4 bytes past the new record
//       rec->0x04 = 0;  rec->0x08 = 0;
//   }
//   v = rec->0x04 + size;  rec->0x08 += 1;  rec->0x04 = v;   // order: load [+4], increment [+8], store [+4]
//   return rec;
//
// EAX AT THE RET: `rec` (a full write on every path: the vf11 result when non-zero, otherwise vf1's result minus 4). Callee-EAX check: the receiver at this->0x20 is the object built by
// 0x005ADE50 (vtable 0x0063B530, read from the exe: slot 1 = 0x005ADEC0 RET 4, slot 11 = 0x005AE130 RET 4); tools/audit_callee_eax.py: neither is leaky (both write EAX on every path),
// 0x004DFA10 and 0x005ADE50 neither, so plain calls give the original's EAX (the vtable pointer that is in EAX at the vf11 call and the 0 at the vf1 call never reach the result).
// NOT reproduced: the MSVC 6 SEH frame (push -1 / push 0x0062BF6B / fs:[0] chain, restored before the ret): it only protects the allocation (its handler frees the block when the
// constructor throws) and is not observable unless an exception propagates out of 0x005ADE50.
// Null path: when the allocation fails, this->0x20 stays 0 and the original dereferences it at once (`mov eax,[ecx]` with ECX = 0): the lab drives it with a vectored handler that
// supplies the vtable for the faulting load (see the test); in the game it cannot happen (0x004DFA10 never returns null).
// Verified in the function lab (tests/lab/ZSaveGame_AddSaveInfo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSaveGame_AddSaveInfo(void* self, void* /*edx*/, uint32_t classInfo, uint32_t size) {
    if (h2::rd<uint32_t>(self, 0x20) == 0u) {
        const uint32_t mem = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        uint32_t obj = 0u;
        if (mem != 0u) obj = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(mem)), 0x80u, 2u);
        h2::wr<uint32_t>(self, 0x20, obj);
    }
    uint32_t rec = h2::vcall<uint32_t>(h2::rdp(self, 0x20), 11, classInfo);
    if (rec == 0u) {
        rec = h2::vcall<uint32_t>(h2::rdp(self, 0x20), 1, classInfo) - 4u;
        void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
        h2::wr<uint32_t>(r, 4, 0u);
        h2::wr<uint32_t>(r, 8, 0u);
    }
    void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
    const uint32_t v = h2::rd<uint32_t>(r, 4) + size;
    h2::wr<uint32_t>(r, 8, h2::rd<uint32_t>(r, 8) + 1u);
    h2::wr<uint32_t>(r, 4, v);
    return rec;
}

} // namespace h2::impl
