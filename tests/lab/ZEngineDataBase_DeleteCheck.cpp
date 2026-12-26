// Differential test: ZEngineDataBase_DeleteCheck (0x00422230) against the original code. Lab v2: the direct call 0x004029D0 (__cdecl, one arg, the caller
// pops it) is mocked. EAX paths: p == 0 -> the caller's EAX on entry (lab::EaxThunk), p inside the arena -> the arena base, else -> the free result.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_DeleteCheck.cpp"

namespace {
uint32_t __cdecl DeleteCheck_FreeMock(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x00422230, 47, ZEngineDataBase_DeleteCheck) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                  // RET 4
    lab::EaxThunk th(0x00422230);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&DeleteCheck_FreeMock);
    cm.sites({0x00422256});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1D00];
    alignas(16) uint8_t arena[0x200];                                    // the arena header (size | flags) sits 8 bytes in front of its base
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    const uint32_t arenaBase = (uint32_t)(uintptr_t)(arena + 16);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t hdr = c.rng.below(0x100) | (c.rng.u32() & 0xE0000000u);   // size in the low 29 bits; the top 3 bits must be ignored
        if (c.rng.below(8) == 0) hdr = c.rng.u32();                         // a huge size
        if (c.rng.below(16) == 0) hdr = 0xE0000000u;                        // size 0 (only flag bits)
        lab::put32(arena, 8, hdr);
        const uint32_t size = hdr & 0x1FFFFFFFu;
        const uint32_t base = (i % 8 == 0) ? 0u : arenaBase;                // sometimes no arena at all
        lab::put32(self, 0x1C47, base);                                     // unaligned field
        uint32_t p;
        switch ((i / 8) % 8) {
            case 0: p = 0; break;
            case 1: p = base - 1 - c.rng.below(0x100); break;               // just below the arena (unsigned compare)
            case 2: p = base + c.rng.below(size ? size : 1); break;         // inside (when size > 0)
            case 3: p = base + size; break;                                 // exactly at the limit: outside
            case 4: p = base + size + c.rng.below(0x100); break;
            case 5: p = base; break;                                        // the lowest address of the arena
            case 6: p = base + size - 1; break;                             // the highest address inside
            default: p = c.rng.u32(); break;
        }
        if (i % 61 == 0) p = 1 + c.rng.below(3);                            // tiny non-zero values
        const uint32_t k = c.rng.u32();                                     // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); },
                  [&] { return h2::impl::ZEngineDataBase_DeleteCheck(self, k, reinterpret_cast<void*>(static_cast<uintptr_t>(p))); });
    }
}
