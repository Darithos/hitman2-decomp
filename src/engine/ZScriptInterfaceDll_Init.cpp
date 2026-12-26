// ZScriptInterfaceDll_Init -- 0x005794D0 -- scriptfactory.cpp: ZScriptInterfaceDll::Init(). Runs the base ZDllBase::Init (0x00404C80, a bare RET), registers this object
// with the script DLL g_pScriptDll ([0x006A8C7C]) through its slot 47 (0, this), registers ten script variables through slot 41 (name, type, 4, 1, [this+0xC], kind):
// five with (type 0, kind 1) and five with (type 0x00695DE8, kind 2), and then eleven named pointers through slot 16 (name, value) for the members +0x10, +0x18,
// +0x20 (x2), +0x24 (x2), +0x14 (x4) and +0x28. The global is re-read before every call, the member before (or, for the 8th slot 41 call, after) it.
//
//   uint32_t __thiscall ZScriptInterfaceDll_Init(ZScriptInterfaceDll* this);   // RET; EAX = the last slot 16 call's EAX
//
// Callee-EAX: the last call's result is the function's EAX and slot 16 is reached through a loaded pointer (any class), so every slot 16 call goes through a naked
// preload thunk that enters it with the original's EAX (= the member value loaded just before the call; [this+0x28] for the last one). The PS2 twin (ZScriptInterfaceDll::Init) shows the same calls with the same
// argument counts at vtable offsets 0xBC / 0xA8 / 0x44 (PC 0xBC / 0xA4 / 0x40: the PS2 extra destructor slot shifts the later ones by one).
// Global 0x006A8C7C (pointer, read 22 times); the name / type immediates are addresses in .data (address-of, passed as values).
// Verified in the function lab (tests/lab/ZScriptInterfaceDll_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// obj->slot16(a, b) entered with EAX = eaxv (the original's EAX at the call); RET 0x10
__declspec(naked) uint32_t __stdcall ZScriptInterfaceDll_Init_S16Eax(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*eaxv*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 16]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 40h]
        ret  16
    }
}
uint32_t ZScriptInterfaceDll_Init_A(uint32_t addr) { return (uint32_t)(uintptr_t)h2::gaddr(addr); }
} // namespace

uint32_t __fastcall ZScriptInterfaceDll_Init(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00404C80, self);                         // ZDllBase::Init
    h2::vcall<uint32_t>(h2::gp(0x006A8C7C), 47, 0u, (uint32_t)(uintptr_t)self);

    static const uint32_t kVar1[5] = {0x00695F90, 0x00695F84, 0x00695F7C, 0x00695F70, 0x00695F64};
    for (int i = 0; i < 5; ++i) {
        const uint32_t v = h2::rd<uint32_t>(self, 0xC);
        h2::vcall<uint32_t>(h2::gp(0x006A8C7C), 41, ZScriptInterfaceDll_Init_A(kVar1[i]), 0u, 4u, 1u, v, 1u);
    }
    static const uint32_t kVar2[5] = {0x00685060, 0x00695F5C, 0x00695F50, 0x00695F48, 0x00695F34};
    for (int i = 0; i < 5; ++i) {
        uint32_t v;
        void* dll;
        if (i == 2) { dll = h2::gp(0x006A8C7C); v = h2::rd<uint32_t>(self, 0xC); }   // 0x005795C8: the global first, then the member
        else { v = h2::rd<uint32_t>(self, 0xC); dll = h2::gp(0x006A8C7C); }
        h2::vcall<uint32_t>(dll, 41, ZScriptInterfaceDll_Init_A(kVar2[i]), ZScriptInterfaceDll_Init_A(0x00695DE8), 4u, 1u, v, 2u);
    }

    struct Named { uint32_t name; uint32_t off; };
    static const Named kPtr[10] = {{0x00695F9C, 0x10}, {0x006877D4, 0x18}, {0x006884B8, 0x20}, {0x006884A4, 0x20}, {0x0068D0F4, 0x24},
                                   {0x0068D0E0, 0x24}, {0x006866BC, 0x14}, {0x006866F0, 0x14}, {0x006866E0, 0x14}, {0x00686700, 0x14}};
    for (int i = 0; i < 10; ++i) {
        const uint32_t v = h2::rd<uint32_t>(self, kPtr[i].off);
        ZScriptInterfaceDll_Init_S16Eax(h2::gp(0x006A8C7C), ZScriptInterfaceDll_Init_A(kPtr[i].name), v, v);   // EAX = the member, as in the original
    }
    const uint32_t last = h2::rd<uint32_t>(self, 0x28);
    return ZScriptInterfaceDll_Init_S16Eax(h2::gp(0x006A8C7C), ZScriptInterfaceDll_Init_A(0x00687980), last, last);
}

} // namespace h2::impl
