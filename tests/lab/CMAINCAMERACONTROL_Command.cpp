// Differential test: CMAINCAMERACONTROL_Command (0x004C6460), __thiscall, two stack arguments (RET 8), EAX = 0 on every path.
// Mocks: this->vf33 (+0x84, 2 args); the REFTAB at this+0xC1 (its vtable pointer stored at the unaligned this+0xC1): vf1 (+0x04) / vf15 (+0x3C), 1 arg each;
// [this+0x6E]->vf71 (+0x11C, 3 args); g_pSysInterface->vf26 (+0x68, no args) returns the object O whose vf20 (+0x50, 2 args) returns a float in ST0 (stored into this+0x88).
// The command is one of the ten word ids read from the object (or a random word); arg is null / a pointer to a test cell / random; [this+0xAD] is null or a block whose +0x72
// heads a chain of 0..3 nodes (+0 id, +0xC next).
#include "lab.h"
#include "../../src/game/CMAINCAMERACONTROL_Command.cpp"

namespace {
alignas(16) uint8_t cmc_self[0x200], cmc_o71[0x20], cmc_sys[0x80], cmc_o[0x20], cmc_p[0x80], cmc_n[3][0x20], cmc_cell[8];
lab::MockVT cmc_selfvt, cmc_refvt, cmc_o71vt, cmc_sysvt, cmc_ovt;
void* __fastcall cmc_V26(void* self, void*) { lab::rec(26u, self); return cmc_o; }
float __fastcall cmc_V20(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(20u, self, a, b);
    const uint32_t k = lab::ret32();
    if ((k & 3) == 0) { const uint32_t v = lab::specialF32q(lab::g_env.ret); float f; std::memcpy(&f, &v, 4); return f; }
    return lab::retF();
}
} // namespace

LAB_TEST(0x004C6460, 412, CMAINCAMERACONTROL_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C6460;
    cmc_selfvt.set(33, (void*)&lab::MockU32<33u, uint32_t, uint32_t>::fn);
    cmc_refvt.set(1, (void*)&lab::MockU32<1u, uint32_t>::fn);
    cmc_refvt.set(15, (void*)&lab::MockU32<15u, uint32_t>::fn);
    cmc_o71vt.set(71, (void*)&lab::MockU32<71u, uint32_t, uint32_t, uint32_t>::fn);
    cmc_sysvt.set(26, (void*)&cmc_V26);
    cmc_ovt.set(20, (void*)&cmc_V20);
    static const uint32_t offs[] = {0xB9, 0xBB, 0xB7, 0xAB, 0x9B, 0xB3, 0xB5, 0x175, 0xBF};
    lab::Scene sc;
    sc.add(cmc_self, sizeof cmc_self);
    sc.add(cmc_o71, sizeof cmc_o71);
    sc.add(cmc_o, sizeof cmc_o);
    sc.add(cmc_p, sizeof cmc_p);
    for (auto& n : cmc_n) sc.add(n, sizeof n);
    sc.add(cmc_cell, sizeof cmc_cell);
    sc.globalPtr(0x006A8C64, cmc_sys, sizeof cmc_sys);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, cmc_self, sizeof cmc_self);
        lab::fill(c.rng, cmc_o71, sizeof cmc_o71);
        lab::fill(c.rng, cmc_sys, sizeof cmc_sys);
        lab::fill(c.rng, cmc_o, sizeof cmc_o);
        lab::fill(c.rng, cmc_p, sizeof cmc_p);
        for (auto& n : cmc_n) lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, cmc_cell, sizeof cmc_cell);
        lab::putp(cmc_self, 0, cmc_selfvt.slot);
        lab::putp(cmc_self, 0xC1, cmc_refvt.slot);
        lab::putp(cmc_self, 0x6E, cmc_o71);
        lab::putp(cmc_o71, 0, cmc_o71vt.slot);
        lab::putp(cmc_sys, 0, cmc_sysvt.slot);
        lab::putp(cmc_o, 0, cmc_ovt.slot);
        sc.globalPtr(0x006A8C64, cmc_sys, 0);
        // [this+0xAD]: null (1 in 5) or the block P; P+0x72 heads 0..3 nodes
        const uint32_t nn = c.rng.below(4);
        lab::putp(cmc_p, 0x72, nn ? cmc_n[0] : nullptr);
        for (uint32_t k = 0; k < 3; ++k) lab::putp(cmc_n[k], 0xC, (k + 1 < nn) ? cmc_n[k + 1] : nullptr);
        lab::putp(cmc_self, 0xAD, c.rng.below(5) == 0 ? nullptr : cmc_p);
        const uint32_t pick = c.rng.below(11);
        uint32_t cmd = (pick < 9) ? lab::get32(cmc_self, offs[pick]) : c.rng.u32();
        cmd = (cmd & 0xFFFFu) | (c.rng.u32() & 0xFFFF0000u);
        const uint32_t ak = c.rng.below(3);
        const uint32_t arg = ak == 0 ? 0u : ak == 1 ? (uint32_t)(uintptr_t)cmc_cell : (c.rng.u32() | 1u);
        const bool b7 = (cmd & 0xFFFFu) == (lab::get32(cmc_self, 0xB7) & 0xFFFFu);
        const uint32_t useArg = (b7 && ak == 2) ? (uint32_t)(uintptr_t)cmc_cell : arg;   // the B7 path writes through arg
        lab::Both(c, sc, c.rng.u32(), [&] { return original(cmc_self, cmd, useArg); }, [&] { return h2::impl::CMAINCAMERACONTROL_Command(cmc_self, nullptr, cmd, useArg); });
    }
}
