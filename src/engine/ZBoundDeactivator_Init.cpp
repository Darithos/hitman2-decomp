// ZBoundDeactivator_Init -- 0x0054B700 -- init (vtable slot at 0x0065BD78): hand a zeroed 12-byte vector to virtual slot 29 of the geometry object this->0x6E.
//
//   uint32_t __thiscall ZBoundDeactivator_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8 (a1, a2 are never read); EAX = the full EAX that slot 29 leaves
//
//   geom = [this + 0x6E];
//   float v[3] = {0, 0, 0};                    // 12-byte local (`sub esp,0xC`), only its address is passed
//   return geom->vf29(&v);                     // [eax+0x74]: push &v ; ECX = geom ; the callee pops the argument (RET 4: `add esp,0xC` then frees only the frame) ; EAX = its result
//
// EAX AT THE CALL (callee-EAX rule): the receiver is a loaded pointer (any class) and the slot target may return without writing EAX, which hands back the EAX it was called with. In the
// original that is the receiver's VTABLE POINTER (`mov eax,[ecx]` just before `push edx ; call [eax+0x74]`). The call therefore goes through a naked thunk that loads ECX, EAX (= vptr)
// and the argument like the original; the slot is read from the vtable pointer that was loaded. R2: the callee may write the whole 12-byte vector, the local is 3 dwords (the original's frame).
// No direct caller (vtable slot only): the convention comes from the asm (`mov ecx,[ecx+0x6e]` reads ECX first, `ret 8`).
// Verified in the function lab (tests/lab/ZBoundDeactivator_Init.cpp): the slot-29 mock is a naked EAX pass-through that logs the vector's contents before it overwrites them. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBoundDeactivator_Init_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZBoundDeactivator_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    void* const geom = h2::rdp(self, 0x6E);
    uint32_t v[3] = {0u, 0u, 0u};
    const uint32_t vptr = h2::rd<uint32_t>(geom, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vptr)), 0x74);
    return ZBoundDeactivator_Init_CallThisEax1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(geom)), vptr, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&v[0])));
}

} // namespace h2::impl
