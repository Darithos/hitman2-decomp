// FUN_00480030 -- 0x00480030 -- zlnkwhands.cpp (module guess): a virtual method of the class whose table 0x0064ADEC holds it (no direct caller): run the
// member at this+4 through 0x0046FAA0(obj, b), then hand two of this object's byte fields to obj's slot 6 (`call [vt+0x18]`): (this+0x51, 5) and (this+0x5A, 12).
//
//   bool __thiscall FUN_00480030(void* this, Obj* obj, uint32_t b);    // RET 8; ECX read first (`mov edi,ecx`); EAX = (last vcall's EAX & 0xFFFFFF00) | 1
//
//   0x0046FAA0(this + 4, obj, b);           // __thiscall, RET 8 (2 stack args); its result is dead (EAX overwritten by `lea eax,[edi+0x51]`)
//   obj->vf6(this + 0x51, 5);              // entered with EAX = this + 0x51
//   obj->vf6(this + 0x5A, 12);             // entered with EAX = the first vf6 call's result; the vtable is re-read from [obj] before each call
//   return AL = 1;                          // `mov al,1`: EAX bits 8..31 are the second vf6 call's EAX
//
// EAX: only AL is written after the last call, so bits 8..31 come from obj->vf6 (receiver unknown slot 6: obj is an argument; whatever class, its EAX reaches ours).
// Both vf6 calls go through a naked thunk that enters the slot with the original's EAX and `jmp`s to it (same stack depth; EDX = the vtable as in the original).
// Pop count of slot 6: 2 dwords per call (both sites call the same slot of the same object with the same 2-push shape, and the epilogue `pop edi ; pop esi ;
// ret 8` right after the second call needs the 4 pushed dwords popped in total; no `add esp`).
// Verified in the function lab (tests/lab/FUN_00480030.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// obj->vf6(p, n) entered with EAX = eaxIn: `mov eax,edx ; mov edx,[ecx] ; jmp [edx+0x18]` (the slot pops p and n).
__declspec(naked) uint32_t __fastcall FUN_00480030_Vf6(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*p*/, uint32_t /*n*/) {
    __asm {
        mov eax, edx
        mov edx, [ecx]
        jmp dword ptr [edx + 0x18]
    }
}
} // namespace

uint32_t __fastcall FUN_00480030(void* self, void* /*edx*/, void* obj, uint32_t b) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0046FAA0, s + 4, obj, b);
    const uint32_t p1 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s + 0x51));
    uint32_t r = FUN_00480030_Vf6(obj, p1, p1, 5u);
    r = FUN_00480030_Vf6(obj, r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s + 0x5A)), 12u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
