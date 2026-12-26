// Differential test: ZItem_vf085 (0x00473C10) against the original code.
//   * this slots 190 / 189 (no args, results ignored) are plain mocks; this slot 184 (the tail jump `jmp [eax+0x2E0]`) is a NAKED pass-through with the target's real convention (RET 0): half of the
//     time it returns its ENTRY EAX unchanged (like 0x00404C80, a bare RET), so the original's EAX is the vtable pointer `mov eax,[esi]`, and only a reimplementation that preloads EAX the same way
//     matches. Two different vtables for `this` (EAX differs); ECX and the entry EAX are logged.
//   * [this+0x74] / [this+0x78]: sub-objects whose slot 5 (no args) returns zero or non-zero (MockZ): drives all three exits (first non-zero, second non-zero, tail jump). Null never happens in
//     the original (the pointers are dereferenced unchecked), the test never uses null.
#include "lab.h"
#include "../../src/items/ZItem_vf085.cpp"

namespace {
uint32_t __cdecl H184(void* self, uint32_t eaxIn) {
    lab::rec(184u, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock184() {
    __asm {
        push eax
        push ecx
        call H184
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00473C10, 58, ZItem_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00473C10;
    lab::MockVT vtA, vtB, vtC, vtD;
    for (lab::MockVT* v : {&vtA, &vtB}) {
        v->set(190, (void*)&lab::MockU32<190>::fn);
        v->set(189, (void*)&lab::MockU32<189>::fn);
        v->set(184, (void*)&Mock184);
    }
    vtC.set(5, (void*)&lab::MockZ<5>::fn);
    vtD.set(5, (void*)&lab::MockZ<105>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t c74[0x20];
    alignas(16) uint8_t c78[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(c74, sizeof c74);
    sc.add(c78, sizeof c78);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, c74, sizeof c74);
        lab::fill(c.rng, c78, sizeof c78);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(c74, 0, vtC.slot);
        lab::putp(c78, 0, vtD.slot);
        lab::putp(self, 0x74, c74);
        lab::putp(self, 0x78, c78);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItem_vf085(self, nullptr); });
    }
}
