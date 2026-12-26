// Differential test: ZBoundDeactivator_Init (0x0054B700) against the original code. __thiscall(this, a1, a2), RET 8 (both unused). this->0x6E holds a geometry mock object whose
// virtual slot 29 (RET 4: &v) is a NAKED EAX pass-through: it logs the receiver, its entry EAX and the three dwords of the local vector it is handed (they must be zero), then overwrites
// all 12 bytes (R2: the real callee may write the whole local) and sometimes returns the EAX it was entered with (= the receiver's vtable pointer in the original), sometimes writes only AL,
// sometimes a full random EAX. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/ZBoundDeactivator_Init.cpp"

namespace {
uint32_t __cdecl H29(void* self, uint32_t eaxIn, const uint32_t* a) {
    uint32_t* v = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[0]));
    lab::rec(29, self, eaxIn, v[0], v[1], v[2]);
    const uint32_t r = lab::ret32();
    v[0] = lab::ret32(); v[1] = lab::ret32(); v[2] = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M29() {              // __thiscall, one stack argument (RET 4)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H29
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0054B700, 46, ZBoundDeactivator_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054B700;
    lab::MockVT vt;
    vt.set(29, (void*)&M29);
    alignas(16) uint8_t self[0x90], geom[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::putp(self, 0x6E, geom);
        lab::putp(geom, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZBoundDeactivator_Init(self, nullptr, a1, a2); });
    }
}
