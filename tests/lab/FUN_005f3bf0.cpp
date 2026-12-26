// Differential test: FUN_005f3bf0 (0x005F3BF0, __thiscall, no stack argument, plain RET) against the original code. Sequence: 0x006194D0 (a `jmp [0x0063B01C]` import thunk, stdcall (callback, context),
// RET 8; mocked at its call site 0x005F3BFE), the IAT import EAX.DLL#6 at [0x0063B024] (stdcall (guid, &device, outer), RET 12; the IAT dword is PATCHED to a mock for the test and restored; it stores
// the device object pointer into this+0xA274), IDirectSound-style COM calls on that device (vtable +0x18: (this, hwnd, 2), RET 12; +0x10: (this, &caps), RET 8: the mock logs caps.dwSize and
// overwrites the whole 0x60 bytes), this.vf36 (0x90, no argument; NAKED pass-through: its entry EAX = the vtable pointer becomes the hwnd argument) and this.vf43 (0xAC, no argument; NAKED
// pass-through entered with EAX = 0). 0x005FC2E0 (register convention ECX = hr, EDX = text, plain RET; sites 0x005F3C2B / 0x005F3C58 / 0x005F3C85) is a NAKED pass-through that logs ECX, EDX and its
// entry EAX (= hr) and returns entry EAX / AL-patched / random. Every failing step returns a random non-zero HRESULT about a third of the time; EAX = the partial values (r & 0xFFFFFF00), (r & 0xFFFFFF00) | 0/1
// compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f3bf0.cpp"

namespace {
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
alignas(16) uint8_t g_ds[0x40];
uint32_t k3bf0_hr() { const uint32_t r = lab::ret32(); return (r % 3 == 0) ? (r | 1u) : 0u; }
uint32_t __stdcall k3bf0_Enum(uint32_t a, uint32_t b) { lab::rec(0x006194D0, nullptr, a, b); return k3bf0_hr(); }
uint32_t __stdcall k3bf0_Create(uint32_t a, void* dev, uint32_t b) {
    lab::rec(0x0063B024, nullptr, a, (uint32_t)(uintptr_t)dev, b);
    lab::put32(dev, 0, (uint32_t)(uintptr_t)g_ds);
    return k3bf0_hr();
}
uint32_t __stdcall k3bf0_Coop(void* self, uint32_t hwnd, uint32_t lvl) { lab::rec(6, self, hwnd, lvl); return k3bf0_hr(); }
uint32_t __stdcall k3bf0_Caps(void* self, uint32_t* caps) {
    lab::rec(4, self, caps[0]);
    for (int k = 0; k < 24; ++k) caps[k] = lab::ret32();
    return k3bf0_hr();
}
uint32_t k3bf0_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl k3bf0_HRep(uint32_t eaxIn, void* ecx, uint32_t edx) { lab::rec(0x005FC2E0, ecx, edx, eaxIn); return k3bf0_res(eaxIn); }
uint32_t __cdecl k3bf0_H36(uint32_t eaxIn, void* ecx) { lab::rec(36, ecx, eaxIn); return k3bf0_res(eaxIn); }
uint32_t __cdecl k3bf0_H43(uint32_t eaxIn, void* ecx) { lab::rec(43, ecx, eaxIn); return k3bf0_res(eaxIn); }
__declspec(naked) void k3bf0_MRep() { __asm { push edx
                                             push ecx
                                             push eax
                                             call k3bf0_HRep
                                             add  esp, 12
                                             ret } }
__declspec(naked) void k3bf0_M36() { __asm { push ecx
                                            push eax
                                            call k3bf0_H36
                                            add  esp, 8
                                            ret } }
__declspec(naked) void k3bf0_M43() { __asm { push ecx
                                            push eax
                                            call k3bf0_H43
                                            add  esp, 8
                                            ret } }
} // namespace

LAB_TEST(0x005F3BF0, 183, FUN_005f3bf0) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005F3BF0;
    lab::CallMocks cm;
    cm.mock(0x006194D0, (void*)&k3bf0_Enum);
    cm.mock(0x005FC2E0, (void*)&k3bf0_MRep);
    cm.sites({0x005F3BFE, 0x005F3C2B, 0x005F3C58, 0x005F3C85});
    if (!cm.ok()) c.fail("call mock setup failed");
    DwordPatch p0(0x0063B024, (void*)&k3bf0_Create);
    alignas(16) uint8_t self[0xA300];
    lab::MockVT vt, dvt;
    vt.set(36, (void*)&k3bf0_M36);
    vt.set(43, (void*)&k3bf0_M43);
    dvt.set(6, (void*)&k3bf0_Coop);
    dvt.set(4, (void*)&k3bf0_Caps);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_ds, sizeof g_ds);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_ds, sizeof g_ds);
        lab::putp(self, 0, vt.slot);
        lab::putp(g_ds, 0, dvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::FUN_005f3bf0(self, nullptr); });
    }
}
