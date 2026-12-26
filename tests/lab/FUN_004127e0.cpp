// Differential test: FUN_004127e0 (0x004127E0, RET 4, __thiscall) against the original. The three COM calls are __stdcall methods (object on the stack) of mock vtables: slot 3 of `p` (CreateDevice: 4
// stack arguments, RET 0x10; the mock writes a device pointer through ppDevice = this+0x12), slot 11 of the device (SetDataFormat: 2 arguments, RET 8) and slot 13 of the device (SetCooperativeLevel:
// 3 arguments, RET 0xC). Each returns zero or a nonzero HRESULT with junk in every byte (the original keeps bits 8..31 of the HRESULT / of -HRESULT). g_pSysInterface (read, +0x7D8) is the
// lab::SysIf fixture. EAX compared in full. The SetDataFormat mock sometimes rewrites [this+0x12] to a second device (the original re-reads it before SetCooperativeLevel).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004127e0.cpp"

namespace {
alignas(16) uint8_t g_f127e0DevA[0x20];
alignas(16) uint8_t g_f127e0DevB[0x20];
uint8_t* g_f127e0Self = nullptr;
uint32_t F127E0_Hr() { const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : (r | 1u); }
uint32_t __stdcall F127E0_CreateDevice(void* obj, void* guid, void** ppdev, uint32_t outer) {
    lab::rec(3, obj, guid, ppdev, outer);
    *ppdev = (lab::ret32() & 1) ? (void*)g_f127e0DevA : (void*)g_f127e0DevB;
    return F127E0_Hr();
}
uint32_t __stdcall F127E0_SetDataFormat(void* obj, uint32_t fmt) {
    lab::rec(11, obj, fmt);
    if ((lab::ret32() & 3) == 0) h2::wr<uint32_t>(g_f127e0Self, 0x12, (uint32_t)(uintptr_t)g_f127e0DevB);
    return F127E0_Hr();
}
uint32_t __stdcall F127E0_SetCoop(void* obj, uint32_t hwnd, uint32_t flags) {
    lab::rec(13, obj, hwnd, flags);
    return F127E0_Hr();
}
}

LAB_TEST(0x004127E0, 86, FUN_004127e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004127E0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t pobj[0x20];
    g_f127e0Self = self;
    lab::MockVT vtP, vtDev;
    vtP.set(3, (void*)&F127E0_CreateDevice);
    vtDev.set(11, (void*)&F127E0_SetDataFormat);
    vtDev.set(13, (void*)&F127E0_SetCoop);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pobj, sizeof pobj);
    sc.add(g_f127e0DevA, sizeof g_f127e0DevA);
    sc.add(g_f127e0DevB, sizeof g_f127e0DevB);
    lab::SysIf sys;
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pobj, sizeof pobj);
        lab::fill(c.rng, g_f127e0DevA, sizeof g_f127e0DevA);
        lab::fill(c.rng, g_f127e0DevB, sizeof g_f127e0DevB);
        lab::putp(pobj, 0, vtP.slot);
        lab::putp(g_f127e0DevA, 0, vtDev.slot);
        lab::putp(g_f127e0DevB, 0, vtDev.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pobj); }, [&] { return h2::impl::FUN_004127e0(self, nullptr, pobj); });
    }
}
