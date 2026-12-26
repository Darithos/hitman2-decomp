// Differential test: FUN_00416ff0 (0x00416FF0, `push [esp+4] ; call [0x0063B238] ; shr eax,15 ; and al,1 ; ret 4`) against the original code.
//   LIMIT: the lab maps the exe with unresolved imports, so the real USER32!GetAsyncKeyState never runs. The IAT dword 0x0063B238 (in the lab's private copy of the image) is
//   patched with a __stdcall mock that logs its argument and returns a scripted full EAX (random, with bit 15 forced set / clear in turns), and restored afterwards. EAX of
//   the function is compared in full (the bits 8..31 that `and al,1` leaves).
// Size 19 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x00417000 (3 bytes); 0x00417003.. is padding.
#include "lab.h"
#include "../../src/engine/FUN_00416ff0.cpp"

namespace {
uint32_t __stdcall F416ff0_MockApi(uint32_t vk) {
    lab::rec(0x0063B238u, nullptr, vk);
    uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: r |= 0x8000u; break;
        case 1: r &= ~0x8000u; break;
        case 2: r &= 0xFFFFu; break;            // the API's usual shape: a SHORT, zero-extended
        default: break;
    }
    return r;
}
struct F416ff0_IatPatch {
    uintptr_t slot; uint32_t old;
    F416ff0_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~F416ff0_IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00416FF0, 19, FUN_00416ff0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00416FF0;
    F416ff0_IatPatch patch(0x0063B238, (void*)&F416ff0_MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        const uint32_t vk = (i & 1) ? c.rng.below(256) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy, vk); }, [&] { return h2::impl::FUN_00416ff0(dummy, nullptr, vk); });
    }
}
