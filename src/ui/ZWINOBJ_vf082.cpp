// ZWINOBJ vtable slot 82 -- 0x004B9850 -- refresh a window object: remember whether a sysinterface string matches, then reset its transform.
//
//   uint32_t __thiscall ZWINOBJ_vf082(ZWINOBJ* this);        // RET; EAX = the result of the last call (0x0047EC10, a thunk into vtable slot 138 of this)
//
// sys  = [0x006A8C64];                                       // g_pSysInterface (global POINTER, used unchecked)
// obj  = sys->0x170C;  r1 = obj.vf82();                      // vtable +0x148, __thiscall, no args
// r    = 0x005B22E0(r1 /*ECX*/, 0x0068AAB0 /*EDX = the ADDRESS of a global string*/);        // __fastcall-style, plain RET
// [0x006ADC93] = (r != 0);                                   // a BYTE global; setnz al / mov [..],al
// 0x00455290(this);                                          // __thiscall, no stack args
// float m[9] = { 0, 0, 1, 0, 1, 0, 1, 0, 0 };                // 0x24 bytes = the whole frame the original reserves (sub esp,0x24)
// this.vf28(m);                                              // vtable +0x70, __thiscall, 1 stack arg (RET 4); the callee may write all 36 bytes
// return 0x0047EC10(this);                                   // __thiscall, plain RET (`mov eax,[ecx]; jmp [eax+0x228]`: it always writes EAX first)
// Globals: 0x006A8C64 (read, pointer), 0x006ADC93 (written, 1 byte); 0x0068AAB0 is only passed by address (the callee is mocked in the lab).
// Callee-EAX: 0x0047EC10 starts with `mov eax,[ecx]` and tail-jumps through the vtable, so the returned EAX is whatever that virtual method leaves; a plain call keeps it.
// Verified in the function lab (tests/lab/ZWINOBJ_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf082(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const obj = h2::rdp(sys, 0x170C);
    void* const r1 = h2::vcall<void*>(obj, 82);
    const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(void*, void*)>(h2::resolveCall(0x005B22E0))(r1, h2::gaddr(0x0068AAB0));
    h2::gset<uint8_t>(0x006ADC93, r != 0 ? 1 : 0);
    h2::callThis<void>(0x00455290, self);
    uint32_t m[9] = {0u, 0u, 0x3F800000u, 0u, 0x3F800000u, 0u, 0x3F800000u, 0u, 0u};
    h2::vcall<void>(self, 28, m);
    return h2::callThis<uint32_t>(0x0047EC10, self);
}

} // namespace h2::impl
