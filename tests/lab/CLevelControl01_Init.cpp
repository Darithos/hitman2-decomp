// Differential test: CLevelControl01_Init (0x004F8FD0, thiscall, RET 8) against the original code. Mocks: base Init 0x00506220 (two stack args, site 0x004F8FDE), 0x005C10C0 on the reader
// (one stack arg = destination pointer, sites 0x004F8FEC / 0x004F8FFA; the mock writes a random dword through it), 0x005C1430 on the reader (no stack arg, site 0x004F9001, random full EAX).
// Stored dword this+0x268, byte this+0x267 and EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl01_Init.cpp"

namespace {
uint32_t __fastcall M10C0(void* reader, void*, uint32_t* dst) {
    lab::rec(0x005C10C0, reader, dst);
    *dst = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004F8FD0, 72, CLevelControl01_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004F8FD0;
    lab::CallMocks cm;
    cm.mock(0x00506220, (void*)&lab::MockU32<0x00506220, void*, void*>::fn);
    cm.mock(0x005C10C0, (void*)&M10C0);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004F8FDE, 0x004F8FEC, 0x004F8FFA, 0x004F9001});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t box[0x20];
    alignas(16) uint8_t reader[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(box, sizeof box);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, box, sizeof box);
        lab::fill(c.rng, reader, sizeof reader);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, box, reader); }, [&] { return h2::impl::CLevelControl01_Init(self, nullptr, box, reader); });
    }
}
