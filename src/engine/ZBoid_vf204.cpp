// ZBoid vtable slot 204 -- 0x004F68E0 -- "projectile hit" message handler: read the hit record of the message, classify its type through two virtual calls on this, build a 12-dword
// script-event block on the stack ("HM2_ProjectileHit" + the position / normal / ids / type) and send it with this.vf70(RegisterZMsg("ScriptEvent", ...), block, 0).
//
//   uint32_t __thiscall ZBoid_vf204(ZBoid* this, ZMsg* msg);        // RET 4; EAX = the EAX of this.vf70 (RET 0xC), the last call
//
// m0c = msg->+0xC;                                     // [esp+0x24]: snapshot taken BEFORE the virtual calls (the block uses this value, not a re-read)
// this.vf36(msg->[0] + 0x28);                          // [vt+0x90], 1 stack arg (the real target 0x0043D0D0 = `mov ecx,[ecx+8]; jmp 0x005BD5D0`), result dead (overwritten by the next load)
// t = this.vf165(msg->[0] + 0x28);                     // [vt+0x294], ECX = this, 1 stack arg; EAX = the type (target 0x0047CDD0: full EAX, `mov eax,[ebp-0x14]`); msg->[0] and the vtable are RE-READ
// p = msg->[0];                                        // re-read once more; the six copies below read p in this order
// f[0..10] = { p[0x28], p[0x2C], p[0x30], p[0x0C], p[0x10], p[0x14], 10, m0c, 0x006A537C, 0x2FA, kind };     // frame F+0 .. F+0x28 (kind from the jump table below)
// kind = switch (t - 1) (UNSIGNED compare with 8, so t == 0 and t > 9 take the default):
//        t=1 -> 2, t=2 -> 1, t=3 -> 0, t=4 -> 0, t=5 -> 3, t=6 -> 5, t=7 -> 0, t=8 -> 4, t=9 -> 6, otherwise 0              (jump table 0x004F69FC, read from the exe)
// f[11] = 0x0068C620 ("HM2_ProjectileHit");  f[12..22] = f[0..10]   (rep movsd, ecx = 0xB, F+0 -> F+0x30)      // the 12-dword block starts at f[11] = F+0x2C; the frame is 0x5C bytes
// sys = [0x006A8C64]; vt = this[0];                    // global read AFTER the calls; the vtable pointer is read BEFORE RegisterZMsg (ESI) and never re-read
// id = 0x004206E0([sys+0x98], 0x00687EE0, 0, 0x0068C634, 0x3A6);        // RegisterZMsg: __thiscall, RET 0x10; returns only AX (`mov ax,si/bx`), the full EAX is pushed as an argument
// return vt[70](this, id /* full EAX */, &f[11], 0);                    // [esi+0x118] with the stale vtable, 3 stack args (RET 0xC), EAX = its result
//
// R2: `sub esp,0x5C`: the local block is the whole 0x5C-byte frame (volatile stores: every slot is written like the original, the callee may read all of it through the pointer).
// Callee-EAX: vf36 (clean, dead), vf165 (0x0047CDD0, clean), RegisterZMsg 0x004206E0 (clean: only the upper half is path-specific junk, passed on untouched), slot 70 (0x0043E4A0 -> slot 67
// 0x0043DF20, clean; audited with tools/audit_callee_eax.py logic over ZBoid, ZLNKOBJ, ZSTDOBJ, ZGEOM). So EAX at the ret is the callee's own full EAX and a plain return is exact.
// Unchecked by the lab: the real callees (all mocked), what the real vf70 chain (vf87 -> ZBoid_vf087 -> ... possibly this very function again) does with the block beyond its 12 dwords, the
// stack depth / the saved registers above the block, ECX/EDX at the calls other than `this`, and a null msg / hit record (would fault in the original too).
// Global read: 0x006A8C64 (pointer, once). Verified in the function lab (tests/lab/ZBoid_vf204.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf204(void* self, void* /*edx*/, void* msg) {
    volatile uint32_t f[0x5C / 4];                                   // the original's whole frame (sub esp,0x5C)
    const uint32_t m0c = h2::rd<uint32_t>(msg, 0xC);
    h2::vcall<uint32_t>(self, 0x90 / 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(msg, 0))) + 0x28u);
    const uint32_t t = h2::vcall<uint32_t>(self, 0x294 / 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(msg, 0))) + 0x28u);
    const void* const p = h2::rdp(msg, 0);
    f[0] = h2::rd<uint32_t>(p, 0x28);
    f[1] = h2::rd<uint32_t>(p, 0x2C);
    f[2] = h2::rd<uint32_t>(p, 0x30);
    f[3] = h2::rd<uint32_t>(p, 0x0C);
    const uint32_t e4 = h2::rd<uint32_t>(p, 0x10);
    const uint32_t e5 = h2::rd<uint32_t>(p, 0x14);
    f[4] = e4;
    f[5] = e5;
    f[6] = 0xA;
    f[7] = m0c;
    f[9] = 0x2FA;
    uint32_t kind;
    switch (t - 1u) {                                                // unsigned: 0 -> 0xFFFFFFFF takes the default
        case 0: kind = 2; break;
        case 1: kind = 1; break;
        case 4: kind = 3; break;
        case 5: kind = 5; break;
        case 7: kind = 4; break;
        case 8: kind = 6; break;
        default: kind = 0; break;                                    // t-1 = 2, 3, 6 and everything above 8
    }
    f[10] = kind;
    f[8] = 0x006A537C;
    void* const sys = h2::gp(0x006A8C64);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
    const void* const reg = h2::rdp(sys, 0x98);
    f[11] = 0x0068C620;
    for (int i = 0; i < 11; ++i) f[12 + i] = f[i];                   // rep movsd, 11 dwords
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, reg, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00687EE0))), 0u,
                                               static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068C634))), 0x3A6u);
    typedef uint32_t(__thiscall * Vf70)(void*, uint32_t, const void*, uint32_t);
    return reinterpret_cast<Vf70>(vt[0x118 / 4])(self, id, const_cast<const uint32_t*>(&f[11]), 0u);
}

} // namespace h2::impl
