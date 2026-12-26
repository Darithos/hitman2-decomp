// Differential test: FUN_004128d0 (0x004128D0) against the original code. __thiscall, no stack argument, plain RET; entryEax (the original is called through lab::EaxThunk).
// Mocks: 0x00412860 (RET 4) is a NAKED pass-through (logs ECX, entry EAX, the argument; returns its entry EAX / AL replaced / random) so a missing EAX preload fails; the device
// (a COM object at this+0x12) has __stdcall mocks for slot 9 GetDeviceState (device, size, buffer; RET 0xC: writes 0x14 scripted bytes, returns 0 or a failure code) and slot 7
// (device; RET 4: returns 0, 0x80070005 or another code, so the poll loop runs 1..n times). g_pSysInterface is the lab::SysIf fixture (fields +0x7E4..+0x7F8 compared).
// Cases: this+0x10 zero / not, this+0x11 zero / not, device null / present, both GetDeviceState outcomes; button bytes zero / not.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/FUN_004128d0.cpp"

namespace {
uint32_t __cdecl u28d0_H860(uint32_t eaxIn, void* ecx, uint32_t a) {
    lab::rec(0x00412860, ecx, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void u28d0_M860() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call u28d0_H860
        add  esp, 12
        ret  4
    }
}
uint32_t __stdcall u28d0_V9(void* dev, uint32_t n, void* buf) {
    lab::rec(9, dev, n, buf);
    for (uint32_t i = 0; i < 0x14; ++i) {
        uint32_t r = lab::ret32();
        static_cast<uint8_t*>(buf)[i] = (uint8_t)((r & 0x300) == 0 ? 0 : r);
    }
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (r | 0x80000000u);
}
uint32_t __stdcall u28d0_V7(void* dev) {
    lab::rec(7, dev);
    const uint32_t r = lab::ret32() % 4;
    return r == 0 ? 0u : r == 1 ? 0x80070005u : (lab::ret32() | 1u);
}
} // namespace

LAB_TEST(0x004128D0, 270, FUN_004128d0) {
    lab::EaxThunk th(0x004128D0);
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00412860, (void*)&u28d0_M860);
    cm.sites({0x004128E8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t dev[0x10];
    lab::MockVT vt;
    vt.set(9, (void*)&u28d0_V9);
    vt.set(7, (void*)&u28d0_V7);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dev, sizeof dev);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dev, sizeof dev);
        sys.fill(c.rng);
        lab::putp(dev, 0, vt.slot);
        const uint32_t m = c.rng.u32();
        if ((m & 7) == 0) self[0x10] = 0;
        else if (self[0x10] == 0) self[0x10] = 1;
        if ((m & 0x18) == 0) self[0x11] = 0;
        else if (self[0x11] == 0) self[0x11] = 1;
        lab::putp(self, 0x12, (m & 0x60) == 0 ? nullptr : (void*)dev);
        for (int k = 0; k < 3; ++k) {                                      // accumulators: finite floats
            const float f = c.rng.f(-1000.0f, 1000.0f);
            uint32_t u;
            std::memcpy(&u, &f, 4);
            lab::put32(sys.blk, 0x7E4 + 4 * k, u);
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self); },
                  [&] { return h2::impl::FUN_004128d0(self, k); });
    }
}
