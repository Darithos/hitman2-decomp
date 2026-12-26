// Differential test: FUN_00412380 (0x00412380) against the original (__thiscall, plain RET): restore two system parameters through SystemParametersInfoA (the IAT slot 0x0063B244,
// read once into EDI): if this[0x36] { spi(0x3B, 8, this+0x2E, 0); this[0x36] = 0 } ; if this[0x3B] { spi(0x0B, [this+0x37], 0, 0); this[0x3B] = 0 }.
// The IAT slot of the lab's private image copy is pointed at a __stdcall mock for the duration of the test (never the real API: SPI_SETSTICKYKEYS would change the machine). The mock logs
// its four arguments and (for 0x3B) the 8 bytes behind the pointer, returns a random FULL EAX. EAX at the end: [0x3B] == 0 -> (EAX before) & ~0xFF where EAX before is the first call's
// result or the CALLER's EAX (lab::EaxThunk K = `entryEax`); [0x3B] != 0 -> the second call's result.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00412380.cpp"

namespace {
uint32_t __stdcall SpiMock(uint32_t a, uint32_t b, uint32_t c3, uint32_t d) {
    lab::rec(0x0063B244u, nullptr, a, b, d);
    if (a == 0x3Bu) {
        lab::rec(0x3Bu, nullptr, c3);
        for (int i = 0; i < 8; ++i) lab::g_env.log.push_back(((const uint8_t*)(uintptr_t)c3)[i]);
    } else {
        lab::rec(0x0Bu, nullptr, c3);
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00412380, 59, FUN_00412380) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00412380);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    DWORD oldProt = 0;
    uint32_t* const iat = (uint32_t*)(uintptr_t)0x0063B244;
    if (!VirtualProtect(iat, 4, PAGE_READWRITE, &oldProt)) c.fail("cannot unprotect the IAT");
    const uint32_t savedIat = *iat;
    *iat = (uint32_t)(uintptr_t)&SpiMock;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        self[0x36] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        self[0x3B] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00412380(self, k); });
    }
    *iat = savedIat;
    DWORD tmp;
    VirtualProtect(iat, 4, oldProt, &tmp);
}
