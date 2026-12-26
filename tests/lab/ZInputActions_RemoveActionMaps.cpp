// Differential test: ZInputActions_RemoveActionMaps (0x004082A0, __thiscall, no stack argument, plain RET, entryEax on the null path). The enumerator at this+0x121C has a mock vtable: slot 18 fills
// the 12-byte buffer, slot 17 logs a buffer checksum, slot 20 logs a checksum, refills the buffer (first dword zero a third of the time) and returns zero or a random value. 0x00409C70
// (__thiscall, no stack arg) and 0x004029D0 (__cdecl, 1 arg) are mocked. this+0x121C is null in a quarter of the cases. The original is entered through lab::EaxThunk; full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZInputActions_RemoveActionMaps.cpp"

namespace {
uint32_t __fastcall TRM_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall TRM_En17(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(17, self, h);
    return lab::ret32();
}
uint32_t __fastcall TRM_En20(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(20, self, h);
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : r;
}
uint32_t __cdecl TRM_M29D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004082A0, 121, ZInputActions_RemoveActionMaps) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004082A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00409C70, (void*)&lab::MockU32<0x00409C70>::fn);
    cm.mock(0x004029D0, (void*)&TRM_M29D0);
    cm.sites({0x004082EB, 0x004082F1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtEn;
    vtEn.set(17, (void*)&TRM_En17);
    vtEn.set(18, (void*)&TRM_En18);
    vtEn.set(20, (void*)&TRM_En20);
    alignas(16) uint8_t self[0x1240], en[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vtEn.slot);
        lab::putp(self, 0x121C, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZInputActions_RemoveActionMaps(self, k); });
    }
}
