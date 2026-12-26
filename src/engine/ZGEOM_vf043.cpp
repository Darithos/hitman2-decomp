// ZGEOM vtable slot 43 -- 0x0043E5B0 -- forward four stack arguments to 0x005C2C10 (a vector lerp: out = lerp(b, a, t)) in registers and on the stack. `this` is not used.
//
//   uint32_t __thiscall ZGEOM_vf043(ZGEOM* this /*ignored*/, void* a1, void* a2, void* a3, uint32_t a4);       // RET 0x10; EAX = the callee's EAX
//
// return 0x005C2C10(a1 in ECX, a2 in EDX, a3, a4);
//   The callee is a __fastcall-style function: ECX = a1 (output vector), EDX = a2, then two stack arguments (RET 8): a3 (pointer) and a4 (the lerp factor, a float
//   passed as a raw dword: kept as uint32_t here so a signalling NaN is not altered). It reads EDX (fsub dword [edx]) and leaves EAX = a3 (mov eax,[esp+4]).
//   The original overwrites ECX and EDX before using them: the `this` / EDX it is entered with play no part.
// The original is `void` in the decompile but its EAX is the callee's: it is returned (callers may read it).
// Verified in the function lab (tests/lab/ZGEOM_vf043.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf043(void* /*self*/, void* /*edx*/, void* a1, void* a2, void* a3, uint32_t a4) {
    typedef uint32_t(__fastcall * Callee)(void* ecx, void* edx, void* a3, uint32_t a4);
    return reinterpret_cast<Callee>(h2::resolveCall(0x005C2C10))(a1, a2, a3, a4);
}

} // namespace h2::impl
