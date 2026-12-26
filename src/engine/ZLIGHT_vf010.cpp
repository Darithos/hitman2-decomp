// ZLIGHT vtable slot 10 -- 0x00442A40 -- activate / deactivate the light: run the base handler, flag the light as dirty (bit 3 of +0x18), update the light's engine node and (un)register it with
// the engine's light manager.
//
//   uint32_t __thiscall ZLIGHT_vf010(ZLIGHT* this, uint32_t on);        // RET 4 (the RET 4 of the tail target on the first path); only the LOW BYTE of `on` is tested (`test bl,bl`)
//
//   0x0043B930(this, on);                                               // ZGEOM_vf010 (__thiscall, RET 4): base handler; result dead (EAX overwritten below)
//   this->0x18 |= 8;
//   node = this->0x08 (ECX);  if (node->0x6C == 0) return 0;            // EAX = 0 (the tested value)
//   if (on & 0xFF) {
//       0x005BBFA0(node, 0x03000000, 0x400);                            // __thiscall, RET 8 (args: first = 0x03000000); result dead
//       sys = g_pSysInterface (0x006A8C64);  mgr = *(sys->0x98 + 0x5D1F)   // unaligned dword read; a manager object
//       if (mgr == 0) return (uint32_t)sys;                             // EAX = the global pointer just loaded (`mov eax,[0x6a8c64]` is the last EAX write)
//       return mgr->vf005(this->0x08);                                  // slot 5 (+0x14), RET 4. TAIL JUMP in the original (`mov [esp+4],eax; jmp [edx+0x14]`: the function's own argument slot
//   } else {                                                            //   is overwritten with node and the target pops it): EAX = node at the jump, ECX = mgr
//       r = 0x005BBFA0(node, 0x01000400, 0);                            // result r stays in EAX if the manager is missing
//       mgr = *(g_pSysInterface->0x98 + 0x5D1F)  (global RE-READ after the call);  if (mgr == 0) return r;
//       0x005BF750(this->0x08, 0);                                      // __thiscall, RET 4; [this+8] re-read; result dead
//       return mgr->vf005(this->0x08);                                  // `mov eax,[edi]` (the vtable pointer) is the EAX at the call
//   }
//
// CALLEE-EAX: slot 5 is called through a LOADED pointer (the manager object, any class): its result is the function's EAX and several classes' slot-5 targets could hand back their entry EAX, so both
// calls go through a naked thunk (CallEax1) that loads ECX = mgr and EAX exactly as the original does (path 1: EAX = this->0x08, path 2: EAX = the manager's vtable pointer). The tail jump is emulated
// as `call` + the function's own `ret 4`: the original pops the single argument too (every known slot-5 target is `RET 4`, checked over all vtables in data/vtables_raw.json).
// 0x005BBFA0 writes EAX on every path (leaky=False), so its result r is a full register.
// Unchecked by the lab: the real bodies of 0x0043B930 / 0x005BBFA0 / 0x005BF750 (mocked); that slot 5 of the real manager (ZEngineDataBase+0x5D1F) is RET 4; the original's register state at the tail
// jump (EDX = mgr's vtable pointer, EBX/ESI/EDI restored) is not visible to a __thiscall target.
// Verified in the function lab (tests/lab/ZLIGHT_vf010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __thiscall callee with ONE stack argument: ECX = ecxv, EAX = eaxIn at the call (the callee may return without writing EAX).
__declspec(naked) uint32_t __stdcall CallEax1(uintptr_t fn, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t vtableOf(const void* obj) { return rd<uint32_t>(obj, 0); }
inline uintptr_t slotFn(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLIGHT_vf010(void* self, void* /*edx*/, uint32_t on) {
    h2::callThis<uint32_t>(0x0043B930, self, on);
    wr<uint32_t>(self, 0x18, rd<uint32_t>(self, 0x18) | 8u);
    void* const node = rdp(self, 0x08);
    if (rd<uint32_t>(node, 0x6C) == 0u) return 0u;
    if ((on & 0xFFu) != 0u) {
        h2::callThis<uint32_t>(0x005BBFA0, node, 0x03000000u, 0x400u);
        void* const sys = h2::gp(0x006A8C64);
        void* const mgr = rdp(rdp(sys, 0x98), 0x5D1F);
        if (mgr == nullptr) return u32(sys);
        const uint32_t n = rd<uint32_t>(self, 0x08);
        return CallEax1(slotFn(mgr, 5), mgr, n, n);
    }
    const uint32_t r = h2::callThis<uint32_t>(0x005BBFA0, node, 0x01000400u, 0u);
    void* const mgr = rdp(rdp(h2::gp(0x006A8C64), 0x98), 0x5D1F);
    if (mgr == nullptr) return r;
    h2::callThis<uint32_t>(0x005BF750, rdp(self, 0x08), 0u);
    const uint32_t n = rd<uint32_t>(self, 0x08);
    return CallEax1(slotFn(mgr, 5), mgr, vtableOf(mgr), n);
}

} // namespace h2::impl
