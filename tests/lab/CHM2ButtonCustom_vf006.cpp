// Differential test: CHM2ButtonCustom_vf006 (0x00534810) against the original code. Lab v2:
//   0x005343E0  direct call, __thiscall(this, stream), RET 4 (mocked): AL zero (with random upper bits, EAX returned as it is) or non-zero; it sometimes swaps the
//               stream's vtable pointer between two mock tables (the original reads the vtable AFTER the call).
//   slot 6      virtual raw read on the stream, (pointer, byte count): logs both, writes 0x14 scripted bytes into the destination (the whole region the original
//               hands over: this+0xC4 .. +0xD7) and returns a random full EAX; the original ends with `mov al,1`, so EAX of the function is that result with the low
//               byte replaced by 1 (AL == 0 path: EAX is the 0x005343E0 result unchanged).
// The two vtables differ only in the slot number the mock logs, so reading the vtable at the wrong time shows up in the call log.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2ButtonCustom_vf006.cpp"

namespace {
lab::MockVT g_vtA, g_vtB;

uint32_t __fastcall M5343E0(void* self, void*, void* stream) {
    lab::rec(0x005343E0, self, stream);
    const uint32_t k = lab::ret32();
    if (k & 16) lab::putp(stream, 0, (k & 32) ? g_vtA.slot : g_vtB.slot);
    uint32_t r = lab::ret32();
    if (k & 1) r &= 0xFFFFFF00u;                                              // AL == 0 (the upper bits stay random: AL, not EAX, decides)
    else if ((r & 0xFFu) == 0) r |= 1u + ((k >> 24) & 0x7Fu);                // AL != 0
    if (k & 2) r &= 0xFFu;                                                    // upper bits zero: EAX == AL (0 or non-zero)
    return r;
}
template <unsigned ID> uint32_t __fastcall Slot6(void* stream, void*, void* dst, uint32_t n) {   // ID = the slot number the mock logs
    lab::rec(ID, stream, dst, n);
    for (uint32_t off = 0; off < 0x14; off += 4) lab::put32(dst, off, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00534810, 46, CHM2ButtonCustom_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                          // RET 4
    const Fn original = (Fn)0x00534810;
    lab::CallMocks cm;
    cm.mock(0x005343E0, (void*)&M5343E0);
    cm.sites({0x00534819});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtA.set(6, (void*)&Slot6<6>);
    g_vtB.set(6, (void*)&Slot6<0x106>);
    alignas(16) uint8_t self[2][0xE0];                                        // two different `this` objects (the class is 0xD8 bytes)
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        void* const me = self[(i >> 1) & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, stream); }, [&] { return h2::impl::CHM2ButtonCustom_vf006(me, nullptr, stream); });
    }
}
