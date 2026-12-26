// CClothBundle_MakeVisible -- 0x004CBC00 (clothbundle.cpp; PS2 twin CClothBundle::MakeVisible) -- makes the bundle's geometry object visible and registers its context-menu action.
//
//   uint32_t __thiscall CClothBundle_MakeVisible(void* this);       // plain RET, no stack argument; EAX = the EAX that 0x0049DB40 leaves (full)
//
//   g = [this+0x6E] (geometry object, RE-READ before every use);  gv = g's vtable
//   g.vf12();                                                       // slot 12 (+0x30), no argument; vtable = [[this+0x6E]] (receiver family: ZGEOM, pops not verified per class)
//   0x005BBD20([[this+0x6E]+8], 1);   0x005BEEF0([[this+0x6E]+8], 1);   // __thiscall, one stack argument, RET 4 (ZBaseGeom::MakeDynamic / SetAutoRoomAssign by the PS2 names)
//   g.vf48(0);                                                      // slot 48 (+0xC0), one argument
//   0x005BBFA0([[this+0x6E]+8], 0, 0x20);                           // __thiscall, two stack arguments, RET 8 (SetControl)
//   e = [this+0x7C]; engine = [[g_pSysInterface]+0x98];             // sys read once, after the geometry pointer (edx) and before e (edi), as in the original
//   r1 = 0x00424310(engine, g);                                     // __thiscall, ONE stack argument (RET 4 through its tail jump); the pushes 0xC8, 0x64 stay for the next call
//   return 0x0049DB40(ECX = [this+0x6E] (re-read), EDX = e, stack: e, 4, (uint16_t)[this+0x72], r1, 0x64, 0xC8);     // RET 0x18, six stack arguments
//
// Same 0x0049DB40 call shape as CClothBundle_InitData. 0x0049DB40 can return with EAX untouched on its `call eax` path: EAX at the call is r1 (the result of 0x00424310, nothing in between writes EAX:
// `xor ecx,ecx ; mov cx,[esi+0x72] ; push eax`), so the call goes through a naked thunk (CCBMV_Call) that loads ECX, EDX, EAX and pushes the six arguments like the original (lab mock = naked pass-through).
// Globals: g_pSysInterface 0x006A8C64 (pointer, read once, unchecked).
// Verified in tests/lab/CClothBundle_MakeVisible.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov edx,edxv ; mov eax,eaxv ; push s5 ; push s4 ; push s3 ; push s2 ; push s1 ; push s0 ; call fn      (RET 0x18 callee pops the six stack arguments)
__declspec(naked) uint32_t __stdcall CCBMV_Call(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*edxv*/, uint32_t /*eaxv*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/,
                                                 uint32_t /*s3*/, uint32_t /*s4*/, uint32_t /*s5*/) {
    __asm {
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        mov  ecx, [esp + 32]
        mov  edx, [esp + 36]
        mov  eax, [esp + 40]
        call dword ptr [esp + 28]
        ret  40
    }
}
} // namespace

uint32_t __fastcall CClothBundle_MakeVisible(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 12);                                                  // call [eax+0x30]; the geometry object's vtable is not stored by this function (receiver class unknown)
    h2::callThis<uint32_t>(0x005BBD20, h2::rdp(h2::rdp(self, 0x6E), 0x08), 1u);
    h2::callThis<uint32_t>(0x005BEEF0, h2::rdp(h2::rdp(self, 0x6E), 0x08), 1u);
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 48, 0u);                                              // call [eax+0xC0]
    h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(h2::rdp(self, 0x6E), 0x08), 0u, 0x20u);
    const uint32_t a = h2::rd<uint32_t>(self, 0x6E);
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    const uint32_t e = h2::rd<uint32_t>(self, 0x7C);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, engine, a);
    const uint32_t ecx2 = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x72);
    return CCBMV_Call(h2::resolveCall(0x0049DB40), ecx2, e, r1, e, 4u, w, r1, 0x64u, 0xC8u);
}

} // namespace h2::impl
