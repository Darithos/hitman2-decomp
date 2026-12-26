// ZWINOBJ vtable slot 48 -- 0x004B9640 -- call the ZGEOM slot-48 helper on this while the engine object's min/max lock counter is raised.
//
//   uint32_t __thiscall ZWINOBJ_vf048(ZWINOBJ* this, uint32_t arg);      // RET 4; EAX = the result of 0x0043D200 (the lock call 0x0041CDA0 does not touch EAX)
//
// 0x0041CDB0(sys->0x98);                    // UnlockMinMax: `dec [ecx+0xBB3]; ret`, __thiscall, no args (sys = [0x006A8C64], a global POINTER read unchecked)
// r = 0x0043D200(this, arg);                // ZGEOM_vf048: `mov eax,[esp+4]; mov ecx,[ecx+8]; mov [esp+4],eax; jmp 0x005BC210`, __thiscall, 1 stack arg (RET 4)
// 0x0041CDA0(([0x006A8C64])->0x98);         // LockMinMax: `inc [ecx+0xBB3]; ret`; BOTH the global and its +0x98 field are RE-READ after the call (mov edx,[g] ; mov ecx,[edx+0x98])
// return r;
// Callee-EAX: the function returns the EAX left by 0x0043D200 because 0x0041CDA0 never writes EAX. 0x0043D200 tail-jumps to 0x005BC210, whose first instructions `mov al,[esp+4]`,
// `mov eax,[esi+0x3c]` write ALL of EAX before any branch (every path of it writes full EAX), so r is a full-EAX result; 0x0041CDA0/0x0041CDB0 are pure pass-through (inc/dec memory, ret),
// hence returning r is exact. The lab mocks of those two are naked EAX pass-throughs, so the original really returns r there too.
// Verified in the function lab (tests/lab/ZWINOBJ_vf048.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf048(void* self, void* /*edx*/, uint32_t arg) {
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    h2::callThis<void>(0x0041CDB0, eng1);
    const uint32_t r = h2::callThis<uint32_t>(0x0043D200, self, arg);
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    h2::callThis<void>(0x0041CDA0, eng2);
    return r;
}

} // namespace h2::impl
