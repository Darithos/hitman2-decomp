// CElevatorIndicator::GetYPos -- 0x004D3C80 -- look an object up by id and ask it for a position vector; return the Y component (a float in ST0), or a default constant.
//
//   float __stdcall CElevatorIndicator_GetYPos(uint32_t id);     // RET 4; ECX is never read (the original's first instruction is `mov eax,[esp+4]`), result in ST0
//   (written as __fastcall(void* /*ecx*/, void* /*edx*/, uint32_t id) like every __stdcall free function)
//
//   eng = [g_pSysInterface (0x006A8C64) + 0x98];                       read once, before the call
//   obj = 0x00424330(eng, id);                                         __thiscall, one stack argument, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`, RET 4)
//   if (obj == 0) return (float)[0x0063B7F4];                          `fld dword ptr [0x0063b7f4]` (a .rdata constant, read live)
//   float v[3] = {0,0,0};                                              12 bytes of frame (`sub esp,0xc`), zeroed one dword at a time before the call (R2: the callee may write all 12)
//   obj->vf34(v);                                                      `call [vt+0x88]` (slot 0x88/4 = 34 of the vtable of whatever class the lookup returns: not a vtable stored by a
//                                                                      constructor here, so the slot is read from the call itself), one stack argument = &v, ECX = obj, RET 4 (the
//                                                                      original's own `add esp,0xc` after the call proves the callee pops the 4 bytes); result dropped
//   return v[1];                                                       `fld dword ptr [esp+4]` after the callee popped the argument = the second float of the buffer
// The returned value is loaded with FLD from memory (a plain float return; the lab compares ST0 with signalling NaNs excluded).
// Verified in the function lab (tests/lab/CElevatorIndicator_GetYPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

float __fastcall CElevatorIndicator_GetYPos(void* /*ecx*/, void* /*edx*/, uint32_t id) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, id);
    if (obj == nullptr) return h2::g<float>(0x0063B7F4);
    uint32_t v[3] = {0u, 0u, 0u};
    h2::vcall<uint32_t>(obj, 34, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&v[0])));
    return *reinterpret_cast<volatile float*>(&v[1]);
}

} // namespace h2::impl
