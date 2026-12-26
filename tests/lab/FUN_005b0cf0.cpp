// Differential test: FUN_005b0cf0 (0x005B0CF0, __thiscall (name, dst), RET 8) against the original code.
//  * this = a mock object; slot 44 (call [vtable+0xB0], two stack args, RET 8) = MockPtr returning null or the record block (g_retPtrs {nullptr, rec}).
//  * recb block: +0 offset of the payload (0..8), +4 pointer to a type block, +8 byte count n (0..48), payload at recb + off + 0xC; the type block's flag byte (+0x10) is random so
//    the 0x02 bit is clear about half of the time (-> diagnostic call).
//  * the diagnostic call goes through g_pSysCom (0x006A8C5C, pointer global; the original reads it through the .rdata constant 0x006643D0): a mock object whose slot 9 is a naked
//    __cdecl mock (object, 0x00699938, name) logging ECX (its vtable) and EAX (the object) and returning its entry EAX or a random value (the result is ignored by the function).
//  * dst = a separate 0x80-byte block that receives the copy (dwords, then n&3 bytes).
#include "lab.h"
#include "../../src/engine/FUN_005b0cf0.cpp"

namespace {
uint32_t __cdecl HDbg_005b0cf0(uint32_t eaxIn, uint32_t ecxIn, uint32_t obj, uint32_t a1, uint32_t a2) {
    lab::rec(0xD9u, nullptr, eaxIn, ecxIn, obj, a1, a2);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MDbg_005b0cf0() {     // __cdecl (object, a1, a2), ECX = vtable, EAX = object
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call HDbg_005b0cf0
        add  esp, 20
        ret
    }
}
} // namespace

LAB_TEST(0x005B0CF0, 97, FUN_005b0cf0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x005B0CF0;
    lab::MockVT vt, dvt;
    vt.set(44, (void*)&lab::MockPtr<44, uint32_t, uint32_t>::fn);
    dvt.set(9, (void*)&MDbg_005b0cf0);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recb[0x80];
    alignas(16) uint8_t ty[0x40];
    alignas(16) uint8_t dst[0x80];
    alignas(16) uint8_t dbg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recb, sizeof recb);
    sc.add(ty, sizeof ty);
    sc.add(dst, sizeof dst);
    sc.add(dbg, sizeof dbg);
    sc.globalPtr(0x006A8C5C, dbg, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recb, sizeof recb);
        lab::fill(c.rng, ty, sizeof ty);
        lab::fill(c.rng, dst, sizeof dst);
        lab::fill(c.rng, dbg, sizeof dbg);
        lab::putp(self, 0, vt.slot);
        lab::putp(dbg, 0, dvt.slot);
        lab::put32(recb, 0, c.rng.below(9));
        lab::putp(recb, 4, ty);
        lab::put32(recb, 8, c.rng.below(49));
        lab::g_retPtrs.clear();
        lab::g_retPtrs.push_back(nullptr);
        lab::g_retPtrs.push_back(recb);
        lab::g_retPtrs.push_back(recb);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, dst); }, [&] { return h2::impl::FUN_005b0cf0(self, nullptr, name, dst); });
    }
}
