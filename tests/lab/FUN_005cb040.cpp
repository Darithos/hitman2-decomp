// Differential test: FUN_005cb040 (0x005CB040) against the original code (__thiscall, one stack argument, RET 4): reads three fields of this from a stream through two function-pointer dwords in
// .rdata: 0x006643FC (called twice with &this[0xB8] and &this[0xBD], loaded ONCE into EBX at entry) and 0x0066440C (loaded at its call, &this[0xBC]).
//   LIMIT: the real targets (0x0042BDE0 / 0x0042BE20, thiscall RET 4, which return their ECX = the stream) never run: the lab patches the two .rdata dwords (in its private copy of the image)
//   with mocks of the same convention (__fastcall(stream, edx, dst), pops 4) that write scripted bytes (4 resp. 1) through the destination pointer, log (stream, dst) and return a random full EAX;
//   the dwords are restored afterwards. That checks the destination pointers, the call order and widths seen by the mock, the post-state of the block and that the last EAX is returned in full.
#include "lab.h"
#include "../../src/engine/FUN_005cb040.cpp"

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
uint32_t __fastcall MockRead32(void* stream, void*, uint32_t* dst) {
    lab::rec(0x006643FCu, stream, dst);
    *dst = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MockRead8(void* stream, void*, uint8_t* dst) {
    lab::rec(0x0066440Cu, stream, dst);
    *dst = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005CB040, 58, FUN_005cb040) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CB040;
    DwordPatch p0(0x006643FC, (void*)&MockRead32);
    DwordPatch p1(0x0066440C, (void*)&MockRead8);
    alignas(16) uint8_t self[0x100], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_005cb040(self, nullptr, stream); });
    }
}
