// Differential test: ZTARGET_CallBackAndRemove (0x0046FF10, __thiscall with one stack argument = an offset added to the callback's ECX, RET 4) against the original code.
// Mocks: 0x0046FCC0 (__thiscall, one stack argument = the caller's 16-byte out buffer, RET 4; site 0x0046FF27): writes four scripted dwords into the out buffer and returns either the buffer itself
// (only when the record carries a callback, so that no stack address is ever the function's EAX) or a record in the scene block `rec`; the record's first dword is the callback pointer or 0 (the
// loop ends when it is 0). 0x0046FC90 (__thiscall, four stack arguments, RET 16; site 0x0046FF63). The callback itself is a __fastcall mock (ECX only, no stack argument) that logs ECX.
// EAX compared in full (the record pointer of the last 0x0046FCC0 call). Alignment filler 0x0046FF1D(3 bytes) is executed by the original, skipped by the C++.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTARGET_CallBackAndRemove.cpp"

namespace {
alignas(16) uint8_t zt_rec[0x20];
void __fastcall zt_cb(void* ecxIn) { lab::rec(0xCAFE0001u, ecxIn); }
uint32_t __fastcall zt_M1(void* self, void*, uint32_t* out) {
    uint32_t v[4];
    for (int i = 0; i < 4; ++i) v[i] = lab::ret32();
    const uint32_t cb = (lab::ret32() % 3 == 0) ? 0u : (uint32_t)(uintptr_t)&zt_cb;
    const bool useOut = cb != 0 && (lab::ret32() & 1) != 0;
    v[0] = cb;
    uint32_t w[4];
    for (int i = 0; i < 4; ++i) w[i] = lab::ret32();
    lab::rec(0x0046FCC0u, self, v[0], v[1], v[2], v[3], w[0], w[1], w[2], w[3], useOut ? 1u : 0u);
    if (useOut) { for (int i = 0; i < 4; ++i) out[i] = v[i]; return (uint32_t)(uintptr_t)out; }
    for (int i = 0; i < 4; ++i) out[i] = w[i];
    std::memcpy(zt_rec, v, 16);
    return (uint32_t)(uintptr_t)zt_rec;
}
} // namespace

LAB_TEST(0x0046FF10, 109, ZTARGET_CallBackAndRemove) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)(uintptr_t)0x0046FF10;
    lab::CallMocks cm;
    cm.mock(0x0046FCC0, (void*)&zt_M1);
    cm.mock(0x0046FC90, (void*)&lab::MockU32<0x0046FC90, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0046FF27, 0x0046FF63});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(zt_rec, sizeof zt_rec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, zt_rec, sizeof zt_rec);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, arg); },
                  [&] { return h2::impl::ZTARGET_CallBackAndRemove(self, nullptr, arg); });
    }
}
