// FUN_00596970 -- 0x00596970 -- vehicle.cpp: load the vehicle sub-record that FUN_005968e0 saves (floats, a geometry reference, flags) from a load stream.
//
//   uint32_t __thiscall FUN_00596970(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call 0x0042BDE0 (`mov al,1` writes only AL)
//
//   LF(p) = 0x0042BEA0(stream, p)    ZLoadGame::operator>>(float*): __thiscall, 1 stack argument (a POINTER), RET 4
//   LI(p) = 0x0042BDE0(stream, p)    ZLoadGame::operator>>(int*):   __thiscall, 1 stack argument (a POINTER; the callee writes 4 bytes there), RET 4
//   LF(this+4);
//   stream->vf6(this+0x10, 4);                 // call [vtable+0x18], slot 6 (raw read into the pointer: pointer, byte count), 2 stack args (RET 8), result ignored
//   LI(this+0x14);
//   LI(&tmp);                                  // tmp = a dword temporary: the original uses its own ARGUMENT slot ([esp+0xC], the stream argument already consumed) as the 4-byte out buffer
//   [this+0x18] = 0x00424320(e, tmp)           // GeomRefToBasePtr: __thiscall on e = [[g_pSysInterface]+0x98], 1 stack arg, RET 4; tmp is read AFTER the LI, the global AFTER tmp
//   LF(this+0x1C);  0x0042BE20(stream, this+0x28);  LI(this+0x29); LI(this+0x2D); r = LI(this+0x31);
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x0042BDE0 / 0x0042BEA0 / 0x0042BE20 write EAX = ECX on their only path; 0x00428400 (behind 0x00424320) writes EAX on every return; the stored result goes to [this+0x18] and is
// the callee's full EAX. The last stream call's result is returned. Slot 6: the stream's vtable (ZLoadGame), from the displacement 0x18 / 4.
// Global: g_pSysInterface (0x006A8C64) read once. Verified in the function lab (tests/lab/FUN_00596970.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596970(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 4u);
    h2::vcall<uint32_t>(stream, 6, base + 0x10u, 4u);                  // slot 6 of the stream's vtable (call [edx+0x18]), (pointer, 4 bytes)
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x14u);
    volatile uint32_t tmp = 0;                                        // the 4-byte out buffer (the original reuses its argument slot)
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&tmp)));
    const uint32_t t = tmp;
    void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424320, engine, t);
    h2::wr<uint32_t>(self, 0x18, ref);
    h2::callThis<uint32_t>(0x0042BEA0, stream, base + 0x1Cu);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x28u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x29u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x2Du);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x31u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
