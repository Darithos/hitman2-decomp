// Differential test: ZGEOM_vf022 (0x0043C3D0) against the original code.
//   * the container (this->0x10)->0x14 is a mock object with vf18 (begin: fills the 12-byte iterator the original keeps in its frame) and vf21 (next: logs the iterator, rewrites
//     ALL 12 bytes, returns an element or null). Both also sometimes re-point this->0x10 to another block, so the "re-read through this on every call" order is checked.
//   * 0x005B2020 is a __fastcall(ECX = name, EDX = pattern) wildcard matcher (plain RET): mocked by hand, it logs both registers.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf022.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_d[2] = {nullptr, nullptr};
uint8_t* g_item[3] = {nullptr, nullptr, nullptr};

void Repoint(uint32_t k) { if (k & 1) lab::putp(g_self, 0x10, g_d[(k >> 1) & 1]); }

void __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int j = 0; j < 3; ++j) it[j] = lab::ret32();               // the whole 12 bytes
    Repoint(lab::ret32());
}
uint32_t __fastcall Slot21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);                         // the iterator state the original passes on
    for (int j = 0; j < 3; ++j) it[j] = lab::ret32();
    const uint32_t k = lab::ret32();
    Repoint(k >> 4);
    if ((k & 3) == 0) return 0;                                      // end of the container
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_item[(k >> 2) % 3]));
}
uint32_t __fastcall MatchMock(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);                             // 0 = match
}
}

LAB_TEST(0x0043C3D0, 125, ZGEOM_vf022) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // RET 8; EAX = this->0x10 (null container) or 0
    const Fn original = (Fn)0x0043C3D0;
    lab::MockVT vt;
    vt.set(18, (void*)&Slot18);
    vt.set(21, (void*)&Slot21);
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&MatchMock);
    cm.sites({0x0043C415});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], dA[0x40], dB[0x40], listA[0x40], listB[0x40], item0[0x40], item1[0x40], item2[0x40];
    g_self = self; g_d[0] = dA; g_d[1] = dB; g_item[0] = item0; g_item[1] = item1; g_item[2] = item2;
    lab::Scene sc;
    uint8_t* const blocks[] = {self, dA, dB, listA, listB, item0, item1, item2};
    for (uint8_t* b : blocks) sc.add(b, 0x40);
    for (int i = 0; i < 6000; ++i) {
        for (uint8_t* b : blocks) lab::fill(c.rng, b, 0x40);
        lab::putp(listA, 0, vt.slot);
        lab::putp(listB, 0, vt.slot);
        lab::putp(dA, 0x14, listA);
        lab::putp(dB, 0x14, listB);
        switch (i & 7) {
            case 0: lab::put32(self, 0x10, 0); break;                // no this->0x10
            case 1: lab::putp(self, 0x10, dA); lab::put32(dA, 0x14, 0); break;   // no container
            default: lab::putp(self, 0x10, (c.rng.u32() & 1) ? dA : dB); break;
        }
        const uint32_t pattern = c.rng.u32(), value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pattern, value); },
                  [&] { return h2::impl::ZGEOM_vf022(self, nullptr, pattern, value); });
    }
}
