// FUN_005b3620 -- 0x005B3620 -- set a float property from a string: parse the string with atof and store the result as a float at [this+0x104]; with no string, return the dword stored
// at (this->vf1())  (the sub-object at this+4) instead.
//
//   uint32_t __thiscall FUN_005b3620(void* this, const char* text);      // RET 4; slot 4 of the class with vtable 0x0065F368 (no direct caller)
//
//   if (text != 0) {
//       d = 0x005A1324(text);                            // atof: __cdecl, one stack argument (`add esp,4` after it), returns a double in ST0
//       p = [this+0x104];                                // re-read AFTER the call
//       *(float*)p = (float)d;                           // `fstp dword ptr [eax]`: ST0 rounded to single
//       return p;                                        // EAX = p (the fstp writes no register)
//   }
//   o = this->vf1();                                     // `mov edx,[esi] ; mov ecx,esi ; call [edx+4]` (slot 1 = 0x005B34F0 in every class of this block: `lea eax,[ecx+4]`, no argument)
//   return 0x005B3060(o);                                // __thiscall, no stack argument: `mov eax,[ecx] ; ret` (writes all of EAX)
//
// EAX AT THE RET: on the string path the pointer p (all of EAX); on the other path the full result of 0x005B3060, which always writes EAX, so no preload thunk is needed (the slot-1 target
// 0x005B34F0 also writes EAX with `lea`; its result goes to ECX only).
// x87: the original leaves the FPU stack as it found it (atof's result is popped by the fstp); here the double result is stored as a float (round-to-nearest, like the fstp).
// Verified in the function lab (tests/lab/FUN_005b3620.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b3620(void* self, void* /*edx*/, const char* text) {
    if (text != nullptr) {
        const double d = h2::callCdecl<double>(0x005A1324, text);
        void* const p = h2::rdp(self, 0x104);
        h2::wr<float>(p, 0, static_cast<float>(d));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    }
    const uint32_t o = h2::vcall<uint32_t>(self, 1);
    return h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(o)));
}

} // namespace h2::impl
