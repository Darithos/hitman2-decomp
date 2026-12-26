// Differential test: ZGROUP_vf166 (0x0043F940) against the original code. Lab v2: 0x005C0460 (__thiscall, 2 stack args: pointer, count) is mocked.
// The mock writes a scripted dword through the pointer (the original passes the address of its own ARGUMENT SLOT, which holds the stream pointer on
// entry) -- or writes nothing, then the result is computed from the stream pointer itself. EAX is compared in full:
// (slot & 0xFFFFFF00) | (slot == 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf166.cpp"

namespace {
uint32_t g_vf166Mode = 0;                                            // 0: write zero  1: write nonzero  2: write a value whose low byte is zero  3: write nothing
uint32_t __fastcall ZGROUP_vf166_ReadMock(void* self, void*, void* dst, uint32_t n) {
    lab::rec(0x005C0460, self, n);                                   // the destination is a stack slot: not logged by address
    const uint32_t v = lab::ret32();
    switch (g_vf166Mode) {
        case 0: lab::put32(dst, 0, 0u); break;
        case 1: lab::put32(dst, 0, v); break;
        case 2: lab::put32(dst, 0, v & 0xFFFFFF00u); break;          // nonzero (usually) but AL == 0
        default: break;
    }
    return lab::ret32();
}
}

LAB_TEST(0x0043F940, 28, ZGROUP_vf166) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; `this` (ECX) is overwritten by the first instruction
    const Fn original = (Fn)0x0043F940;
    lab::CallMocks cm;
    cm.mock(0x005C0460, (void*)&ZGROUP_vf166_ReadMock);
    cm.sites({0x0043F94B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        g_vf166Mode = c.rng.below(4);
        // the stream is never dereferenced (its callee is a mock): any 32-bit value, including 0 (then "no write" gives slot == 0)
        void* stream;
        switch (c.rng.below(5)) {
            case 0: stream = nullptr; break;
            case 1: stream = (void*)(uintptr_t)0x100u; break;
            case 2: stream = (void*)(uintptr_t)0xFFu; break;
            default: stream = (void*)(uintptr_t)c.rng.u32(); break;
        }
        void* const th = (c.rng.u32() & 1) ? (void*)self : (void*)(uintptr_t)c.rng.u32();    // the incoming `this` must not matter
        lab::Both(c, sc, c.rng.u32(), [&] { return original(th, stream); }, [&] { return h2::impl::ZGROUP_vf166(th, nullptr, stream); });
    }
}
