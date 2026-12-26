// ZGeomBuffer_GeomPtrToRef -- 0x004283E0 -- convert a geom pointer to a geom reference: null stays null, otherwise convert the geom's +8 member through 0x00428370.
//
//   uint32_t __thiscall ZGeomBuffer_GeomPtrToRef(void* this, void* geom);       // RET 4 (the tail jump's target pops the argument)
//
//   if (geom == 0) return 0;                                // EAX = geom = 0
//   [esp+4] = [geom + 8];  jmp 0x00428370;                  // tail call, ECX = this unchanged: return 0x00428370(this, [geom+8])
//
// 0x00428370 is __thiscall with one stack argument (RET 4) and writes ALL of EAX on every path (`xor eax,eax` / `mov eax,ebx` before each RET), so its result is simply the function's EAX and no
// preload is needed. The direct `jmp 0x00428370` is a tail call: implemented as `return callThis(...)`.
// Only caller 0x00424313 (`call` from the 0x00424300 wrapper area).
// Verified in the function lab (tests/lab/ZGeomBuffer_GeomPtrToRef.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomBuffer_GeomPtrToRef(void* self, void* /*edx*/, uint32_t geom) {
    if (geom == 0u) return 0u;
    const uint32_t member = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(geom)), 0x8);
    return h2::callThis<uint32_t>(0x00428370, self, member);
}

} // namespace h2::impl
