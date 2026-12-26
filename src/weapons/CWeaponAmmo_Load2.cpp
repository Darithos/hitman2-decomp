// CWeaponAmmo_Load2 -- 0x00561670 -- look up a value by a name string in the engine object, map it through 0x00424330 and store the result in this+0x16E.
//
//   uint32_t __thiscall CWeaponAmmo_Load2(void* this);       // plain RET, no stack argument
//   eng = [g_pSysInterface + 0x98] ; o = 0x00422270(eng) ;           // __thiscall, plain RET (`lea eax,[ecx+0x1c4b]`)
//   x = 0 ; (*o)->vslot34(o, 0x0068F8AC /* address of a .data string */, &x) ;  // call [edx+0x88] (slot 34), 2 stack args as in CCutSequenceList_LoadInit2
//   eng2 = [g_pSysInterface + 0x98] (RE-READ) ; r = 0x00424330(eng2, x) ; this+0x16E = r ; return r ;   // 0x00424330 __thiscall, 1 stack arg; EAX = its result in full
// The global is read twice, as the original. Verified in tests/lab/CWeaponAmmo_Load2.cpp (sibling shape of CCutSequenceList_LoadInit2). Not hooked.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CWeaponAmmo_Load2(void* self, void* /*edx*/) {
    const void* const helper1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const o = h2::callThis<const void*>(0x00422270, helper1);
    volatile uint32_t x = 0;
    h2::vcall<uint32_t>(o, 34, reinterpret_cast<uint32_t>(h2::gaddr(0x0068F8AC)), reinterpret_cast<uint32_t>(&x));
    const uint32_t v = x;
    const void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper2, v);
    h2::wr<uint32_t>(self, 0x16E, r);
    return r;
}

} // namespace h2::impl
