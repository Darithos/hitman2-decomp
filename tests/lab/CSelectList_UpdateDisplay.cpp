// Differential test: CSelectList_UpdateDisplay (0x00559FF0, CSelectList::UpdateDisplay(), __thiscall, no stack argument, plain RET) against the
// original. Every call is virtual; every mock is a NAKED stub that logs its id, ECX, the stack arguments it pops and (for the three preloaded calls
// below) its entry EAX (the float
// arguments the original builds with x87 code are logged as raw bits), returns a scripted EAX or its entry EAX (pass-through: the EAX preloads of
// this->vf52 / vf53 and this[0x9E].vf5 are compared) and pops exactly what the real callee pops:
//   this (vtable `vtT`): vf22 (+0x58, 1: 0x0042C2B0 RET 4), vf11 (+0x2C, 0: 0x00559550 RET), vf52 (+0xD0, 0: 0x0055A5F0 RET; the returned EAX),
//     vf53 (+0xD4, 1: 0x0055A960 RET 4; returns its entry EAX (the vtable) or a pointer to a zero / non-zero byte).
//   this[0x9E] (embedded LINKREFTAB, vtable `vtC`): vf5 (+0x14, 0: the row count n: -1..8 or its entry EAX).
//   A = this[0xFA], B = this[0xFE], C = this[0x102], items this[0x86 + 4 i] (vtable `vtI`; receiver unknown: geometry objects resolved by
//     0x00424330 in the constructor; pop counts from the original's frame (rules (az) / (bg)): vf48 (+0xC0, 1: the trailing loops at 0x0055A460 /
//     0x0055A5C0 repeat it a data-dependent number of times between the same frame offsets), vf145 (+0x244, 3: vf145 + vf48 pop 4 between the
//     [esp+0x10] reads at 0x0055A398 and 0x0055A427), vf53 1 (own RET 4) so vf149 (+0x254) 1 ([esp+0x14] at 0x0055A354), vf151 (+0x25C) 0 and
//     vf143 (+0x23C) 1 (the two loop-2 paths to the [esp+0x10] read at 0x0055A4F1 differ by one pushed dword), vf139 (+0x22C) 1 (vf139 + vf143 pop
//     2 before 0x0055A398), vf148 (+0x250, 2: each A / B pair pops 4 before the epilogue; same slot, same family: 2 each, sum evidence only).
// Paths: this[0x124] (0x72 vs 0.6f: exactly equal, NaN, just below, just above, random), this[0x127] / [0x12B] with n = 0, 1, 2, 3, > 3, negative,
// > this[0x106]; this[0x12C] / [0x12E] (scrolling vs static list), this[0x129] / [0x12D], the scroll counter this[0xDA] in -2..2 with this[0xCE] /
// this[0xD2] at their wrap values, the highlighted row (this[0xD6] == (this[0xD2] + i) % n), this[0x128], this[0xCA] bit 1, this[0x106] -1..6
// (the item array this[0x86..0x9D] holds 6 pointers). Run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "../../src/engine/CSelectList_UpdateDisplay.cpp"

namespace {
uint8_t* uwo2_Z = nullptr;      // a zero byte
uint8_t* uwo2_NZ = nullptr;     // a non-zero byte

uint32_t uwo2_Pass(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl uwo2_H(uint32_t id, uint32_t n, uint32_t eaxIn, uint32_t ecxIn, const uint32_t* a) {
    auto& L = lab::g_env.log;
    L.push_back(id);
    L.push_back(ecxIn);
    if (id == 1052 || id == 1053 || id == 2005) L.push_back(eaxIn);  // the preloaded EAX (callee-EAX rule); elsewhere the result is ignored
    for (uint32_t i = 0; i < n; ++i) L.push_back(a[i]);
    const uint32_t r = lab::ret32();
    switch (id) {
        case 1053:                                                    // this->vf53: entry EAX (the vtable, readable) / "" / "x"
            return (r % 3 == 0) ? eaxIn : (r % 3 == 1) ? (uint32_t)(uintptr_t)uwo2_Z : (uint32_t)(uintptr_t)uwo2_NZ;
        case 2005:                                                    // this[0x9E].vf5: the row count
            if (r % 9 == 0) return eaxIn;
            return (uint32_t)((int32_t)((r >> 4) % 10) - 1);          // -1..8
        default: return uwo2_Pass(eaxIn);
    }
}
// NAME: stub; ID: log id; N = P: logged and popped argument dwords (RET 4*N)
#define UWO2_STUB(NAME, ID, N)                                                                                    \
    __declspec(naked) void NAME() {                                                                                \
        __asm lea edx, [esp + 4] __asm push edx __asm push ecx __asm push eax __asm push N __asm push ID              \
        __asm call uwo2_H __asm add esp, 20 __asm ret N * 4                                                         \
    }
UWO2_STUB(uwo2_T22, 1022, 1)
UWO2_STUB(uwo2_T11, 1011, 0)
UWO2_STUB(uwo2_T52, 1052, 0)
UWO2_STUB(uwo2_T53, 1053, 1)
UWO2_STUB(uwo2_C5, 2005, 0)
UWO2_STUB(uwo2_I48, 48, 1)
UWO2_STUB(uwo2_I145, 145, 3)
UWO2_STUB(uwo2_I148, 148, 2)
UWO2_STUB(uwo2_I149, 149, 1)
UWO2_STUB(uwo2_I139, 139, 1)
UWO2_STUB(uwo2_I143, 143, 1)
UWO2_STUB(uwo2_I151, 151, 0)

uint32_t uwo2_F72(lab::Rng& rng, uint32_t r) {
    switch (r % 6) {
        case 0: return 0x3F19999Au;                                   // exactly the constant 0.6f
        case 1: return 0x7FC00000u | (rng.u32() & 0xFFFFu);          // quiet NaN
        case 2: return 0x3F199999u;                                   // just below
        case 3: return 0x3F19999Bu;                                   // just above
        default: return rng.u32();
    }
}
int32_t uwo2_Small(lab::Rng& rng, int32_t lo, int32_t hi) { return lo + (int32_t)(rng.u32() % (uint32_t)(hi - lo + 1)); }
} // namespace

LAB_TEST(0x00559FF0, 1532, CSelectList_UpdateDisplay) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00559FF0;

    alignas(16) static uint8_t ar[0x800];
    static lab::MockVT vtT, vtC, vtI;
    vtT.set(22, (void*)&uwo2_T22);
    vtT.set(11, (void*)&uwo2_T11);
    vtT.set(52, (void*)&uwo2_T52);
    vtT.set(53, (void*)&uwo2_T53);
    vtC.set(5, (void*)&uwo2_C5);
    vtI.set(48, (void*)&uwo2_I48);
    vtI.set(145, (void*)&uwo2_I145);
    vtI.set(148, (void*)&uwo2_I148);
    vtI.set(149, (void*)&uwo2_I149);
    vtI.set(139, (void*)&uwo2_I139);
    vtI.set(143, (void*)&uwo2_I143);
    vtI.set(151, (void*)&uwo2_I151);

    uint8_t* const self = ar + 0x000;          // 0x140 bytes: fields up to this[0x12E]
    uint8_t* obj[9];                           // A, B, C, 6 items
    for (int k = 0; k < 9; ++k) obj[k] = ar + 0x200 + 0x40 * k;
    uwo2_Z = ar + 0x480;
    uwo2_NZ = ar + 0x4C0;

    lab::Scene sc;
    sc.add(ar, sizeof ar);

    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, ar, sizeof ar);
        const uint32_t r = c.rng.u32();
        const uint32_t q = c.rng.u32();
        lab::putp(self, 0, vtT.slot);
        lab::putp(self, 0x9E, vtC.slot);
        for (int k = 0; k < 9; ++k) lab::putp(obj[k], 0, vtI.slot);
        lab::putp(self, 0xFA, obj[0]);
        lab::putp(self, 0xFE, obj[1]);
        lab::putp(self, 0x102, obj[2]);
        for (int k = 0; k < 6; ++k) lab::putp(self, 0x86 + 4 * k, obj[3 + (k + (r >> 28)) % 6]);
        uwo2_Z[0] = 0;
        uwo2_NZ[0] = (uint8_t)(c.rng.u32() | 1u);
        auto flag = [&](int bit, int odds) { return ((q >> bit) % (uint32_t)odds != 0) ? (uint8_t)(c.rng.u32() | 1u) : (uint8_t)0; };
        self[0x124] = flag(0, 2);
        lab::put32(self, 0x72, uwo2_F72(c.rng, r));
        self[0x127] = flag(1, 3);
        self[0x12B] = flag(3, 3);
        self[0x12C] = flag(5, 4);
        self[0x12E] = ((q >> 7) % 4 == 0) ? (uint8_t)(c.rng.u32() | 1u) : 0;
        self[0x129] = flag(9, 2);
        self[0x12D] = flag(10, 3);
        self[0x128] = flag(12, 2);
        self[0xCA] = (uint8_t)c.rng.u32();
        const int32_t cnt = ((r >> 3) % 8 == 0) ? -1 : uwo2_Small(c.rng, 0, 6);
        lab::put32(self, 0x106, (uint32_t)cnt);
        lab::put32(self, 0xC6, (uint32_t)(((r >> 6) % 5 == 0) ? c.rng.u32() : (uint32_t)uwo2_Small(c.rng, 0, 40)));
        lab::put32(self, 0xDA, (uint32_t)uwo2_Small(c.rng, -2, 2));
        const int32_t nGuess = uwo2_Small(c.rng, 1, 6);              // the wrap values of this[0xCE] / this[0xD2]
        switch ((r >> 9) % 4) {
            case 0: lab::put32(self, 0xCE, 0); break;
            case 1: lab::put32(self, 0xCE, (uint32_t)(cnt - 1)); break;
            case 2: lab::put32(self, 0xCE, (uint32_t)uwo2_Small(c.rng, 0, 6)); break;
            default: break;
        }
        switch ((r >> 11) % 4) {
            case 0: lab::put32(self, 0xD2, 0); break;
            case 1: lab::put32(self, 0xD2, (uint32_t)(nGuess - 1)); break;
            case 2: lab::put32(self, 0xD2, (uint32_t)uwo2_Small(c.rng, -2, 8)); break;
            default: break;
        }
        lab::put32(self, 0xD6, (uint32_t)(((r >> 13) % 4 == 0) ? c.rng.u32() : (uint32_t)uwo2_Small(c.rng, 0, 5)));
        if ((r >> 15) % 3 == 0) lab::put32(self, 0x7A, 0x7FC00000u | (c.rng.u32() & 0xFFFFu));          // NaN x
        else if ((r >> 15) % 3 == 1) lab::put32(self, 0x7A, 0x41600000u);                               // 14.0f
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr); },
                  [&] { return h2::impl::CSelectList_UpdateDisplay(self, nullptr); });
    }
}
