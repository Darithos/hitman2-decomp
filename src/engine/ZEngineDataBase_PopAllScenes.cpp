// ZEngineDataBase::PopAllScenes -- 0x0041CD80 -- pop every scene: call PopScene (0x0041CD00) once per entry of the scene stack.
//
//   uint32_t __thiscall ZEngineDataBase_PopAllScenes(ZEngineDataBase* this);                    // RET; EAX is NOT void (see below)
//
// depth = GetSceneDepth(this) [0x0041D080, __thiscall, no stack args: returns this->0x5D0F];
// if (depth <= 0) return depth;                                  // signed test (JLE)
// repeat depth times: PopScene(this) [0x0041CD00, __thiscall, no stack args];
// EAX at the ret (callers can read it): the result of the LAST PopScene call, or - when the loop did not run - the GetSceneDepth result itself
// (0 or a negative number). The counter lives in EDI (callee-saved), so it is not re-read from memory.
//
// PopScene CAN RETURN WITHOUT WRITING EAX (a path that ends before any `mov eax`): it then hands the EAX it was called with back to its caller. Nothing between the calls
// touches EAX (`dec edi ; jnz` and `mov ecx,esi` only), so the EAX at the FIRST PopScene call is the GetSceneDepth result and at every later call the previous PopScene
// result: the original's result is a chain of those. A C++ call cannot choose EAX, so every PopScene call goes through a small naked thunk (PopAllScenes_CallEax0)
// that loads ECX and EAX the way the original does, and `eax` below carries the chain.
//
// Verified in the function lab (tests/lab/ZEngineDataBase_PopAllScenes.cpp), full EAX compared; the PopScene mock is a naked EAX pass-through that sometimes writes only
// AL or nothing. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall PopAllScenes_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_PopAllScenes(void* self, void* /*edx*/) {
    const int32_t depth = h2::callThis<int32_t>(0x0041D080, self);
    if (depth <= 0) return static_cast<uint32_t>(depth);          // EAX = the GetSceneDepth result
    uint32_t eax = static_cast<uint32_t>(depth);                  // EAX at the first PopScene call
    for (int32_t n = depth; n != 0; --n)
        eax = PopAllScenes_CallEax0(h2::resolveCall(0x0041CD00), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eax);
    return eax;                                                    // EAX = the last PopScene result (or what it was called with)
}

} // namespace h2::impl
