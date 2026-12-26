// Differential test: ZSysInterfacePS2_NormalMainLoop (0x00417F10, __thiscall, 1 stack argument, RET 4) against the original.
//   LIMIT: the lab maps the exe with unresolved imports; the IAT slots 0x0063B25C (PeekMessageA), 0x0063B200 (WaitMessage), 0x0063B1FC (GetCursorPos) and
//   0x0063B1F8 (ScreenToClient) are patched with logging __stdcall mocks for the test and restored afterwards: no real API runs. PeekMessageA's mock logs its
//   four scalar arguments and fills the 28-byte MSG; GetCursorPos's mock writes the POINT; ScreenToClient's logs the window handle, the POINT's address
//   relative to GetCursorPos's one (both are stack addresses) and its contents, and changes it.
// g_pSysInterface: SysIf fixture; its slot 75 (pops 2) is a NAKED pass-through (a third of the time it returns its entry EAX: the final call's result is
// the function's EAX, callee-EAX rule). [0x006A8C68]: null or an object with slot 9; [this+0x1704]: null or an object with slot 19; [sys+0x170C]: null or a
// window object with slot 185 (pops 3) and the handle at +0x128. Own slots 55 / 29 (pop 0). Direct callees mocked (thiscall): 0x0041CD00, 0x0041D090,
// 0x0041CC70 (1 argument), 0x00423560, 0x0041A1F0 (2 arguments), 0x00424130 (1 argument). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZSysInterfacePS2_NormalMainLoop.cpp"

namespace {
int32_t* nml_pt = nullptr;
uint32_t __stdcall nml_Peek(uint32_t* msg, uint32_t h, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x0063B25Cu, nullptr, h, a, b, c);
    for (int k = 0; k < 7; ++k) msg[k] = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __stdcall nml_Wait() {
    lab::rec(0x0063B200u, nullptr);
    return lab::ret32();
}
uint32_t __stdcall nml_Cursor(int32_t* p) {
    nml_pt = p;
    lab::rec(0x0063B1FCu, nullptr);
    p[0] = (int32_t)lab::ret32(); p[1] = (int32_t)lab::ret32();
    return lab::ret32();
}
uint32_t __stdcall nml_ToClient(uint32_t h, int32_t* p) {
    lab::rec(0x0063B1F8u, nullptr, h, (uint32_t)((uintptr_t)p - (uintptr_t)nml_pt), (uint32_t)p[0], (uint32_t)p[1]);
    p[0] -= 17; p[1] ^= (int32_t)lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl nml_H75(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(75, self, a, b);
    return (lab::ret32() % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void nml_M75() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call nml_H75
        add  esp, 16
        ret  8
    }
}
struct nml_Patch {
    uintptr_t slot; uint32_t old;
    nml_Patch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~nml_Patch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00417F10, 355, ZSysInterfacePS2_NormalMainLoop) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00417F10;
    nml_Patch p1(0x0063B25C, (void*)&nml_Peek), p2(0x0063B200, (void*)&nml_Wait), p3(0x0063B1FC, (void*)&nml_Cursor), p4(0x0063B1F8, (void*)&nml_ToClient);
    lab::CallMocks cm;
    cm.mock(0x0041CD00, (void*)&lab::MockU32<0x0041CD00>::fn);
    cm.mock(0x0041D090, (void*)&lab::MockU32<0x0041D090>::fn);
    cm.mock(0x0041CC70, (void*)&lab::MockU32<0x0041CC70, uint32_t>::fn);
    cm.mock(0x00423560, (void*)&lab::MockU32<0x00423560>::fn);
    cm.mock(0x0041A1F0, (void*)&lab::MockU32<0x0041A1F0, uint32_t, uint32_t>::fn);
    cm.mock(0x00424130, (void*)&lab::MockU32<0x00424130, uint32_t>::fn);
    cm.sites({0x00417F81, 0x00417F8C, 0x00417F98, 0x00417FA3, 0x00417FCC, 0x00418048});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x2000];
    alignas(16) static uint8_t g68[0x40];
    alignas(16) static uint8_t o1704[0x40];
    alignas(16) static uint8_t win[0x200];
    lab::MockVT vt, gvt, ovt, wvt;
    vt.set(55, (void*)&lab::MockU32<55>::fn);
    vt.set(29, (void*)&lab::MockU32<29>::fn);
    gvt.set(9, (void*)&lab::MockU32<9>::fn);
    ovt.set(19, (void*)&lab::MockU32<19>::fn);
    wvt.set(185, (void*)&lab::MockU32<185, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    sys.vt.set(75, (void*)&nml_M75);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1704, sizeof o1704);
    sc.add(win, sizeof win);
    sys.declare(sc);
    sc.add(g68, sizeof g68);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g68, sizeof g68);
        lab::fill(c.rng, o1704, sizeof o1704);
        lab::fill(c.rng, win, sizeof win);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(g68, 0, gvt.slot);
        lab::putp(o1704, 0, ovt.slot);
        lab::putp(win, 0, wvt.slot);
        sc.globalPtr(0x006A8C68, c.rng.below(3) ? (void*)g68 : nullptr, 0);
        if (c.rng.below(3) == 0) { self[0x1898] = 0; if (c.rng.below(2)) lab::put32(self, 0x1940, 0); }
        lab::putp(self, 0x1704, c.rng.below(3) ? (void*)o1704 : nullptr);
        lab::putp(sys.blk, 0x170C, c.rng.below(4) ? (void*)win : nullptr);
        if (c.rng.below(3)) sys.blk[0x62] = 0;
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZSysInterfacePS2_NormalMainLoop(self, nullptr, arg); });
    }
}
