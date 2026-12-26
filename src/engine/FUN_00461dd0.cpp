// FUN_00461dd0 -- 0x00461DD0 -- zactionarbiter.cpp: dispatch the action entry `i` (20-byte records at this+0x1B3: state, target ref, a, b, c) to this->vf71.
//
//   uint32_t __thiscall FUN_00461dd0(void* this, int32_t i);   // RET 4
//
//   r = this + 0x1B3 + i*20;   (fields: r.state +0, r.ref +4, r.a +8, r.b +0xC, r.c +0x10)
//   state 0: L[0] = r.a; L[1] = r.c;  GeomRefToPtr(E, r.ref) (result unused);  return this->vf71(r.ref, (uint16)this[+0x64], &L[0]);
//   state 1: c = this + 0x1B3 + this[+0x6B3]*20 (the current entry);  L[7] = c.c; L[2] = L[3] = L[4] = 0;  o = GeomRefToPtr(E, c.a);  o->vf34(&L[2]);  (call [vt+0x88], 1 arg)
//            c = (re-read) ...; L[5] = 4; L[6] = c.a; L[8] = c.b;  GeomRefToPtr(E, r.ref) (result unused);
//            k = this[+0x6B3];  if (r.ref == this[0x1B3 + k*20 + 0xC]) return k;  return this->vf71(r.ref, (uint16)this[+0x66], &L[2]);
//   other states: return state.
//   E = [[0x006A8C64]+0x98] (the engine object, read from the global each time), GeomRefToPtr = 0x00424330 (thiscall RET 4); this->vf71 = call [vt+0x11C], 3 args.
//   L = the original's 0x24-byte frame (9 dwords); the callees get &L[0] / &L[2], so the local is the full frame size (R2).
//
// EAX: the vf71 result, k, or the state. Callee-EAX: vf71 is entered through a naked thunk with the original's EAX (r.ref on the state-0 path, the vtable pointer on the
// state-1 path); its result is the function's EAX. receiver unknown slot 71 (this; 3 args) and slot 34 (the object GeomRefToPtr returns; 1 arg).
// Global: 0x006A8C64 (g_pSysInterface; read once per GeomRefToPtr call, not null-checked).
// Verified in the function lab (tests/lab/FUN_00461dd0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj ; EAX = eaxIn ; push d ; push b ; push a ; call [[obj]+0x11C]
__declspec(naked) uint32_t __stdcall F1DD0_Call71(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, void* /*d*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 20]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  edx, [ecx]
        call dword ptr [edx + 0x11c]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_00461dd0(void* self, void* /*edx*/, int32_t i) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint8_t* const r = s + i * 20;
    uint32_t L[9];
    const uint32_t state = rd<uint32_t>(r, 0x1b3);
    if (state == 0) {
        L[0] = rd<uint32_t>(r, 0x1bb);
        L[1] = rd<uint32_t>(r, 0x1c3);
        const uint32_t ref = rd<uint32_t>(r, 0x1b7);
        h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), ref);
        const uint32_t ref2 = rd<uint32_t>(r, 0x1b7);
        return F1DD0_Call71(self, ref2, rd<uint16_t>(s, 0x64), &L[0], ref2);
    }
    if (state != 1) return state;
    {
        uint8_t* const c = s + rd<int32_t>(s, 0x6b3) * 20;
        L[7] = rd<uint32_t>(c, 0x1c3);
        L[4] = 0;
        L[3] = 0;
        L[2] = 0;
        void* const eng = rdp(h2::gp(0x006A8C64), 0x98);
        void* const o = h2::callThis<void*>(0x00424330, eng, rd<uint32_t>(c, 0x1bb));
        h2::vcall<uint32_t>(o, 34, &L[2]);
    }
    {
        uint8_t* const c = s + rd<int32_t>(s, 0x6b3) * 20;
        L[5] = 4;
        L[6] = rd<uint32_t>(c, 0x1bb);
        L[8] = rd<uint32_t>(c, 0x1bf);
    }
    h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), rd<uint32_t>(r, 0x1b7));
    const uint32_t k = rd<uint32_t>(s, 0x6b3);
    const uint32_t ref = rd<uint32_t>(r, 0x1b7);
    if (ref == rd<uint32_t>(s + static_cast<int32_t>(k) * 20, 0x1bf)) return k;
    return F1DD0_Call71(self, ref, rd<uint16_t>(s, 0x66), &L[2], rd<uint32_t>(s, 0));
}

} // namespace h2::impl
