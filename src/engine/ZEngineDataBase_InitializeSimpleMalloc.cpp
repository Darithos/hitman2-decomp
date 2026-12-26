// ZEngineDataBase_InitializeSimpleMalloc -- 0x00404C80 -- empty stub (a bare RET); touches nothing.
//
//   uint32_t __thiscall ZEngineDataBase_InitializeSimpleMalloc(ZGEOM* this);   // RET; EAX is never written
//
// EAX is never written: returns the CALLER's EAX on entry (`entryEax`).
// Verified in the function lab (tests/lab/ZEngineDataBase_InitializeSimpleMalloc.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_InitializeSimpleMalloc(void* /*self*/, uint32_t entryEax) {
    return entryEax;
}

} // namespace h2::impl
