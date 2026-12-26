// ZCar vtable slot 6 -- 0x0058FF40 -- load the car from a stream: parent loader, a sub-object, then a long list of fixed-size fields, then re-resolve one reference. Returns the bool in AL with the
// upper EAX bits of the last call (0x00424330).
//
//   uint32_t __thiscall ZCar_vf006(ZCar* this, ZLoadGame* stream);        // RET 4
//
// r = 0x00595370(this, stream);                        // parent loader, __thiscall RET 4, returns AL (clean: no entry-EAX dependence)
// if ((uint8_t)r == 0) return r;                       // `test al,al; jnz`: the original returns the callee's FULL EAX unchanged (pop/pop/ret 4)
// 0x00593950(this + 0x32E, stream);                    // sub-object loader, __thiscall RET 4, result dead
// stream >> vec3 [this+0x60];  stream >> mat36 [this+0x6C];                                   // 0x0042BEA0 (12 bytes) / 0x0042BEE0 (36 bytes): __thiscall RET 4 (`stream.vf6(ptr, n)`)
// stream >> vec3 [+0xFBA], [+0xFC6], [+0xFD2];  stream >> int [+0xFDE], [+0xFE2], [+0xFE6];   // 0x0042BDE0 (4 bytes)
// stream.vf6(this+0xFEB, 4);                           // [stream vt+0x18], 2 args (ptr, 4): the stream's vtable is read at the call
// stream >> int [+0xFEF];  stream >> bool [+0xFF3];    // 0x0042BE20 (1 byte)
// stream.vf6(this+0xFF4, 4);
// stream >> int [+0xFF8], [+0x1000]... in the exact order of the source: +0xFF8, +0xFFC, +0x1000, +0x1004, +0x1008, +0x100C, +0x1010, +0x1014, +0x1018, +0x101C, +0x1024, +0x1028, +0x102C, +0x1020, +0x1031
// stream >> bool [+0xFEA];
// com = 0x00422270(sys->+0x98);                        // GetSceneCom: `lea eax,[ecx+0x1C4B]; ret`, __thiscall RET 0; g_pSysInterface read #1
// local = 0;  com.vf34(0x00684EB4, &local);            // `mov edx,[eax]; call [edx+0x88]`, 2 args (a string constant, the out pointer), result dead
// this+0x1037 = 0x00424330(sys->+0x98, local);         // GeomRefToPtr (RET 4); g_pSysInterface RE-READ (#2) after the virtual call; `local` read after the call
// return (r & 0xFFFFFF00) | 1;                         // `mov al,1`; r = the 0x00424330 result
//
// The out-parameter of vf34 is the original's own stack ARGUMENT slot (`lea ecx,[esp+0xC]` with only two pushes above the return address): one dword; here a 4-byte local. No `sub esp`.
// Unaligned fields (+0xFEB, +0xFEF, +0xFF3, +0xFF4, +0x1031, +0x1037) are only ever passed by address to the readers (or stored with h2::wr), like the original.
// Callee-EAX: 0x00595370 (clean), 0x00424330 (clean: `mov ecx,[ecx+4]; jmp 0x00428470`, full EAX), the reader callees (results dead), vf34 (dead). Slot 34's target depends on the class of the object
// 0x00422270 returns (sys->+0x98 + 0x1C4B, a CCom): the lab mocks it.
// Globals: 0x006A8C64 (pointer, read twice). Unchecked by the lab: every callee (mocked), the real stream writing exactly the sizes above, a CCom whose vf34 writes more than a dword through the out pointer.
// Verified in the function lab (tests/lab/ZCar_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t ZCar_vf006_A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZCar_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x00595370, self, stream);
    if ((r0 & 0xFFu) == 0) return r0;
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00593950, t + 0x32E, stream);
    h2::callThis<uint32_t>(0x0042BEA0, stream, t + 0x60);
    h2::callThis<uint32_t>(0x0042BEE0, stream, t + 0x6C);
    h2::callThis<uint32_t>(0x0042BEA0, stream, t + 0xFBA);
    h2::callThis<uint32_t>(0x0042BEA0, stream, t + 0xFC6);
    h2::callThis<uint32_t>(0x0042BEA0, stream, t + 0xFD2);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0xFDE);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0xFE2);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0xFE6);
    h2::vcall<uint32_t>(stream, 0x18 / 4, ZCar_vf006_A(t + 0xFEB), 4u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0xFEF);
    h2::callThis<uint32_t>(0x0042BE20, stream, t + 0xFF3);
    h2::vcall<uint32_t>(stream, 0x18 / 4, ZCar_vf006_A(t + 0xFF4), 4u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0xFF8);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0xFFC);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1000);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1004);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1008);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x100C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1010);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1014);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1018);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x101C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1024);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1028);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x102C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1020);
    h2::callThis<uint32_t>(0x0042BDE0, stream, t + 0x1031);
    h2::callThis<uint32_t>(0x0042BE20, stream, t + 0xFEA);
    const uint32_t com = h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    volatile uint32_t local = 0;
    h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(com)), 0x88 / 4, ZCar_vf006_A(h2::gaddr(0x00684EB4)), const_cast<uint32_t*>(&local));
    const uint32_t v = local;
    const uint32_t res = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
    h2::wr<uint32_t>(self, 0x1037, res);
    return (res & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
