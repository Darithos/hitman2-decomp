// Differential test: ZMovementBaseMove_CalcNewSpeed (0x00458880). The flag word owner->0x440 is random (every bit 50%), so all branch combinations are driven.
// this->vf24 (slot 24, no args) returns a mock object whose vf1 (slot 1, one arg) returns null or a record block; the initial this->0x1C is null, a record block or a
// pointer into `self`. vsetlen 0x005C1F70 (site 0x00458B97, thiscall RET 4) is a naked pass-through mock: it logs ECX, its ENTRY EAX and the length argument and returns
// its entry EAX, or its entry EAX's upper 16 bits with a scripted low word (as the real `fnstsw ax` does), so the preload thunk is checked.
// The vectors are random bit patterns (NaNs included): both sides execute the same x87 instructions. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMovementBaseMove_CalcNewSpeed.cpp"

namespace {
void* g_uoc_8880_obj = nullptr;
// this->vf24 (no args): always the mock object, so its vf1 can be called.
void* __fastcall uoc_8880_Vf24(void* self, void*) {
    lab::rec(24, self);
    return g_uoc_8880_obj;
}
uint32_t __fastcall uoc_8880_SetLenImpl(void* ecx, uint32_t eaxIn, uint32_t len) {
    lab::rec(0x005C1F70, ecx, eaxIn, len);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((eaxIn & 0xFFFF0000u) | (r >> 16));
}
__declspec(naked) void uoc_8880_SetLen() {
    __asm {
        mov  edx, eax
        jmp  uoc_8880_SetLenImpl
    }
}
} // namespace

LAB_TEST(0x00458880, 804, ZMovementBaseMove_CalcNewSpeed) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*, void*);
    const Fn original = (Fn)0x00458880;
    lab::CallMocks cm;
    cm.mock(0x005C1F70, (void*)&uoc_8880_SetLen);
    cm.sites({0x00458B97});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) static uint8_t self[0x400];
    alignas(16) static uint8_t owner[0x460];
    alignas(16) static uint8_t obj[0x20];
    alignas(16) static uint8_t recb[0x20];
    alignas(16) uint8_t a[0x30];
    alignas(16) uint8_t b[0x10];
    alignas(16) uint8_t speed[0x10];
    alignas(16) uint8_t rot[0x10];
    lab::MockVT vtSelf, vtObj;
    g_uoc_8880_obj = obj;
    vtSelf.set(24, (void*)&uoc_8880_Vf24);
    vtObj.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(obj, sizeof obj);
    sc.add(recb, sizeof recb);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    sc.add(speed, sizeof speed);
    sc.add(rot, sizeof rot);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, recb, sizeof recb);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, speed, sizeof speed);
        lab::fill(c.rng, rot, sizeof rot);
        for (int k = 0; k < 9; ++k) if (c.rng.below(3) == 0) lab::put32(a, 4 * k, lab::specialF32(c.rng));
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 4, owner);
        lab::putp(obj, 0, vtObj.slot);
        const uint32_t m = c.rng.below(3);
        if (m == 0) lab::put32(self, 0x1C, 0);
        else if (m == 1) lab::putp(self, 0x1C, recb);
        else lab::putp(self, 0x1C, self + 0x100);
        if (c.rng.below(4) == 0) lab::put32(owner, 0x440, lab::get32(owner, 0x440) & ~0x1Bu);   // no vf1 call at all
        lab::g_retPtrs.clear();
        lab::g_retPtrs.push_back(recb);
        lab::g_retPtrs.push_back(nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, speed, rot); },
                  [&] { return h2::impl::ZMovementBaseMove_CalcNewSpeed(self, nullptr, (float*)a, (const float*)b, (float*)speed, (float*)rot); });
    }
}
