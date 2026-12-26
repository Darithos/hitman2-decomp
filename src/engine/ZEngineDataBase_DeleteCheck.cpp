// ZEngineDataBase::DeleteCheck -- 0x00422230 -- free `p` unless it lies inside the block at this+0x1C47 (the engine's own arena); null is ignored.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteCheck(ZEngineDataBase* this, void* p);            // RET 4; callers can read EAX (see below)
//
// if (p == 0) return;
// base = *(uint32_t*)(this + 0x1C47)  (unaligned);
// if (p >= base && base != 0 && p < base + (*(uint32_t*)(base - 8) & 0x1FFFFFFF)) return;     // unsigned compares, inside the arena: nothing to free
// free(p) [0x004029D0, __cdecl, 1 arg].
// EAX at the ret:
//   p == 0           : EAX is never written -> the CALLER's EAX on entry (`entryEax`; the hook stub copies it into EDX);
//   p inside arena   : EAX = base (loaded and left there);
//   otherwise        : the result of the 0x004029D0 call.
// Verified in the function lab (tests/lab/ZEngineDataBase_DeleteCheck.cpp), EAX compared on all paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_DeleteCheck(void* self, uint32_t entryEax, void* p) {
    const uint32_t ptr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    if (ptr == 0) return entryEax;
    const uint32_t base = rd<uint32_t>(self, 0x1C47);
    if (!(ptr < base) && base != 0) {
        const uint32_t limit = (rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base - 8u)), 0) & 0x1FFFFFFFu) + base;
        if (ptr < limit) return base;
    }
    return h2::callCdecl<uint32_t>(0x004029D0, ptr);
}

} // namespace h2::impl
