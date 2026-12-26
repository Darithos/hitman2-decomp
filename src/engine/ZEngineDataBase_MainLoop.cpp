// ZEngineDataBase::MainLoop -- 0x00424130 -- one frame of the engine database: update the sub-systems, run the profiling marks, advance the scene speed counter, delete a pending object.
//
//   uint32_t __thiscall ZEngineDataBase_MainLoop(ZEngineDataBase* this, bool updateLists);     // RET 4 (only the low byte of the stack argument is tested); EAX = the result of 0x00423560
//
//  1  sys = [0x006A8C64]; sys.vf4();                                      // g_pSysInterface (global POINTER, unchecked); `call [eax+0x10]`, no stack arguments
//  2  sys = [0x006A8C64];  n = sys->0x195B (unaligned) + 1;  snd = sys->0x189C;  if (snd) snd.vf42();
//  3  sd = [0x006A8C7C];  if (sd && this->0xB9C == 0 (byte)) sd.vf39();    // g_pScriptDll (global POINTER, may be null)
//  4  0x00404C80(0x006A8330);                                             // a bare `ret` called with ECX = the ADDRESS of the global 0x006A8330 (a profiling hook slot)
//  5  0x004724A0(this, 0);                                                // __thiscall, 1 stack argument, RET 4
//  6  mark = [0x006A8C58].vf17(0x008F0FFF);                               // g_pSysMem (global POINTER, unchecked): `call [edx+0x44]`, 1 stack argument, RET 4
//  7  0x00423DF0(this);   [0x006A8C58].vf17(0x00FFFFFF);   m = 2 * n;   0x004240F0(this);   [0x006A8C58].vf17(mark);      // every global re-read
//  8  0x00404C80(0x006A8330);
//  9  [[[0x006A8C64]->0x98] + 0x5D1B].vf1();                              // unaligned pointer at engine+0x5D1B, unchecked; `call [edx+4]`, no stack arguments
// 10  if ((uint8_t)updateLists) for (p = [0x006A8C64]->0x170C; p; p = p->8) { p.vf40(); m *= [0x006A8C64]->0x195B; }     // `call [edx+0xA0]`, then g_pSysInterface re-read and p->8 read AFTER the call
// 11  0x00424100();                                                       // cdecl-like, no `this`, no arguments (a tail-jump stub)
// 12  [0x006A8C64]->0x195B = m;
// 13  [0x006A8C5C].vf15();                                                // g_pSysCom (global POINTER, unchecked): `call [eax+0x3C]`, no stack arguments
// 14  p = this->0;  if (p) { this->0 = 0;
//         snd = [0x006A8C64]->0x189C; if (snd) { snd.vf69(1); snd = [0x006A8C64]->0x189C /*re-read, UNCHECKED*/; snd.vf43(); }
//         p.vf0();                                                        // `mov eax,[edi]; mov ecx,edi; call [eax]`: slot 0 WITHOUT arguments (RET 0)
//         [0x006A8C64].vf59();                                            // `call [edx+0xEC]`, no stack arguments
//         snd = [0x006A8C64]->0x189C; if (snd) snd.vf69(0); }
// 15  e = [0x006A8C64].vf3();                                             // `mov ecx,[0x006A8C64]; mov eax,[ecx]; call [eax+0xC]`, no stack arguments: EAX = vtable pointer at the call
// 16  return 0x00423560(this);                                            // ECX = this, EAX = e at the call
//
// EAX AT THE RET (callee-EAX): the result of 0x00423560, whose entry EAX is the vf3 result, whose entry EAX is sys's vtable pointer (`mov eax,[ecx]`). Everything earlier is dead (overwritten by that load).
// The real vf3 target is 0x00414010 (`mov byte [ecx+0x7B4],1; ret`: it never writes EAX), so in the game `e` is the vtable pointer; whatever 0x00423560 does with it, the two calls go through naked
// thunks that preload EAX like the original (the lab mocks are naked pass-throughs returning their entry EAX half of the time). All other calls are plain: their results never reach EAX at the ret.
// Arities from the call sites (pushes: vf17 1, 0x004724A0 1, vf69 1, everything else none; `0x00424100` has no ECX input). The original keeps `edi`/`ebx`/`ebp` across calls: the C++ locals are the same values.
// NOT driven by the lab: null g_pSysMem / g_pSysCom / [sys->0x98]-engine / [engine+0x5D1B] (unchecked); the second read of [sys->0x189C] being null after the first was not (the lab mocks never change it).
// Global reads: 0x006A8C64 (11 reads), 0x006A8C58 (3), 0x006A8C5C (1), 0x006A8C7C (1); 0x006A8330 is only passed as an address. EDX at the calls is unspecified. The real callees (0x00423DF0, 0x00423560 ...)
// are not leaves and are all mocked. Verified in the function lab (tests/lab/ZEngineDataBase_MainLoop.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; call fn      (__thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall MainLoop_VCall0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 16]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  16
    }
}
// ecx = ecxv ; eax = eaxIn ; call fn      (original __thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall MainLoop_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_MainLoop(void* self, void* edx, uint32_t updateLists) {
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 4);                                                                  // 1
    uint32_t edi;
    {   // 2
        void* const sys = h2::gp(0x006A8C64);
        edi = h2::rd<uint32_t>(sys, 0x195B);
        void* const snd = h2::rdp(sys, 0x189C);
        edi += 1u;
        if (snd != nullptr) h2::vcall<uint32_t>(snd, 42);
    }
    {   // 3
        void* const sd = h2::gp(0x006A8C7C);
        if (sd != nullptr && h2::rd<uint8_t>(self, 0xB9C) == 0) h2::vcall<uint32_t>(sd, 39);
    }
    h2::callThis<uint32_t>(0x00404C80, h2::gaddr(0x006A8330));                                                   // 4
    h2::callThis<uint32_t>(0x004724A0, self, 0u);                                                                // 5
    const uint32_t ebp = h2::vcall<uint32_t>(h2::gp(0x006A8C58), 17, 0x008F0FFFu);                               // 6
    h2::callThis<uint32_t>(0x00423DF0, self);                                                                    // 7
    h2::vcall<uint32_t>(h2::gp(0x006A8C58), 17, 0x00FFFFFFu);
    uint32_t ebx = edi + edi;
    h2::callThis<uint32_t>(0x004240F0, self);
    h2::vcall<uint32_t>(h2::gp(0x006A8C58), 17, ebp);
    h2::callThis<uint32_t>(0x00404C80, h2::gaddr(0x006A8330));                                                   // 8
    {   // 9
        void* const sys = h2::gp(0x006A8C64);
        void* const eng = h2::rdp(sys, 0x98);
        h2::vcall<uint32_t>(h2::rdp(eng, 0x5D1B), 1);
    }
    if ((updateLists & 0xFFu) != 0) {                                                                            // 10
        void* p = h2::rdp(h2::gp(0x006A8C64), 0x170C);
        if (p != nullptr) {
            do {
                h2::vcall<uint32_t>(p, 40);
                const uint32_t ecx = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x195B);
                p = h2::rdp(p, 8);
                ebx *= ecx;
            } while (p != nullptr);
        }
    }
    h2::callCdecl<uint32_t>(0x00424100);                                                                         // 11
    h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x195B, ebx);                                                           // 12
    h2::vcall<uint32_t>(h2::gp(0x006A8C5C), 15);                                                                 // 13
    void* const p = h2::rdp(self, 0);                                                                            // 14
    if (p != nullptr) {
        h2::wr<uint32_t>(self, 0, 0u);
        void* const snd = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        if (snd != nullptr) {
            h2::vcall<uint32_t>(snd, 69, 1u);
            h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x189C), 43);
        }
        h2::vcall<uint32_t>(p, 0);
        h2::vcall<uint32_t>(h2::gp(0x006A8C64), 59);
        void* const snd2 = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        if (snd2 != nullptr) h2::vcall<uint32_t>(snd2, 69, 0u);
    }
    void* const sys = h2::gp(0x006A8C64);                                                                        // 15
    const uint32_t vt = h2::rd<uint32_t>(sys, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0xC);
    const uint32_t e = MainLoop_VCall0(fn, bits(sys), vt, bits(edx));
    return MainLoop_Call0(h2::resolveCall(0x00423560), bits(self), e);                                           // 16
}

} // namespace h2::impl
