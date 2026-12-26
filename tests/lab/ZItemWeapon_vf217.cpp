// Differential test: ZItemWeapon_vf217 (0x004771B0): jump table (4 entries + the > 3 default), signed clamp, three endings.
//   * `this` has a mock vtable: slot 192 (RET 0) returns 0 about a third of the time (-> return 0), slot 62 (RET 8, args (0x10, 0)) logs, slot 203 (RET 0) returns one of two template objects,
//     slot 85 (RET 0) and slot 182 (RET 4, one arg) are NAKED pass-through mocks: they log ECX/args and return their ENTRY EAX unchanged (or junk). The original's EAX is the vtable pointer at the
//     slot-85 tail jump and the slot-216 result at the slot-182 call, so a missing preload is a MISMATCH;
//   * the template objects' slot 216 (RET 0) is a NAKED pass-through too (the original's EAX at that call is the template pointer; the result is the argument of slot 182);
//   * fields: +0xA7 (mode, covers 0..4, 0xFFFFFFFF, random), +0x96 (capacity: negative, zero, positive, equal to +0x9E), +0x9E, +0xEE (byte flag zero / non-zero).
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf217.cpp"

namespace {
uint32_t __cdecl HPass0(void* self, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, self);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (r >> 24);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H85(void* self, uint32_t eaxIn) { return HPass0(self, eaxIn, 85u); }
uint32_t __cdecl H216(void* self, uint32_t eaxIn) { return HPass0(self, eaxIn, 216u); }
__declspec(naked) void M85() {
    __asm {
        push eax
        push ecx
        call H85
        add  esp, 8
        ret
    }
}
__declspec(naked) void M216() {
    __asm {
        push eax
        push ecx
        call H216
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H182(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(182u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M182() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H182
        add  esp, 12
        ret  4
    }
}
int32_t smallSigned(lab::Rng& r) { return (int32_t)r.below(9) - 3; }
} // namespace

LAB_TEST(0x004771B0, 180, ZItemWeapon_vf217) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004771B0;
    lab::MockVT vtSelf, vtT;
    vtSelf.set(192, (void*)&lab::MockZ<192>::fn);
    vtSelf.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    vtSelf.set(203, (void*)&lab::MockPtr<203>::fn);
    vtSelf.set(85, (void*)&M85);
    vtSelf.set(182, (void*)&M182);
    vtT.set(216, (void*)&M216);
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t tpl[2][0x40];
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(tpl[0]);
    lab::g_retPtrs.push_back(tpl[1]);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tpl[0], sizeof tpl[0]);
    sc.add(tpl[1], sizeof tpl[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tpl[0], sizeof tpl[0]);
        lab::fill(c.rng, tpl[1], sizeof tpl[1]);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(tpl[0], 0, vtT.slot);
        lab::putp(tpl[1], 0, vtT.slot);
        uint32_t mode;
        switch (c.rng.below(8)) {
            case 0: case 1: case 2: case 3: mode = c.rng.below(4); break;
            case 4: mode = 4 + c.rng.below(4); break;
            case 5: mode = 0xFFFFFFFFu - c.rng.below(4); break;
            default: mode = c.rng.u32(); break;
        }
        lab::put32(self, 0xA7, mode);
        const int32_t cap = (c.rng.below(5) == 0) ? (int32_t)c.rng.u32() : smallSigned(c.rng);
        lab::put32(self, 0x96, (uint32_t)cap);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x9E, (uint32_t)cap); break;                       // equal
            case 1: lab::put32(self, 0x9E, (uint32_t)smallSigned(c.rng)); break;
            default: break;                                                              // random
        }
        lab::put32(self, 0xEE, 0);
        if (c.rng.coin()) lab::put32(self, 0xEE, c.rng.u32() | 1u);                    // flag byte non-zero (high bytes random too)
        if (c.rng.below(4) == 0) self[0xEE] = 0;                                         // byte zero but the neighbours (0xEF..) random: only the byte counts
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf217(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
