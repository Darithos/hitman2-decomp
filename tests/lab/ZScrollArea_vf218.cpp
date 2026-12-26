// Differential test: ZScrollArea_vf218 (0x004C2830) against the original code. Global fixture: g_pSysInterface (sysif.h) with +0x170C -> M (mock manager, vtable slots 34 and 31).
// Exits: flag at +0xBC == 0 (EAX = v with AL = 0), and the long path. The slot-34 mock (one arg, RET 4) sometimes changes this+0xAC / +0xA8 and re-points sys+0x170C at a second manager (the
// original re-reads all three after the call). The slot-31 mock is NAKED (two stack args: a8, the float; RET 8): it logs the arguments (the float's exact bits: FILD qword of an unsigned value,
// rounded by FSTP), checks that the entry EDX is the vtable pointer, and returns a full EAX, only AL, or its entry EAX unchanged (= this+0xA8 value): the full EAX comparison proves the preload.
// The value v takes boundary values around 2^24 / 2^31 / 2^32 so the unsigned-to-float rounding is driven.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf218.cpp"

namespace {
uint8_t* s_self = nullptr;
uint8_t* s_blk = nullptr;
uint8_t* s_mgr2 = nullptr;
uint32_t __fastcall M34(void* self, void*, uint32_t a8) {
    lab::rec(34, self, a8);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(s_self, 0xAC, lab::ret32());
    if (r & 2) lab::put32(s_self, 0xA8, lab::ret32());
    if (r & 4) lab::put32(s_blk, 0x170C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s_mgr2)));
    return lab::ret32();
}
uint32_t __cdecl H31(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t a8, uint32_t fbits) {
    lab::rec(31, self, a8, fbits, edxIn == *reinterpret_cast<const uint32_t*>(self) ? 1u : 0u);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M31() {                                                     // __thiscall(ecx, 2 stack args), RET 8: H31(ecx, eax, edx, a8, fbits)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call H31
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x004C2830, 110, ZScrollArea_vf218) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                              // EAX in full
    const Fn original = (Fn)0x004C2830;
    lab::MockVT mvt, mvt2;
    mvt.set(34, (void*)&M34);
    mvt.set(31, (void*)&M31);
    mvt2.set(34, (void*)&M34);
    mvt2.set(31, (void*)&M31);
    alignas(16) uint8_t self[0xD0];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t mgr2[0x40];
    lab::SysIf sys;
    s_self = self; s_blk = sys.blk; s_mgr2 = mgr2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sc.add(mgr2, sizeof mgr2);
    sys.declare(sc);
    static const uint32_t kBound[] = {0u, 1u, 0x00FFFFFFu, 0x01000000u, 0x01000001u, 0x01000003u, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0xFFFFFFFFu, 0xFFFFFF80u, 0xFFFFFFC0u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, mgr2, sizeof mgr2);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(mgr2, 0, mvt2.slot);
        lab::putp(sys.blk, 0x170C, mgr);
        if (c.rng.below(4) == 0) self[0xBC] = 0;
        else if (c.rng.below(3) == 0) self[0xBC] = static_cast<uint8_t>(1 + c.rng.below(255));
        const uint32_t v = (c.rng.below(2) == 0) ? kBound[c.rng.below(sizeof kBound / sizeof kBound[0])] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZScrollArea_vf218(self, nullptr, v); });
    }
}
