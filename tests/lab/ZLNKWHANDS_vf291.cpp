// Differential test: ZLNKWHANDS_vf291 (0x00481BA0) against the original code. FULL EAX compared; the original is called through lab::EaxThunk (random caller EAX K, passed as `entryEax`).
// Vtable mocks (all reach EAX or a pointer, so they return scripted values): slot 230 (no args), slot 190 (one arg; its bit 8 zeroes the stack argument a1), slot 311 (returns a pointer or
// null; the pointed-to object's slot 193 takes the address of a 12-byte local that must be zero on entry and is logged BY VALUE, then overwritten with 12 bytes), slot 288 = a NAKED
// EAX-dependent mock (returns its entry EAX untouched, or replaces only AL / AX, or a full random EAX; the entry EAX in the original is the 0x0046FBC0 result).
// Direct calls: 0x0046FC90 (__thiscall, 4 stack args, RET 16) and 0x0046FBC0 (__thiscall, 2 stack args, RET 8; random full EAX) are mocked; 0x0046FE30 (`mov eax,[ecx+0x35] ; test eax,eax ;
// setl al`) runs for real, its operand dword is at +0x2C8 of the object. The x87 compare of a1 against [0x0063B7F0] (0.0f) is driven with 0.0, -0.0 (equal), normal floats, NaNs and
// infinities. Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZLNKWHANDS_vf291.cpp"

namespace {
uint32_t mix(uint32_t eaxIn) {                      // what a callee that may leave EAX alone does
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);          // only AX written
        default: return lab::ret32();                                             // a full write
    }
}
uint32_t __cdecl H288(void* self, uint32_t eaxIn) {
    lab::rec(288, self);
    return mix(eaxIn);
}
__declspec(naked) void M288() {             // __thiscall, no stack arguments (plain RET): H288(ecx, eax)
    __asm {
        push eax
        push ecx
        call H288
        add  esp, 8
        ret
    }
}
// slot 193 of the object returned by slot 311: (ptr to a 12-byte local), RET 4. Logs the 12 bytes by value (the address is a stack address), then fills the 12-byte region.
uint32_t __fastcall M193(void* self, void*, uint32_t* v) {
    lab::rec(193, self, v[0], v[1], v[2]);
    v[0] = lab::ret32();
    v[1] = lab::ret32();
    v[2] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00481BA0, 226, ZLNKWHANDS_vf291) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00481BA0);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::MockVT vt, vtP;
    vt.set(230, (void*)&lab::MockU32<230>::fn);
    vt.set(190, (void*)&lab::MockU32<190, U>::fn);
    vt.set(311, (void*)&lab::MockPtr<311>::fn);
    vt.set(288, (void*)&M288);
    vtP.set(193, (void*)&M193);
    lab::CallMocks cm;
    cm.mock(0x0046FC90, (void*)&lab::MockU32<0x0046FC90, U, U, U, U>::fn);
    cm.mock(0x0046FBC0, (void*)&lab::MockU32<0x0046FBC0, U, U>::fn);
    cm.sites({0x00481C30, 0x00481C4C, 0x00481C75});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x430];
    alignas(16) uint8_t pobj[2][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pobj[0], sizeof pobj[0]);
    sc.add(pobj[1], sizeof pobj[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pobj[0], sizeof pobj[0]);
        lab::fill(c.rng, pobj[1], sizeof pobj[1]);
        lab::putp(pobj[0], 0, vtP.slot);
        lab::putp(pobj[1], 0, vtP.slot);
        lab::g_retPtrs = {nullptr, pobj[0], pobj[1]};
        lab::putp(self, 0, vt.slot);
        self[0x40D] = (c.rng.below(5) == 0) ? (uint8_t)(1 + c.rng.below(255)) : 0;   // non-zero: the early exit
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: a1 = 0x00000000u; break;                                          // equal to 0.0f
            case 1: a1 = 0x80000000u; break;                                          // -0.0f: equal too
            case 2: a1 = lab::specialF32(c.rng); break;                               // NaNs, infinities, denormals, +-1 ...
            default: a1 = c.rng.u32(); break;
        }
        lab::put32(self, 0x2C8, c.rng.u32());                                         // operand of the real 0x0046FE30 ([ecx+0x35], ecx = this+0x293): sign picks AL
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        const uint32_t k = c.rng.u32();                                               // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZLNKWHANDS_vf291(self, k, a1, a2, a3, a4, a5); });
    }
}
