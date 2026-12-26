// Differential test: FUN_004afc20 (0x004AFC20) against the original code. __thiscall(this, stream), RET 4. The stream reader 0x0042BDE0 (__thiscall on the stream, ONE stack argument:
// RET 4, the argument is an output pointer) is mocked at its three call sites (0x004AFC37, 0x004AFC42, 0x004AFC4D); it logs ECX and the pointer, writes a scripted dword through it (so a
// wrong pointer shows in the post-state of `this`) and returns a full random EAX. EAX = (third result & ~0xFF) | 1 is compared in full; the flag 0x40 clear too.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004afc20.cpp"

namespace {
uint32_t __fastcall MRead(void* stream, void*, void* dest) {
    lab::rec(0x0042BDE0, stream, dest);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004AFC20, 57, FUN_004afc20) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AFC20;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MRead);
    cm.sites({0x004AFC37, 0x004AFC42, 0x004AFC4D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004afc20(self, nullptr, stream); });
    }
}
