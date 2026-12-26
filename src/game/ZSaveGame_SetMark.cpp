// ZSaveGame::SetMark -- 0x0047E340 -- does nothing (a bare `ret 4`); the stack argument is popped but never read.
//
//   uint32_t __thiscall ZSaveGame_SetMark(ZSaveGame* this, uint32_t /*unused, popped by RET 4*/);   // RET 4 (named GetDefaultDLCFiles(ZGEOM*, STRREFTAB*) in the decompile)
//
// EAX at the RET: NEVER WRITTEN, so it is the CALLER's EAX on entry: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and is returned unchanged.
// Verified in the function lab (tests/lab/ZSaveGame_SetMark.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSaveGame_SetMark(void* /*self*/, uint32_t entryEax, uint32_t /*unused*/) {
    return entryEax;
}

} // namespace h2::impl
