// ZPlayer vtable slot 380 -- 0x0045F5E0 -- reset the player's item-slot table: "delete" (virtual slot 1, flags 1) every non-null entry of the
// table at this+0x9B9 (count = dword at this+0x9B5, re-read after every call), clear the 32-dword table, then run five getter -> register pairs and finally
// call slot 387 with 2.
//
//   uint32_t __thiscall ZPlayer_vf380(ZPlayer* this);        // plain RET (no stack argument); EAX = the result of the LAST call (vf387(this, 2))
//
// i = 0;
// if (count = [this+0x9B5]) {                              // dword at an odd offset
//     p = this+0x9B9;
//     do { obj = [p]; if (obj) obj->vf1(1);                // `mov ecx,[edi]; test ecx,ecx; jz skip; mov eax,[ecx]; push 1; call [eax+4]` (result ignored)
//          ++i; p += 4;                                    // the count is RE-READ from [this+0x9B5] after the call (the callee may change it); compare is `!=` (unsigned)
//     } while (i != [this+0x9B5]);
// }
// rep stosd: 0x20 dwords of 0 at this+0x9B9 (forward loop, volatile dword stores);
// then FIVE pairs, each reading the vtable pointer [this] FRESH (`mov edi,[esi]`) and using THAT vtable for both calls of the pair:
//   vt = [this]; r = vt[385](this);  vt[379](this, r);       // 0x604 / 0x5EC
//   vt = [this]; r = vt[381](this);  vt[379](this, r);       // 0x5F4
//   vt = [this]; r = vt[382](this);  vt[379](this, r);       // 0x5F8
//   vt = [this]; r = vt[383](this);  vt[379](this, r);       // 0x5FC
//   vt = [this]; r = vt[384](this);  vt[379](this, r);       // 0x600
// vt = [this]; return vt[387](this, 2);                      // 0x60C
//
// EAX AT THE RET: the full result of vf387 (`mov eax,[esp+4]` in ZPlayer/ZHITMAN2: ZPlayer_vf387 0x0045F5C0 writes all of EAX), so a plain return of the call is right. Callee-EAX audit
// (python -I tools/audit_callee_eax.py machinery, slots resolved over ZPlayer and ZHITMAN2, the only descendant): vf385 0x0045F840, vf379 0x0045F5A0, vf381 0x0045F690 / 0x00521360,
// vf382 0x0045F700 / 0x005213D0, vf383 0x0045F770 / 0x005214B0, vf384 0x0045F7E0 / 0x00521440, vf387 0x0045F5C0 are all NON-leaky (they write EAX completely on every path), so the value
// pushed after each getter and the final result do not depend on the EAX the original had at the call (0 at the first getter, the previous setter's result later). The destructor call
// (slot 1 on a loaded pointer: any class) is ignored by the original (EAX overwritten by `xor eax,eax`).
// Unchecked by the lab: the real callees (all virtual calls are mocks; mocks also change the count dword and swap the vtable pointer between a getter and its setter to prove the
// per-pair vtable caching), the stack alignment / registers the real callees expect (EDX is dead at every call), and a table count above 0x20 (the original would read past the table).
// Verified in the function lab (tests/lab/ZPlayer_vf380.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t ZPlayer_vf380_get(void** vt, unsigned slot, void* self) {
    return reinterpret_cast<uint32_t(__thiscall*)(void*)>(vt[slot])(self);
}
inline uint32_t ZPlayer_vf380_set(void** vt, unsigned slot, void* self, uint32_t a) {
    return reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(vt[slot])(self, a);
}
inline void ZPlayer_vf380_pair(void* self, unsigned getSlot) {
    void** vt = reinterpret_cast<void**>(rdp(self, 0));                       // mov edi,[esi]
    const uint32_t r = ZPlayer_vf380_get(vt, getSlot, self);
    ZPlayer_vf380_set(vt, 379, self, r);                                      // same vtable pointer as the getter
}
} // namespace

uint32_t __fastcall ZPlayer_vf380(void* self, void* /*edx*/) {
    uint32_t i = 0;
    if (rd<uint32_t>(self, 0x9B5) != 0) {
        uint32_t off = 0x9B9;
        do {
            void* obj = rdp(self, off);
            if (obj != nullptr) {
                h2::vcall<uint32_t>(obj, 1, 1u);
            }
            ++i;
            off += 4;
        } while (i != rd<uint32_t>(self, 0x9B5));
    }
    for (uint32_t n = 0x20, off = 0x9B9; n != 0; --n, off += 4) {            // rep stosd, EAX = 0
        *reinterpret_cast<volatile uint32_t*>(static_cast<uint8_t*>(self) + off) = 0;
    }
    ZPlayer_vf380_pair(self, 385);
    ZPlayer_vf380_pair(self, 381);
    ZPlayer_vf380_pair(self, 382);
    ZPlayer_vf380_pair(self, 383);
    ZPlayer_vf380_pair(self, 384);
    void** vt = reinterpret_cast<void**>(rdp(self, 0));
    return ZPlayer_vf380_set(vt, 387, self, 2u);
}

} // namespace h2::impl
