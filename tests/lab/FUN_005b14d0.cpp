// Differential test: FUN_005b14d0 (0x005B14D0, __thiscall (ZSaveGame* stream), RET 4; EAX = the result of the final stream write). The record list member (this+0x4008) has a MockVT with slot 18
// (`call [vt+0x48]`, one stack argument = &iter, RET 4: 0x005AE270) and slot 20 (`call [vt+0x50]`, one stack argument, RET 4: 0x005AE2D0; entered with EAX = &iter) as NAKED mocks that write all three dwords of the
// 12-byte iterator record (iter[0] = 0 ends the scan) and log values only. The stream is a mock object whose slot 4 (`call [vt+0x10]`, 2 stack arguments (buf, n), RET 8: inferred from operator<<(int)
// 0x0042BDC0, see the source) is a NAKED pass-through that logs n, the BYTES of the buffer (stack addresses differ between the runs) and which EAX identity it was entered with, and returns its entry EAX (a stack
// address is replaced by a sentinel) / only AL replaced / random. The .rdata cell 0x006643DC (0x0042BDC0 = operator<<(int), __thiscall, RET 4) is patched to a logging mock, as in FUN_005cb000. this == 0xFFFFBFF8
// drives the `list == 0` path (straight to the terminator write).
#include "lab.h"
#include "../../src/engine/FUN_005b14d0.cpp"

namespace {
struct DwordPatch14d0 {
    uintptr_t slot; uint32_t old;
    DwordPatch14d0(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch14d0() { memcpy((void*)slot, &old, 4); }
};
uint8_t* g_rec_14d0[4];
uint32_t __cdecl H18_14d0(void* ecxIn, uint32_t a) {
    lab::rec(18, ecxIn);
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H20_14d0(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    lab::rec(20, ecxIn, (uint32_t)(it[0] != 0), (uint32_t)(eaxIn == a));
    return (uint32_t)(uintptr_t)g_rec_14d0[lab::ret32() % 4];
}
uint32_t __cdecl H4_14d0(uint32_t eaxIn, void* ecxIn, uint32_t p, uint32_t n) {
    lab::rec(4, ecxIn, n, (uint32_t)(eaxIn == p) | ((uint32_t)(eaxIn == n) << 1));
    for (uint32_t i = 0; i < n && i < 64; ++i) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p))[i]);
    const uint32_t keep = (eaxIn == p) ? 0xA5A5A5A5u : eaxIn;                    // a stack address is not comparable
    switch (lab::ret32() % 3) {
        case 0: return keep;
        case 1: return (keep & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M18_14d0() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            call H18_14d0
                                            add  esp, 8
                                            ret  4 } }
__declspec(naked) void M20_14d0() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call H20_14d0
                                            add  esp, 12
                                            ret  4 } }
__declspec(naked) void M4_14d0() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push ecx
                                           push eax
                                           call H4_14d0
                                           add  esp, 16
                                           ret  8 } }
} // namespace

LAB_TEST(0x005B14D0, 190, FUN_005b14d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    DwordPatch14d0 pw(0x006643DC, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    const Fn original = (Fn)0x005B14D0;
    alignas(16) static uint8_t self[0x4100];
    alignas(16) uint8_t strm[0x20];
    alignas(16) uint8_t recs[4][0x40];
    lab::MockVT vtL, vtS;
    vtL.set(18, (void*)&M18_14d0);
    vtL.set(20, (void*)&M20_14d0);
    vtS.set(4, (void*)&M4_14d0);
    for (int k = 0; k < 4; ++k) g_rec_14d0[k] = recs[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int k = 0; k < 4; ++k) sc.add(recs[k], sizeof recs[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::putp(self, 0x4008, vtL.slot);
        lab::putp(strm, 0, vtS.slot);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, recs[k], sizeof recs[k]);
            lab::put32(recs[k], 0, c.rng.below(17));
            lab::put32(recs[k], 8, c.rng.below(17));
            lab::put32(recs[k], 4, c.rng.below(4) == 0 ? c.rng.u32() : 0x006997D0u + 20 * c.rng.below(40) + c.rng.below(20));   // indices incl. negative / fractional
        }
        void* thisp = (c.rng.below(10) == 0) ? (void*)(uintptr_t)0xFFFFBFF8u : (void*)self;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(thisp, strm); }, [&] { return h2::impl::FUN_005b14d0(thisp, nullptr, strm); });
    }
}
