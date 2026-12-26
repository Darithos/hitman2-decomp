// Differential test: CMetalDetector_Init (0x004FF500) against the original code. __thiscall, two stack arguments (RET 8, the first is never read: it is random here and must not matter). The
// DBREAD value reader 0x005C1430 (__thiscall on the stream, no stack argument) is mocked, logs ECX = the DBREAD object and returns a random value that must be stored at this+0x72 (unaligned
// dword, compared in the post-state) and returned in EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CMetalDetector_Init.cpp"

LAB_TEST(0x004FF500, 19, CMetalDetector_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004FF500;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004FF507});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        void* const geom = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));            // never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom, stream); }, [&] { return h2::impl::CMetalDetector_Init(self, nullptr, geom, stream); });
    }
}
