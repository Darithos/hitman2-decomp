// FUN_00447b00 -- 0x00447B00 -- constructor wrapper of a freshly allocated object: run the real constructor 0x00447660 unless the allocation result is null.
//
//   uint32_t __thiscall FUN_00447b00(void* this);        // plain RET, no stack argument; EAX = this (the constructor's result) or 0 when this == null
//
//   if (this != 0) return callThis(0x00447660, this);   // `xor eax,eax ; cmp ecx,eax ; jz skip ; call 0x447660` (thiscall, no stack args, ECX unchanged)
//   return 0;                                            // EAX = 0 from the `xor eax,eax`
// The MSVC 6 exception frame of the original (push -1 / handler 0x62CD71 / fs:[0], state byte [esp+0x10] = 0 while the constructor runs) is not reproduced (not observable
// without an exception).
// Convention from the asm and the caller (0x00447AEB in Routine_ZParticleTemplate_ParticleTemplateColorScale: `mov ecx,eax ; call [edx+0x44] ; mov esi,eax ; mov ecx,esi ; call 0x447b00 ;
// mov eax,esi`): __thiscall, no stack arguments.
// EAX AT THE RET: callee-EAX checked: 0x00447660 ends `mov eax,esi` (the full this) on its only `ret`, so a plain call keeps the result; the null path leaves EAX = 0 (`xor eax,eax`).
// Verified in the function lab (tests/lab/FUN_00447b00.cpp), the constructor mocked, both the null and the non-null this driven. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00447b00(void* self, void* /*edx*/) {
    if (self == nullptr) return 0u;
    return h2::callThis<uint32_t>(0x00447660, self);
}

} // namespace h2::impl
