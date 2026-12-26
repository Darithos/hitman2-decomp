// Differential test: ZSaveGame_Free (0x0042ACA0) against the original code. Lab v2: both direct callees are mocked:
//   0x005B06D0  __thiscall (ECX = this+4), 2 stack args (p - 4, the size header read from p - 4 BEFORE the call), result reaches EAX
//   0x004029D0  __cdecl, one stack arg, the caller pops it, result reaches EAX
// The heap mock overwrites the size header after logging it, so a reimplementation that read the header after the call (or not at all) shows a mismatch.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_Free.cpp"

namespace {
uint32_t __cdecl GlobalFreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
// __thiscall(this = heap object, base, header): logs, then clobbers the header dword that `base` points at
uint32_t __fastcall HeapFreeMock(void* self, void*, uint32_t* base, uint32_t header) {
    lab::rec(0x005B06D0, self, base, header);
    *base = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042ACA0, 37, ZSaveGame_Free) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042ACA0;
    lab::CallMocks cm;
    cm.mock(0x005B06D0, (void*)&HeapFreeMock);
    cm.mock(0x004029D0, (void*)&GlobalFreeMock);
    cm.sites({0x0042ACB3, 0x0042ACBC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t block[0x40];                                              // the "allocation": a 4-byte header at +0x10, the user pointer is block + 0x14
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(block, sizeof block);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, block, sizeof block);
        if (c.rng.below(3) == 0) lab::put32(self, 4, 0);                           // no heap object: the global free path
        void* const p = block + 0x14 + (c.rng.below(4) == 0 ? 4 : 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::ZSaveGame_Free(self, nullptr, p); });
    }
}
