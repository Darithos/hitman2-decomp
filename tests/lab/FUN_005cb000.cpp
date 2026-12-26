// Differential test: FUN_005cb000 (0x005CB000) against the original code (__thiscall, one stack argument, RET 4): writes [this+0xB8] (dword), (uint8_t)[this+0xBC] (zero-extended) and the
// unaligned dword [this+0xBD] to a stream through two function-pointer dwords in .rdata: 0x006643F4 (called twice, loaded ONCE into EBX at entry) and 0x00664404 (loaded at its call).
//   LIMIT: the real targets (0x0042BDC0 / 0x0042BE00, thiscall RET 4, which return their ECX = the stream) never run: the lab patches the two .rdata dwords (in its private copy of the
//   image) with logging mocks of the same convention (mock = __fastcall(stream, edx, value), pops 4) that return a random full EAX, and restores them. That checks which dword is called when, with
//   which stream and which values (the byte is passed zero-extended), and that the last call's EAX is returned in full. It does not run the real stream writers.
#include "lab.h"
#include "../../src/engine/FUN_005cb000.cpp"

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

LAB_TEST(0x005CB000, 60, FUN_005cb000) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CB000;
    DwordPatch p0(0x006643F4, (void*)&lab::MockU32<0x006643F4, uint32_t>::fn);
    DwordPatch p1(0x00664404, (void*)&lab::MockU32<0x00664404, uint32_t>::fn);
    alignas(16) uint8_t self[0x100], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005cb000(self, nullptr, stream); });
    }
}
