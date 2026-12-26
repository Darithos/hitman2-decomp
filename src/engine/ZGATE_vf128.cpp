// ZGATE vtable slot 128 -- 0x0043AAD0 -- tail-call thunk into the 3x3 matrix helper 0x005C7040 with ECX = this+0x19 and EDX = 4.
//
//   float __thiscall ZGATE_vf128(ZGATE* this);          // plain RET; the result is the callee's ST0 (a float)
//
//   add ecx,0x19 ; mov edx,4 ; jmp 0x005C7040           (a TAIL CALL: the callee's plain RET is this function's RET, its ST0 is ours)
//
// The callee takes TWO register arguments (ECX = pointer to the matrix block, EDX = the count 4) and no stack argument, i.e. it is a __fastcall(ecx, edx) function: it is called as such
// (h2::resolveCall keeps the lab's call mocks working). Its result is the float left in ST0 (the length scaled by the global at 0x0063B864); with EDX = 4 the callee's loop always runs, so its EAX
// at the ret is the loop counter 5 (nothing reads it: the callers use ST0), and EAX never depends on the caller's EAX, so no entryEax is needed. The build compiles with /arch:IA32 (x87), so the
// float returned by the call stays in ST0 untouched.
// Verified in the function lab (tests/lab/ZGATE_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZGATE_vf128(void* self, void* /*edx*/) {
    typedef float(__fastcall * Callee)(void* ecx, uint32_t edx);
    return reinterpret_cast<Callee>(h2::resolveCall(0x005C7040))(static_cast<uint8_t*>(self) + 0x19, 4u);
}

} // namespace h2::impl
