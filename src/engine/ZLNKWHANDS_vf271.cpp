// ZLNKWHANDS vtable slot 271 (also ZPlayer / ZActor / ZTRACKLNKHM2) -- 0x00480990 -- resolve a geometry reference and hand an object to this->vf240, switch on the first argument.
//
//   uint32_t __thiscall ZLNKWHANDS_vf271(ZLNKWHANDS* this, uint32_t kind, uint32_t ref);     // RET 8; EAX = the result of this->vf240(...) (0x00470790, RET 4, writes EAX in full)
//
//   geom = 0x00424330(g_pSysInterface->0x98, ref);                       // GeomRefToPtr (__thiscall, RET 4); kept in EBX across the calls below; the global is read ONCE here
//   switch (kind) {                                                       // `lea ecx,[kind-1]; cmp ecx,14; ja default; jmp [table 0x480A28]` (unsigned compare: kind 0 and kind >= 16 are default)
//       case 1: case 2: case 3: case 4: case 7: case 8:                  // table entries 0,1,2,3,6,7 -> 0x004809C0
//           obj = this->vf241(kind);                                      // slot 241 (+0x3C4), RET 4: 0x00480A70 (ZPlayer/ZActor/ZLNKWHANDS/ZTRACKLNKHM2) or 0x00517480 (ZHITMAN2)
//           0x00484BA0(obj, geom);                                        // __thiscall, RET 4: stores `geom` into the object just made
//           return this->vf240(obj);                                      // slot 240 (+0x3C0), RET 4: 0x00470790
//       case 5: case 6: case 9: ... case 15:                              // table entries 4,5,8..14 -> 0x004809E6
//           obj = this->vf241(kind);  return this->vf240(obj);            // same without the 0x00484BA0 store
//       default:                                                          // kind == 0 or kind > 15: a reporting hook, then the base case is run with the SECOND argument
//           h = [0x006A8C88]; if (h) h(); else INT3;                      // global function pointer (assert/log handler) or a breakpoint; execution CONTINUES afterwards
//           return this->vf240(ref);                                      // `mov edi,[esp+0x14]` = the second argument `ref`
//   }
//
// The value computed by 0x00424330 (EBX) is not used on the default and the second table path (computed anyway, in the original's order: it is the FIRST call). EAX: every path ends with the
// call of slot 240 whose target writes EAX in full (checked: leaky=False for the 0x00470790 target in ZPlayer/ZActor/ZLNKWHANDS/ZTRACKLNKHM2/ZHITMAN2), so a plain vcall returns what the
// original returns. Slot 241 returns a pointer (only passed on).
// Assumptions the lab cannot check: the handler at [0x006A8C88] is called with no arguments and reads no register (`call eax`; cdecl `void()` here; the real one reads nothing: see the other
// 0x006A8C88 users); INT3 is the original's own fallback (when the global is 0 a debugger would stop; without one the exception goes to the game's handler).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf271.cpp): every jump-table entry and the default path with and without handler. Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf271(void* self, void* /*edx*/, uint32_t kind, uint32_t ref) {
    void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, engine, ref);
    if (kind - 1u > 0xEu) {
        const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
        if (fn != 0u) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(fn))();
        else __debugbreak();
        return h2::vcall<uint32_t>(self, 240, ref);
    }
    void* const obj = h2::vcall<void*>(self, 241, kind);
    switch (kind) {
        case 1: case 2: case 3: case 4: case 7: case 8:
            h2::callThis<uint32_t>(0x00484BA0, obj, geom);
            break;
        default:
            break;
    }
    return h2::vcall<uint32_t>(self, 240, obj);
}

} // namespace h2::impl
