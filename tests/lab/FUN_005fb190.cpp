// Differential test: FUN_005fb190 (0x005FB190): `mov eax,[ecx+0x286] ; push 0 ; push eax ; call [0x63B074] ; neg eax ; sbb al,al ; inc al ; ret`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B074 (in the lab's private copy of the image) with a __stdcall
//   mock of two arguments (RET 8) that logs both and returns 0 / 1 / 0x102 / a random value; that checks the right IAT slot, the argument order (handle, 0), the call, the argument
//   pop count and the transform of the result into EAX: ((0 - r) & 0xFFFFFF00) | (r == 0), compared in full. It does NOT check what the real API does.
#include "lab.h"
#include "../../src/engine/FUN_005fb190.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h, uint32_t t) {
    lab::rec(0x0063B074u, nullptr, h, t);
    switch (lab::ret32() % 5) {
        case 0: return 0u;
        case 1: return 1u;
        case 2: return 0x102u;
        case 3: return 0xFFFFFFFFu;
        default: return lab::ret32();
    }
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005FB190, 22, FUN_005fb190) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB190;
    IatPatch patch(0x0063B074, (void*)&MockApi);
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb190(self, nullptr); });
    }
}
