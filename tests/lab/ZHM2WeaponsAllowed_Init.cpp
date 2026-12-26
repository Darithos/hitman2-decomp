// Differential test: ZHM2WeaponsAllowed_Init (0x004D6B40) against the original code. __thiscall, RET 8 (the first stack argument is unused, the second is the reader). Mocked direct calls:
// 0x005C10C0 (reader, one stack argument, RET 4) and 0x005C1330 (reader, no stack argument; MockZ: zero about half of the time). The geometry object at +0x62 (its dword +8 points at a flag
// block whose dword +0x3C is random, so bit 10 goes both ways) gets virtual slot 11 (no stack argument): a NAKED mock that like real callees sometimes returns without writing EAX, sometimes
// only AL, sometimes all of EAX, and logs its entry EAX. The three EAX shapes of the original (0, the `not al` value, the virtual result) are compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2WeaponsAllowed_Init.cpp"

namespace {
uint32_t H11(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
__declspec(naked) void M11() {
    __asm {
        push ecx
        push eax
        push 11
        call H11
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x004D6B40, 58, ZHM2WeaponsAllowed_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004D6B40;
    lab::CallMocks cm;
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.sites({0x004D6B4E, 0x004D6B55});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&M11);
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t reader[0x20];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t flagsBlk[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    sc.add(geom, sizeof geom);
    sc.add(flagsBlk, sizeof flagsBlk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, flagsBlk, sizeof flagsBlk);
        lab::putp(geom, 0, vt.slot);
        lab::putp(geom, 8, flagsBlk);
        lab::putp(self, 0x62, geom);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, reinterpret_cast<void*>(a1), reader); }, [&] { return h2::impl::ZHM2WeaponsAllowed_Init(self, nullptr, reinterpret_cast<void*>(a1), reader); });
    }
}
