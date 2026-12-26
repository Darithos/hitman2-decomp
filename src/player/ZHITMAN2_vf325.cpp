// ZHITMAN2 vtable slot 325 -- 0x0051F560 -- when a1 == 0: look up a scene variable, resolve it to an object and let that object run its "reset" methods; then always forward to the base implementation 0x0045F510 (ZPlayer_vf325).
//
//   uint32_t __thiscall ZHITMAN2_vf325(ZHITMAN2* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = the result of 0x0045F510
//
// if (a1 == 0) {
//     h = sys->0x98;  com = 0x00422270(h);                                  // sys = [0x006A8C64] (global POINTER, read unchecked); GetSceneCom: `lea eax,[ecx+0x1C4B]`, full EAX
//     int out = 0;  com.vf34(0x0068F910 /*ADDRESS of a global string*/, &out);   // vtable +0x88, __thiscall, 2 stack args (RET 8); `out` is the original's own a1 stack slot (edi = a1 = 0 is stored there first)
//     obj = 0x00424330(([0x006A8C64])->0x98 /*re-read*/, out);              // GeomRefToPtr, RET 4, full EAX; the value written by vf34 is RE-READ from the slot
//     if (obj) { o2 = obj.vf58(0x0068F904 /*ADDRESS of a global*/);          // vtable +0xE8, RET 4; EAX at the call = obj
//                if (o2) o2.vf50(); }                                       // vtable +0xC8, no args, result unused
// }
// return 0x0045F510(this, a1, a2);                                          // a1 is the ORIGINAL a1 (edi), NOT the value vf34 wrote into the slot; a2 is read from its slot at the end
//
// EAX AT THE RET: the result of 0x0045F510, which ends in virtual calls through `this` whose EAX is set inside it (`mov eax,[esi]`, `[edi]`): it never hands back the EAX it is entered with, so a plain call is exact.
// Callee-EAX: obj.vf58 (a virtual method of a class loaded through a pointer) may return without writing EAX, which hands back obj (EAX at the call), and that value is then TESTED and used as the receiver of vf50:
// the call goes through a naked preload thunk (ECX = EAX = obj); the lab mock of slot 58 returns its entry EAX unchanged in a third of the cases. The results of vf34 / vf50 are overwritten before any use.
// Globals: 0x006A8C64 (read twice, pointer); 0x0068F910 / 0x0068F904 are only passed by address. Verified in the function lab (tests/lab/ZHITMAN2_vf325.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf325_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZHITMAN2_vf325(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (a1 == 0u) {
        const void* const h = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const com = h2::callThis<const void*>(0x00422270, h);
        uint32_t out = 0u;
        h2::vcall<uint32_t>(com, 34, h2::gaddr(0x0068F910), &out);
        const void* const h2p = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t objBits = h2::callThis<uint32_t>(0x00424330, h2p, out);
        if (objBits != 0u) {
            const void* const obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(objBits));
            const uint32_t vt = h2::rd<uint32_t>(obj, 0);
            const uintptr_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xE8);
            const uint32_t o2 = ZHITMAN2_vf325_CallEax1(fn, objBits, objBits, u32(h2::gaddr(0x0068F904)));
            if (o2 != 0u) h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(o2)), 50);
        }
    }
    return h2::callThis<uint32_t>(0x0045F510, self, a1, a2);
}

} // namespace h2::impl
