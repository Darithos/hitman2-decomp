// Differential test: FUN_00504e50 (0x00504E50, thiscall, ONE stack argument, RET 4). target == 0 (a quarter of the iterations) returns 0 and calls nothing. Otherwise: `this` slot 9 (no stack
// argument) returns an owner block `o` whose field +8 is a random value passed to 0x005BF190 (site 0x00504E6A, returns the object `e`), `this` slot 33 (two stack arguments: the out-buffer
// pointers) and `e` slot 38 (two stack arguments) and 0x00441320 (site 0x00504EAC, SIX stack arguments, RET 24, ECX = e). Stack addresses differ between the original and the reimplementation, so
// no mock logs a pointer VALUE: the slot-33 mock FILLS both out-buffers (the whole 0x30-byte region: B = frame+0, 12 bytes; A = frame+0x0C, 36 bytes) with scripted bytes, and the slot-38 and
// 0x00441320 mocks log the buffers' CONTENTS (so a wrong pointer or order shows) plus the non-pointer arguments. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00504e50.cpp"

namespace {
uint8_t* g_e = nullptr;
void* __fastcall M5BF190(void* ecx, void*) { lab::rec(0x005BF190u, ecx); return g_e; }
void fillBuf(uint8_t* p, size_t n) {
    for (size_t i = 0; i + 4 <= n; i += 4) { const uint32_t v = lab::ret32(); std::memcpy(p + i, &v, 4); }
}
uint32_t __fastcall M33(void* self, void*, uint8_t* A, uint8_t* B) {
    fillBuf(B, 12);
    fillBuf(A, 36);
    lab::rec(33, self);
    return lab::ret32();
}
void logBufs(uint32_t slot, void* self, const uint8_t* A, const uint8_t* B) {
    uint32_t w[12];
    std::memcpy(w, B, 12);
    std::memcpy(w + 3, A, 36);
    lab::rec(slot, self, w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], w[8], w[9], w[10], w[11]);
}
uint32_t __fastcall M38(void* self, void*, uint8_t* A, uint8_t* B) { logBufs(38, self, A, B); return lab::ret32(); }
uint32_t __fastcall M1320(void* self, void*, uint8_t* A, uint8_t* B, uint32_t t, uint32_t z1, uint32_t z2, uint32_t z3) {
    logBufs(0x00441320, self, A, B);
    lab::rec(0x00441321, nullptr, t, z1, z2, z3);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00504E50, 106, FUN_00504e50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00504E50;
    lab::CallMocks cm;
    cm.mock(0x005BF190, (void*)&M5BF190);
    cm.mock(0x00441320, (void*)&M1320);
    cm.sites({0x00504E6A, 0x00504EAC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t o[0x40];
    alignas(16) uint8_t e[0x100];
    g_e = e;
    lab::MockVT vtS, vtE;
    vtS.set(9, (void*)&lab::MockPtr<9>::fn);
    vtS.set(33, (void*)&M33);
    vtE.set(38, (void*)&M38);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(e, sizeof e);
    lab::g_retPtrs = {o};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, e, sizeof e);
        lab::putp(self, 0, vtS.slot);
        lab::putp(e, 0, vtE.slot);
        const uint32_t target = (i % 4 == 0) ? 0u : c.rng.u32() | 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target); }, [&] { return h2::impl::FUN_00504e50(self, nullptr, target); });
    }
    lab::g_retPtrs.clear();
}
