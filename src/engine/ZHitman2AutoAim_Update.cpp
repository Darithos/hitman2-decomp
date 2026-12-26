// ZHitman2AutoAim_Update -- 0x00528430 -- zhitman2autoaim.cpp: per-frame update of the auto-aim target: when auto-aim is on ([this+8]), clears the current target and offers every candidate actor of the
// level's actor list to the target selection (0x00528520 -> 0x00528680 -> 0x005286D0).
//
//   uint32_t __thiscall ZHitman2AutoAim_Update(void* this);       // plain RET, no stack argument; EAX = 0 on the early exits ([this+8] == 0 / an empty list), else the list size n
//
//   if (![this+8]) return 0;   [this+0x10] = 0;
//   list = [[[0x006A8C64]+0x170C]+0xB1];   n = list->vf6(array);                                   // [[list]+0x18], ONE stack argument (a pointer to the 0x1FC-byte pointer array the callee fills: the frame region of the original; pop 4)
//   if (n == 0) return 0;
//   i = 0;  do { e = array[i];  o = [e+0x54];                                                       // 0x54: the actor's object
//        if (o->vf115(0x002003E8)) goto next;                                                       // [[o]+0x1CC], one argument, AL tested
//        if (o->vf115(0x002003E9)) { if (!o->vf337()) goto next;  if (!(uint8_t) o->vf424()) goto next; }     // [[o]+0x544] (EAX tested) / [[o]+0x6A0] (AL tested), no arguments
//        if (!(uint8_t) o->vf115(0x00200027)) goto next;
//        if (!(uint8_t) 0x00528520(this, o, &vec)) goto next;                                       // thiscall RET 8: (object, out vector)
//        if (!(uint8_t) 0x00528680(&vec) [ECX = this, ignored]) goto next;                           // the original loads ECX = this and pushes &vec; the callee ignores ECX (RET 4)
//        0x005286D0(this, e, &vec);                                                                  // thiscall RET 8
//      next: } while (++i != n);   return n;
//
// C++ (readable): every path writes all of EAX (0 / the list size read back from the frame), the virtual results are only tested (AL / EAX != 0), so no entryEax / preload thunk is needed. R2: the pointer
// array is sized from the original's frame (`sub esp,0x214`: 0x1FC bytes from esp+0x18 = 127 dwords) and the 12-byte vector lives below it, as in the original. Receivers unknown (list object: slot 6;
// the actor's object: slots 115 / 337 / 424); pops 4 / 4 / 0 / 0 inferred from the pushes. Verified in tests/lab/ZHitman2AutoAim_Update.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHitman2AutoAim_Update(void* self, void* /*edx*/) {
    if (!h2::rd<uint32_t>(self, 8)) return 0u;
    h2::wr<uint32_t>(self, 0x10, 0u);
    void* const list = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x170C), 0xB1);
    uint32_t vec[3];                                   // the original's 12-byte local vector (esp+0x14)
    uint32_t arr[127];                                 // the original's pointer array (esp+0x18, 0x1FC bytes of the 0x214 frame)
    const uint32_t n = h2::vcall<uint32_t>(list, 6, static_cast<uint32_t*>(arr));
    if (n == 0) return 0u;
    uint32_t i = 0;
    do {
        void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(arr[i]));
        void* const o = h2::rdp(e, 0x54);
        bool take = true;
        if (static_cast<uint8_t>(h2::vcall<uint32_t>(o, 115, 0x002003E8u))) take = false;
        if (take && static_cast<uint8_t>(h2::vcall<uint32_t>(o, 115, 0x002003E9u))) {
            if (!h2::vcall<uint32_t>(o, 337)) take = false;
            else if (!static_cast<uint8_t>(h2::vcall<uint32_t>(o, 424))) take = false;
        }
        if (take && !static_cast<uint8_t>(h2::vcall<uint32_t>(o, 115, 0x00200027u))) take = false;
        if (take && !static_cast<uint8_t>(h2::callThis<uint32_t>(0x00528520, self, o, static_cast<uint32_t*>(vec)))) take = false;
        if (take && !static_cast<uint8_t>(h2::callThis<uint32_t>(0x00528680, self, static_cast<uint32_t*>(vec)))) take = false;
        if (take) h2::callThis<uint32_t>(0x005286D0, self, e, static_cast<uint32_t*>(vec));
        ++i;
    } while (i != n);
    return n;
}

} // namespace h2::impl
