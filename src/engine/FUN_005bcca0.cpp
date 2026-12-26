// FUN_005bcca0 -- 0x005BCCA0 -- copy this object's first 36 bytes (a 3x3 float block) to `mat` (0x005C2080), then copy its 3-dword vector at this+0x24 to `vec`. Returns vec.
//
//   uint32_t __thiscall FUN_005bcca0(void* this, void* mat, uint32_t* vec);        // RET 8; EAX = vec (the second stack argument, `mov eax,[esp+0xc]`)
//
//   0x005C2080(ECX = mat, EDX = this);                  // register convention: `rep movsd` of 9 dwords from [EDX] to [ECX]; plain RET
//   vec[0] = this[+0x24]; vec[1] = this[+0x28]; vec[2] = this[+0x2C];      // raw dword copies, each read AFTER the previous write (vec may overlap this+0x24..)
//   return vec;
//
// The callee is called through h2::resolveCall so the lab can stand a mock in. Its EAX is dead (EAX = vec is loaded afterwards).
// Convention from the asm (ECX read before written, `RET 8`) and the callers (ClassFrameUpdate 0x0047F33B ... `push vec ; push mat ; call`): __thiscall, two stack arguments.
// Verified in the function lab (tests/lab/FUN_005bcca0.cpp), including mat / vec overlapping this. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bcca0(void* self, void* /*edx*/, void* mat, void* vec) {
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C2080))(mat, self);
    h2::wr<uint32_t>(vec, 0, h2::rd<uint32_t>(self, 0x24));
    h2::wr<uint32_t>(vec, 4, h2::rd<uint32_t>(self, 0x28));
    h2::wr<uint32_t>(vec, 8, h2::rd<uint32_t>(self, 0x2C));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(vec));
}

} // namespace h2::impl
