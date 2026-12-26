// ZSNDOBJ constructor -- 0x00454590 -- base constructor, vtable, two settings from the engine data base (stored to two WORD globals), and, unless the system interface has no
// sound-pool object (or the engine is loading), allocation and default set-up of the sound record that the object keeps at +0x18.
//
//   ZSNDOBJ* __thiscall ZSNDOBJ_ctor(ZSNDOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this on every path
//
//   callThis(0x00455100, this, a1, a2, a3);                            // base constructor, RET 12, result ignored
//   sub = [this+8];  [this+0] = 0x00645E58 (vtable);  callThis(0x005BBFA0, sub, 0, 0x00038003);      // RET 8, result ignored (the vtable store comes after reading [this+8], before the call)
//   [0x006AB546] = (uint16_t) engine.vf4206E0(0x00685CE0, 0, 0x00685CF0, 0x71);        // engine = [[0x006A8C64]+0x98], RE-READ for each call; thiscall, 4 stack args (RET 16); a WORD store
//   [0x006AB544] = (uint16_t) engine.vf4206E0(0x00685CD0, 0, 0x00685CF0, 0x72);
//   byte [this+0x20] = 1;  [this+0x1C] = 0;
//   pool = [[0x006A8C64]+0x189C];  if (pool == 0) goto done;
//   if ((uint8_t) callThis(0x0041CBC0, engine) != 0) goto done;        // engine = [sys+0x98]; IsLoading, only AL is tested
//   pool = [[0x006A8C64]+0x189C] (re-read);   r = pool->vf17()          // call [[pool]+0x44], no args, EAX at the call = the vtable pointer; [this+0x18] = r  (S = the new sound record)
//   S[0] = callThis(0x00424310, engine, this)                          // engine re-read from [[0x006A8C64]+0x98]; RET 4 (jmp 0x004283E0); EAX at the call = r;  every S below is [this+0x18] RE-READ
//   S[0x38] = 0;  S[0x3C] = 0;  S[0x3C] &= ~8;
//   local = 0;  callThis(0x00454760, S+0x64, &local)                   // RET 4: [S+0x64] = *local (the compare this != &local is inside); the local is the original's own argument slot (a3)
//   S[0x68] = 0;  S[8] = 1;  S[0x60] = 0;  S[0x78] = S[0x7C] = 1.0f;  S[0x40] = S[0x44] = 180.0f (0x43B40000);  S[0x48] = 0;  S[0x4C] = 0;     // S re-read for each statement
//   callThis(0x00454CD0, this, 100.0f bits 0x42C80000)                 // RET 4, result ignored (it returns after a partial AL write on some paths: not used)
//   S[0x28] = 0;  S[0x6C] = 0;  S[0x3C] &= ~0x10;  S[0x80] = 0;  t = S[0x5C];  S[0x5C] = 0;  S[0x58] = -t;  S[0x58] = 0;  S[0x3C] |= 2;  S[0x3C] |= 4;  S[0x3C] &= ~0x20;  S[4] = 3;  S[0x74] = 0;
//   done-path (pool null or loading): [this+0x18] = 0
//   return this;                                                       // mov eax,esi at the single ret
//
// EAX AT THE RET: `mov eax,esi` -- the object pointer. Callee-EAX: no callee result reaches EAX. The results that are STORED are full-EAX values: the slot-17 result goes into [this+0x18] and the
// 0x00424310 result into S[0]: both calls go through naked preload thunks with the EAX the original has at the call (slot 17: the vtable pointer; 0x00424310: the slot-17 result r). Results of
// 0x004206E0 are truncated to AX (word stores to the globals 0x006AB546 / 0x006AB544) and of 0x0041CBC0 only AL is tested.
// Globals: 0x006A8C64 (g_pSysInterface, pointer; read at +0x98 / +0x189C through the pointer, re-read as in the original), 0x006AB544 / 0x006AB546 (word stores); 0x00685CE0 / 0x00685CD0 / 0x00685CF0 are
// passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). The original passes the address of its own a3 argument slot to 0x00454760 (after storing 0 there); we pass
// a local dword (extra room; the real callee reads one dword and writes through this+0).
// Unchecked by the lab: the real callees (all mocked); an object located at the address of the caller's argument slot.
// Verified in the function lab (tests/lab/ZSNDOBJ_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t G(uintptr_t addr) { return A(h2::gaddr(addr)); }
inline const void* engineOf() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }     // g_pSysInterface -> +0x98, both re-read at each use
inline uint16_t getSetting(uint32_t nameAddr, uint32_t a4) {
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engineOf(), G(nameAddr), 0u, G(0x00685CF0), a4));
}
// preload thunks: ECX = ecxv, EAX = eaxIn at the call; thiscall callee, 0 / 1 stack argument(s)
__declspec(naked) uint32_t __stdcall Sndobj_CallE0(uint32_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall Sndobj_CallE1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 16]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZSNDOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    const void* const sub = rdp(self, 8);
    wr<uint32_t>(self, 0x00, 0x00645E58u);
    h2::callThis<uint32_t>(0x005BBFA0, sub, 0u, 0x00038003u);
    h2::gset<uint16_t>(0x006AB546, getSetting(0x00685CE0, 0x71u));
    h2::gset<uint16_t>(0x006AB544, getSetting(0x00685CD0, 0x72u));
    wr<uint8_t>(self, 0x20, 1u);
    wr<uint32_t>(self, 0x1C, 0u);
    const void* const sys = h2::gp(0x006A8C64);
    if (rd<uint32_t>(sys, 0x189C) == 0u) {
        wr<uint32_t>(self, 0x18, 0u);
        return A(self);
    }
    if ((static_cast<uint8_t>(h2::callThis<uint32_t>(0x0041CBC0, rdp(sys, 0x98)))) != 0u) {
        wr<uint32_t>(self, 0x18, 0u);
        return A(self);
    }
    const void* const pool = rdp(h2::gp(0x006A8C64), 0x189C);
    const void* const vt = rdp(pool, 0);
    const uint32_t r17 = Sndobj_CallE0(rd<uint32_t>(vt, 0x44), A(pool), A(vt));
    wr<uint32_t>(self, 0x18, r17);
    const uint32_t r3 = Sndobj_CallE1(h2::resolveCall(0x00424310), A(engineOf()), r17, A(self));
    auto S = [&]() { return rdp(self, 0x18); };                 // [this+0x18], read afresh for every statement
    wr<uint32_t>(S(), 0x00, r3);
    wr<uint32_t>(S(), 0x38, 0u);
    wr<uint32_t>(S(), 0x3C, 0u);
    wr<uint32_t>(S(), 0x3C, rd<uint32_t>(S(), 0x3C) & 0xFFFFFFF7u);
    uint32_t local[4] = {0u, 0u, 0u, 0u};                        // the original passes the address of its (zeroed) a3 argument slot
    void* const s64 = static_cast<uint8_t*>(S()) + 0x64;
    h2::callThis<uint32_t>(0x00454760, s64, A(local));
    wr<uint32_t>(S(), 0x68, 0u);
    wr<uint32_t>(S(), 0x08, 1u);
    wr<uint32_t>(S(), 0x60, 0u);
    wr<uint32_t>(S(), 0x78, 0x3F800000u);
    wr<uint32_t>(S(), 0x7C, 0x3F800000u);
    {
        void* const s = S();
        wr<uint32_t>(s, 0x40, 0x43B40000u);
        wr<uint32_t>(s, 0x44, 0x43B40000u);
    }
    wr<uint32_t>(S(), 0x48, 0u);
    wr<uint32_t>(S(), 0x4C, 0u);
    h2::callThis<uint32_t>(0x00454CD0, self, 0x42C80000u);
    wr<uint32_t>(S(), 0x28, 0u);
    wr<uint32_t>(S(), 0x6C, 0u);
    wr<uint32_t>(S(), 0x3C, rd<uint32_t>(S(), 0x3C) & 0xFFFFFFEFu);
    wr<uint32_t>(S(), 0x80, 0u);
    {
        void* const s = S();
        const uint32_t t = rd<uint32_t>(s, 0x5C);
        wr<uint32_t>(s, 0x5C, 0u);
        wr<uint32_t>(s, 0x58, 0u - t);
    }
    wr<uint32_t>(S(), 0x58, 0u);
    wr<uint32_t>(S(), 0x3C, rd<uint32_t>(S(), 0x3C) | 0x2u);
    wr<uint32_t>(S(), 0x3C, rd<uint32_t>(S(), 0x3C) | 0x4u);
    wr<uint32_t>(S(), 0x3C, rd<uint32_t>(S(), 0x3C) & 0xFFFFFFDFu);
    wr<uint32_t>(S(), 0x04, 3u);
    wr<uint32_t>(S(), 0x74, 0u);
    return A(self);
}

} // namespace h2::impl
