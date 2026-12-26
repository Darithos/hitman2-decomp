// CBriefingMenu_SetObjectiveCompleted -- 0x0052FCB0 -- briefing menu: sets or clears the "completed" bit of objective n and updates its on-screen text.
//
//   uint32_t __thiscall CBriefingMenu_SetObjectiveCompleted(void* this, uint32_t* obj);   // RET 4; obj[0] = objective number n, obj[1] = completed flag
//
//   if ((int)obj[0] < 1) return entryEax                                        (EAX never written on that path)
//   bit = 1 << (n & 31) ; cur = (int)([this+0x610] & bit) >> (n & 31)           (sar: arithmetic)
//   if (obj[1] != cur) {
//       [this+0x610] ^= bit
//       t = [[g_pSysInterface]+0x38]
//       if ((int)t > (int)[this+0x614]) {
//           [this+0x614] = t + 0x400       (the original first checks &this->f614 != its own argument slot, which it reuses as a temporary: never equal for a real object, not reproduced)
//           scene = 0x00422270(eng)                                               (GetSceneCom: __thiscall, RET 0, `lea eax,[ecx+0x1C4B]`)
//           ref = 0 ; scene.vf34(0x00686370, &ref)                                (slot 0x88/4 = 34, 2 stack args; receiver unknown slot 34; the original uses its own argument slot as `ref`: writes own arg slot)
//           geom = 0x00424330(eng, ref)                                           (GeomRefToPtr: __thiscall, RET 4 via 0x00428470)
//           geom.vf70(0x004206E0(eng, 0x0068B5E0, 0, 0x0069094C, 0x3BA), 0x00690B5C, 0)   (slot 0x118/4 = 70, 3 stack args: receiver unknown slot 70, mocked RET 12;
//                                                                                   0x004206E0 RegisterZMsg __thiscall RET 16, entered with EAX = geom: preload thunk, its full EAX is pushed)
//       }
//   }
//   o2 = [g_pSysInterface].vf64()                                                 (slot 0x100/4 = 64, no stack args)
//   o2.vtable[66](o2, buf, 0x00690B48, obj[0])                                    (slot 0x108/4 = 66, __cdecl: the caller pops 16; buf = the original's 0x20-byte frame)
//   w = [this+0x6E].vf144(buf, 0)                                                 (slot 0x240/4 = 144, 2 stack args)
//   return w.vf150(0x00690B1C, obj[1] ? 0x00690B3C : 0x00690B30)                  (slot 0x258/4 = 150, 2 stack args, its EAX = the return value)
//
// EAX: entryEax on the early exit, else the slot 150 result (callee-EAX rule: called through a naked thunk with EAX = w, as the original enters it).
// Slot 150 receiver: the candidate list names ZFONT (pops 0) vs ZWINPIC (pops 1); the original's epilogue (pop edi / pop esi / add esp,0x20 / ret 4) balances only when the callee
// pops the 2 pushed dwords, so the real receiver pops 8: mocked so. Slot numbers are of loaded pointers (no stored vtable in this function).
// obj[0] and obj[1] are re-read after the calls, as the original does (EDI holds obj).
// Verified in the function lab (tests/lab/CBriefingMenu_SetObjectiveCompleted.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push d,c,b,a ; call edx    (0x004206E0: __thiscall, 4 stack args, may return with only AX written)
__declspec(naked) uint32_t __stdcall CBMSOC_CallEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call edx
        ret  28
    }
}
// mov ecx,obj ; mov eax,obj ; mov edx,[ecx] ; push b ; push a ; call [edx+0x258]   (slot 150, entered with EAX = the receiver, as in the original)
__declspec(naked) uint32_t __stdcall CBMSOC_V150Eax(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x258]
        ret  12
    }
}
typedef uint32_t(__cdecl* CBMSOC_Fmt)(void*, char*, uint32_t, uint32_t);
} // namespace

uint32_t __fastcall CBriefingMenu_SetObjectiveCompleted(void* self, uint32_t entryEax, uint32_t* obj) {
    char buf[0x20];                                   // the original's `sub esp,0x20`
    const uint32_t n0 = obj[0];
    if ((int32_t)n0 < 1) return entryEax;
    const uint32_t sh = n0 & 31u;
    const uint32_t bit = 1u << sh;
    const uint32_t f610 = h2::rd<uint32_t>(self, 0x610);
    const int32_t cur = ((int32_t)(f610 & bit)) >> sh;
    if ((int32_t)obj[1] != cur) {
        h2::wr<uint32_t>(self, 0x610, f610 ^ bit);
        const int32_t t = h2::rd<int32_t>(h2::gp(0x006A8C64), 0x38);
        if (t > h2::rd<int32_t>(self, 0x614)) {
            h2::wr<uint32_t>(self, 0x614, (uint32_t)t + 0x400u);
            void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const scene = h2::callThis<void*>(0x00422270, eng);
            uint32_t ref = 0;
            h2::vcall<uint32_t>(scene, 34, 0x00686370u, &ref);
            eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const geom = h2::callThis<void*>(0x00424330, eng, ref);
            eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t msg = CBMSOC_CallEax4(h2::resolveCall(0x004206E0), eng, (uint32_t)(uintptr_t)geom, 0x0068B5E0u, 0u, 0x0069094Cu, 0x3BAu);
            h2::vcall<uint32_t>(geom, 70, msg, 0x00690B5Cu, 0u);
        }
    }
    void* const sys = h2::gp(0x006A8C64);
    void* const o2 = h2::vcall<void*>(sys, 64);
    const uint32_t n = obj[0];
    const CBMSOC_Fmt fmt = (CBMSOC_Fmt)h2::rdp(h2::rdp(o2, 0), 0x108);
    fmt(o2, buf, 0x00690B48u, n);
    void* const w = h2::vcall<void*>(h2::rdp(self, 0x6E), 144, buf, 0u);
    const uint32_t s = obj[1] != 0 ? 0x00690B3Cu : 0x00690B30u;
    return CBMSOC_V150Eax(w, 0x00690B1Cu, s);
}

} // namespace h2::impl
