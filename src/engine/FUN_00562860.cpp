// FUN_00562860 -- 0x00562860 -- zonscreendisplay: look up a value by a name string in the engine object and map it through 0x00424330 (same shape as CCutSequenceList_LoadInit2 without the field store).
//
//   uint32_t __thiscall FUN_00562860(void* this);       // plain RET, no stack argument; `this` is never touched
//   eng = [g_pSysInterface + 0x98] ; o = 0x00422270(eng) ;           // __thiscall, plain RET (`lea eax,[ecx+0x1c4b]`)
//   x = 0 ; (*o)->vslot34(o, 0x0068AD68 /* address of a .data string */, &x) ;  // call [edx+0x88] (slot 34), 2 stack args as in the sibling
//   eng2 = [g_pSysInterface + 0x98] (RE-READ) ; return 0x00424330(eng2, x) ;   // __thiscall, 1 stack arg; EAX = its result in full
// The global is read twice, as the original; x is a 4-byte local (`push ecx` frame) read after the virtual call. Verified in tests/lab/FUN_00562860.cpp. Not hooked.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00562860(void* /*self*/, void* /*edx*/) {
    const void* const helper1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const o = h2::callThis<const void*>(0x00422270, helper1);
    volatile uint32_t x = 0;
    h2::vcall<uint32_t>(o, 34, reinterpret_cast<uint32_t>(h2::gaddr(0x0068AD68)), reinterpret_cast<uint32_t>(&x));
    const uint32_t v = x;
    const void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper2, v);
}

} // namespace h2::impl
