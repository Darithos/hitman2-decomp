// ZEventList_Update -- 0x004251B0 -- eventlist.cpp: per-frame update of an event list: for every `step`-th element that is an active event, dispatch it to the global event queues (0x006A8330).
//
//   uint32_t __thiscall ZEventList_Update(void* this);   // plain RET, no stack arguments; EAX = a leftover of the last callee (reproduced, see below), 0 when the list is empty
//
//   sys = [0x006A8C64];  step = (([sys+0x195B] | 0x10) >> 4) & 3  (1 or 3; [sys+0x195B] is an unaligned dword);  0x00425530(this) (__thiscall, no args, result unused);  [this+0x28] = 1 (byte);
//   if (&sys[0x30] != &sys[0x38]) [sys+0x30] = [sys+0x38] (always: different addresses);  engine = [sys+0x98] (re-read through the global);
//   dbg = byte [engine+0xB9C];  owner = dword [engine+0x5D2B] (unaligned);
//   for (i = 0; i < [this+0x10]; i += step) {                              // count re-read each pass (unsigned `jc`); the whole loop is skipped when it is 0 (EAX = 0)
//       e = [[this+4] + i*4];  ev = 0x0040D7D0(e) (__thiscall, no args);  if (!ev || !([ev+0x24] & 0x10)) continue;
//       r = 0x00424330([[0x006A8C64]+0x98], [ev+0x48]);                    // __thiscall, one argument (RET 4: a `jmp` thunk); r is also the first argument of 0x004248F0
//       t = [ev+0x1C];  if (t != 0) { if ([[0x006A8C64]+0x38] < t (signed)) continue;  [ev+0x1C] = 0; }       // (the `cmp ecx, esp+0x1c` guard is never equal: ecx is a heap address)
//       a = (dbg != 0 && !([ev+0x20] & 0x100)) ? check B : check A;      // A: [ev+0x28] != 0 and (owner == 0 || owner == ev)  -> 0x004248F0(0x006A8330, r, ev)  (RET 8)
//       B (also from A when [ev+0x28] == 0): when dbg != 0 and !([ev+0x20] & 0x100) -> skip; if owner != 0 && owner != ev -> skip; 0x004248A0(0x006A8330, ev) (RET 4)
//   }   [this+0x28] = 0.
// A and B exactly as in the listing (`jz` / `test dh,1` / `test ah,1`): written as the original's control flow below.
//
// EAX (R1): every callee result can reach EAX at the RET; `eax` below tracks it through each path (esi/ev after 0x0040D7D0, r after 0x00424330, [ev+0x20] when loaded for the AH test, the
// results of 0x004248F0 / 0x004248A0). Callee-EAX: all four callees are entered through naked preload thunks with the original's EAX: 0x0040D7D0 with EAX = [this+4] (the array pointer),
// 0x00424330 with EAX = its argument [ev+0x48], 0x004248F0 with EAX = r, 0x004248A0 with EAX = [ev+0x20] (dbg != 0) or r (dbg == 0). 0x00425530's result is overwritten by `mov eax,[0x006A8C64]`.
// pad 00425219(7 bytes, `lea esp,[esp]` etc., skipped: alignment before the loop head). The pointers 0x006A8330 passed as ECX are the address of a global (h2::gaddr, not read here).
// Convention from the asm only (ECX = this first; plain RET); vtable use (a virtual of the event list) not checked: no direct caller in the lab dump.
// Verified in the function lab (tests/lab/ZEventList_Update.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// Preload thunks for original __thiscall callees that may return without writing EAX: mov ecx, thisv ; mov eax, eaxIn ; [push args] ; call fn.
__declspec(naked) uint32_t __stdcall ZEventList_Update_Call0(uintptr_t /*fn*/, void* /*thisv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall ZEventList_Update_Call1(uintptr_t /*fn*/, void* /*thisv*/, uint32_t /*a1*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZEventList_Update_Call2(uintptr_t /*fn*/, void* /*thisv*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 20]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        ret  20
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEventList_Update(void* self, void* /*edx*/) {
    const uint32_t step = (((h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x195B)) | 0x10u) >> 4) & 3u;
    h2::callThis<uint32_t>(0x00425530, self);
    h2::wr<uint8_t>(self, 0x28, 1);
    {
        void* sys = h2::gp(0x006A8C64);
        uint8_t* const a = static_cast<uint8_t*>(sys) + 0x38;
        uint8_t* const b = static_cast<uint8_t*>(sys) + 0x30;
        if (b != a) h2::wr<uint32_t>(b, 0, h2::rd<uint32_t>(a, 0));
    }
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t dbg = h2::rd<uint8_t>(engine, 0xB9C);
    const uint32_t owner = h2::rd<uint32_t>(engine, 0x5D2B);
    uint32_t eax = h2::rd<uint32_t>(self, 0x10);
    uint32_t i = 0;
    if (eax != 0) {
        do {
            const uint32_t arr = h2::rd<uint32_t>(self, 4);
            const uint32_t elem = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(arr)), i * 4);
            i += step;
            void* const ev = reinterpret_cast<void*>(static_cast<uintptr_t>(
                ZEventList_Update_Call0(h2::resolveCall(0x0040D7D0), reinterpret_cast<void*>(static_cast<uintptr_t>(elem)), arr)));
            eax = P(ev);
            if (ev != nullptr && (h2::rd<uint8_t>(ev, 0x24) & 0x10) != 0) {
                const uint32_t arg = h2::rd<uint32_t>(ev, 0x48);
                void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t r = ZEventList_Update_Call1(h2::resolveCall(0x00424330), eng2, arg, arg);
                eax = r;
                bool skip = false;
                const uint32_t t = h2::rd<uint32_t>(ev, 0x1C);
                if (t != 0) {
                    const int32_t lim = static_cast<int32_t>(h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38));
                    if (lim < static_cast<int32_t>(t)) skip = true;
                    else h2::wr<uint32_t>(ev, 0x1C, 0);
                }
                if (!skip) {
                    bool toA;                                                   // label 0x00425291
                    if (dbg != 0) toA = (h2::rd<uint32_t>(ev, 0x20) & 0x100) != 0; else toA = true;
                    bool doB = !toA;
                    if (toA) {
                        if (h2::rd<uint32_t>(ev, 0x28) == 0) {
                            doB = true;                                          // jz 0x004252AE
                        } else {
                            if (owner != 0 && owner != P(ev)) skip = true;
                            else {
                                eax = ZEventList_Update_Call2(h2::resolveCall(0x004248F0), h2::gaddr(0x006A8330), r, P(ev), r);
                                skip = true;                                      // jmp 0x004252CD
                            }
                        }
                    }
                    if (doB && !skip) {                                          // label 0x004252AE
                        uint32_t eaxAtCall = eax;
                        bool go = true;
                        if (dbg != 0) {
                            eax = h2::rd<uint32_t>(ev, 0x20);
                            eaxAtCall = eax;
                            if ((eax & 0x100) == 0) go = false;
                        }
                        if (go && owner != 0 && owner != P(ev)) go = false;
                        if (go) eax = ZEventList_Update_Call1(h2::resolveCall(0x004248A0), h2::gaddr(0x006A8330), P(ev), eaxAtCall);
                    }
                }
            }
        } while (i < h2::rd<uint32_t>(self, 0x10));
    }
    h2::wr<uint8_t>(self, 0x28, 0);
    return eax;
}

} // namespace h2::impl
