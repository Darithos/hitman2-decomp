// Differential test: FUN_00619470 (0x00619470), __thiscall, two stack arguments (RET 8). The IAT dword 0x0063B008 is patched with a __stdcall logging mock of the six-argument API (the real
// API never runs; restored afterwards). The mock logs the key, the name argument, the third and fifth arguments and the VALUES behind the two pointer arguments (the type word and the size word:
// stack addresses differ between the two runs), then overwrites both words with scripted data and returns zero about half of the time (else a random non-zero full EAX).
//   LIMIT: the registry API is mocked; the size pointer is the caller's stack slot of a1 in the original and a local in ours (the mock cannot tell, it sees only values).
#include "lab.h"
#include "../../src/engine/FUN_00619470.cpp"

namespace {
uint32_t __stdcall MApi(uint32_t key, uint32_t name, uint32_t res, uint32_t* type, uint32_t data, uint32_t* size) {
    lab::rec(0x0063B008u, nullptr, key, name, res, *type, data, *size);
    *type = lab::ret32();
    *size = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : r;
}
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

LAB_TEST(0x00619470, 95, FUN_00619470) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00619470;
    DwordPatch p0(0x0063B008, (void*)&MApi);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00619470(self, nullptr, a1, a2); });
    }
}
