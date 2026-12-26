// Differential test: ZBoxPrimitive_vf055 (0x0044BDC0) against the original code, with a mock vtable that logs the local vector by value. The FULL EAX is compared.
//
// Slots 88 (RET 16: 0x2A, a3, a4, o+0x40) and 128 (RET 12: a3, a4, &v) are naked EAX pass-through mocks. Like the real methods (the default stub 0x0047E340 family) they sometimes return
// WITHOUT writing EAX, sometimes write only AL, sometimes a full random EAX. A callee that does not write EAX hands the CALLER's EAX back, and in the original that EAX is
//   at the vf88 call:  o + 0x40 (test memory: compared by value)        at the vf128 call:  &v, the address of the 12-byte stack vector (a stack address, different in the two runs).
// The stack address is replaced by a tag before the comparison: the vf128 mock remembers the vector's address (g_vSeen); an EAX equal to it becomes one constant, and an AL-only
// EAX (the high 24 bits of &v, low byte replaced by a scripted byte) keeps its low byte under another constant (tag(); the 128 mock records which of the three it did). The vector contents are logged by value.
#include "lab.h"
#include "../../src/engine/ZBoxPrimitive_vf055.cpp"

namespace {
uint32_t g_vSeen = 0;                                                // address of the local vector in this run (a stack address)
int g_vKind = -1;                                                    // what the slot-128 mock did: 0 = returned EAX unchanged, 1 = wrote only AL, 2 = wrote a full EAX
uint32_t tag(uint32_t r) {
    if (g_vSeen == 0) return r;
    if (g_vKind == 0 && r == g_vSeen) return 0xB0F0B0F0u;            // the caller's EAX (= &v) came back unchanged
    if (g_vKind == 1 && (r & 0xFFFFFF00u) == (g_vSeen & 0xFFFFFF00u)) return 0xB0F0B000u | (r & 0xFFu);          // &v with only AL replaced
    return r;
}

// slot 88: args = {0x2A, a3, a4, o+0x40}
uint32_t __cdecl H88(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(88, self, a[0], a[1], a[2], a[3]);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M88() {              // __thiscall with 4 stack arguments (RET 16): calls H88(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H88
        add  esp, 12
        ret  16
    }
}
// slot 128: args = {a3, a4, &v}; the vector lives on the caller's stack, so its three floats are logged by value
uint32_t __cdecl H128(void* self, uint32_t eaxIn, const uint32_t* a) {
    const uint32_t* v = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[2]));
    g_vSeen = a[2];
    lab::rec(128, self, a[0], a[1], v[0], v[1], v[2]);
    const uint32_t r = lab::ret32();
    g_vKind = static_cast<int>(r % 3);
    switch (g_vKind) {
        case 0: return eaxIn;                                                  // returns without writing EAX: EAX = &v
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M128() {             // __thiscall with 3 stack arguments (RET 12)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H128
        add  esp, 12
        ret  12
    }
}
} // namespace

LAB_TEST(0x0044BDC0, 163, ZBoxPrimitive_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);   // EAX = this->0x8 (early exit) / the vf88 result / the vf128 result
    const Fn original = (Fn)0x0044BDC0;
    lab::MockVT vt;
    vt.set(88, (void*)&M88);
    vt.set(128, (void*)&M128);
    alignas(16) uint8_t self[0x40], owner[0x60], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x8, owner);
        lab::putp(obj, 0, vt.slot);
        for (unsigned k = 0; k < 3; ++k) {
            if (c.rng.below(3) == 0) lab::put32(owner, 0x40 + 4 * k, lab::specialF32q(c.rng)); else lab::putF(owner, 0x40 + 4 * k, c.rng.f(-50.0f, 50.0f));
            lab::quietF32(owner, 0x40 + 4 * k);
        }
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_vSeen = 0; g_vKind = -1; const uint32_t r = original(self, obj, a2, a3, a4); return tag(r); },
                  [&] { g_vSeen = 0; g_vKind = -1; const uint32_t r = h2::impl::ZBoxPrimitive_vf055(self, nullptr, obj, a2, a3, a4); return tag(r); });
    }
}
