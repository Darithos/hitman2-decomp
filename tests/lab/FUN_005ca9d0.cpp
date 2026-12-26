// Differential test: FUN_005ca9d0 (0x005CA9D0) against the original (__thiscall, one stack argument, RET 4): five calls through the .rdata function-pointer dwords
// 0x00664408 (once), 0x006643F4 (three times, EBX), 0x00664404 (once, byte zero-extended).
//   LIMIT: the real targets never run: the three .rdata dwords are patched (private image copy) with logging mocks (__fastcall(stream, edx, value), pops 4) returning a random full EAX,
//   and restored. This checks which dword is called when, with which stream and value, and that the last call's EAX is returned in full.
#include "lab.h"
#include "../../src/engine/FUN_005ca9d0.cpp"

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
} // namespace

LAB_TEST(0x005CA9D0, 74, FUN_005ca9d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA9D0;
    DwordPatch p0(0x00664408, (void*)&lab::MockU32<0x00664408, uint32_t>::fn);
    DwordPatch p1(0x006643F4, (void*)&lab::MockU32<0x006643F4, uint32_t>::fn);
    DwordPatch p2(0x00664404, (void*)&lab::MockU32<0x00664404, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005ca9d0(self, nullptr, stream); });
    }
}
