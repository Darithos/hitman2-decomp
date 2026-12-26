// ZAllocMany vtable slot 193 -- 0x0042C3A0 -- clear the bits a1 selects from this->0x24 (and from this->0x20 when a2's low byte is 0), then call 0x00422AC0 on the engine object.
//
//   uint32_t __thiscall ZAllocMany_vf193(ZAllocMany* this, uint32_t a1, uint8_t a2);    // RET 8 (a2 only its low byte is tested)
//
// m = this->0x24 & 0x58;
// s = a1 & m;
// if (s == 0) return m;                                    // EAX = m (JZ path, no write)
// this->0x24 = ~s & this->0x24;                            // stored before the test of a2
// if ((a2 & 0xFF) == 0) this->0x20 &= ~s;                  // EAX = ~s here
// engine = [0x006A8C64]->0x98;                             // g_pSysInterface (global POINTER, used unchecked)
// return 0x00422AC0(engine /*ECX*/, ~s /*EAX at the call*/, s);     // __thiscall, RET 8; first pushed = s, then this (so this is the first C argument)
//
// Callee-EAX: 0x00422AC0 (RemoveEventFromUpdateLists) can RETURN WITHOUT WRITING EAX on some paths (its branch `test bl,0x10` not taken and the vcall
// at 0x422AE5 returning a value that is kept): the EAX it returns is then the EAX it was called with, ~s. So the call goes through the naked thunk
// ZAllocMany_vf193_CallEax, which loads ECX and EAX exactly like the original before the call (same pattern as ZAllocMany_vf174_CallThisEax2).
// Globals read: 0x006A8C64 (pointer; the test gives it the lab::SysIf fixture).
// Verified in the function lab (tests/lab/ZAllocMany_vf193.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn ; ret 20  -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZAllocMany_vf193_CallEax(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZAllocMany_vf193(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x24);
    const uint32_t m = flags & 0x58u;
    const uint32_t s = a1 & m;
    if (s == 0) return m;
    const uint32_t notS = ~s;
    h2::wr<uint32_t>(self, 0x24, notS & flags);
    if ((a2 & 0xFFu) == 0) h2::wr<uint32_t>(self, 0x20, h2::rd<uint32_t>(self, 0x20) & notS);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return ZAllocMany_vf193_CallEax(h2::resolveCall(0x00422AC0), u32(engine), notS, u32(self), s);
}

} // namespace h2::impl
