// ZSaveGame::Free(void*) -- 0x0042ACA0 -- free a block of the save: to the save heap object when there is one, else to the global allocator.
//
//   uint32_t __thiscall ZSaveGame_Free(ZSaveGame* this, void* p);   // RET 4; EAX = the result of the callee that was called (0x005B06D0 or 0x004029D0)
//
// heap = this->0x4;
// if (heap != 0) return heap.0x005B06D0(p - 4, *(uint32_t*)(p - 4));   // __thiscall, RET 8; the size header is read BEFORE the call
// return 0x004029D0(p);                                                  // __cdecl, one stack argument
// The original is declared void but its EAX is the last callee's result; it is returned here (callers may read it).
// Verified in the function lab (tests/lab/ZSaveGame_Free.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_Free(void* self, void* /*edx*/, void* p) {
    void* const heap = h2::rdp(self, 4);
    if (heap != nullptr) {
        const uint8_t* const header = static_cast<const uint8_t*>(p) - 4;
        const uint32_t size = h2::rd<uint32_t>(header, 0);
        return h2::callThis<uint32_t>(0x005B06D0, heap, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(header)), size);
    }
    return h2::callCdecl<uint32_t>(0x004029D0, p);
}

} // namespace h2::impl
