// Differential test: FUN_005f9720 (0x005F9720) against the original code (__thiscall, one stack argument, RET 4): reads a count and then `count` dwords from a stream through the function pointer in
// the .rdata dword 0x00664448 (pristine 0x0042BDE0: __thiscall(stream, uint32_t* out), RET 4, `call ebp`) and chains them with 0x005F9610 (__thiscall, two stack arguments, RET 8; mocked at its site
// 0x005F975D, returns a random full EAX).
//   LIMIT: the real reader 0x0042BDE0 never runs: the lab patches the .rdata dword (in its private copy of the image) with a logging mock of the same convention (the first call of a case writes a
//   small count, 0..4; the others a random dword; the out pointer is a stack address and is not logged, the value written is) and restores it. That checks the stream receiver, the out buffer
//   contents, the count loop and the chaining; it does not run the real reader.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f9720.cpp"

namespace {
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
int g_s9720_n = 0;
uint32_t __fastcall S9720_Reader(void* stream, void*, uint32_t* out) {
    const uint32_t v = (g_s9720_n++ == 0) ? (lab::ret32() % 5) : lab::ret32();
    lab::rec(0x00664448, stream, v);
    *out = v;
    return (uint32_t)(uintptr_t)stream;
}
} // namespace

LAB_TEST(0x005F9720, 84, FUN_005f9720) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005F9720;
    DwordPatch p0(0x00664448, (void*)&S9720_Reader);
    lab::CallMocks cm;
    cm.mock(0x005F9610, (void*)&lab::MockU32<0x005F9610, uint32_t, uint32_t>::fn);
    cm.sites({0x005F975D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { g_s9720_n = 0; return original(self, stream); }, [&] { g_s9720_n = 0; return h2::impl::FUN_005f9720(self, nullptr, stream); });
    }
}
