// Differential test: FUN_005b1b10 (0x005B1B10, __thiscall (ZSaveGame* stream), RET 4; EAX = the result of the final stream write). The record pool is a block of variable-size blocks {dword size, byte live flag, record at
// +5}; this[8] = pool pointer, this[0xC] = used bytes. The stream is a mock object whose slot 4 (`call [vt+0x10]`, 2 stack arguments (buf, n), RET 8: inferred from operator<<(int) 0x0042BDC0, see the source)
// is a NAKED pass-through that logs n, the BYTES of the buffer (stack addresses differ between the runs) and which EAX identity (buffer pointer / n / the stream's vtable pointer) it was entered with, and returns
// its entry EAX (a stack address is replaced by a sentinel) / only AL replaced / random. The .rdata cell 0x006643DC (0x0042BDC0 = operator<<(int), __thiscall, RET 4) is patched to a logging mock, as in
// FUN_005cb000. used == 0 drives the `jbe` path (straight to the terminator write); dead blocks (flag 0) drive the skip path.
#include "lab.h"
#include "../../src/engine/FUN_005b1b10.cpp"

namespace {
struct DwordPatch1b10 {
    uintptr_t slot; uint32_t old;
    DwordPatch1b10(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch1b10() { memcpy((void*)slot, &old, 4); }
};
uint32_t __cdecl H4_1b10(uint32_t eaxIn, void* ecxIn, uint32_t p, uint32_t n) {
    uint32_t vtp; std::memcpy(&vtp, ecxIn, 4);
    lab::rec(4, ecxIn, n, (uint32_t)(eaxIn == p) | ((uint32_t)(eaxIn == n) << 1) | ((uint32_t)(eaxIn == vtp) << 2));
    for (uint32_t i = 0; i < n && i < 64; ++i) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p))[i]);
    const uint32_t keep = (eaxIn == p) ? 0xA5A5A5A5u : eaxIn;                    // a stack address is not comparable
    switch (lab::ret32() % 3) {
        case 0: return keep;
        case 1: return (keep & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M4_1b10() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push ecx
                                           push eax
                                           call H4_1b10
                                           add  esp, 16
                                           ret  8 } }
} // namespace

LAB_TEST(0x005B1B10, 166, FUN_005b1b10) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    DwordPatch1b10 pw(0x006643DC, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    const Fn original = (Fn)0x005B1B10;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t strm[0x20];
    alignas(16) uint8_t pool[0x400];
    lab::MockVT vtS;
    vtS.set(4, (void*)&M4_1b10);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(strm, 0, vtS.slot);
        lab::putp(self, 8, pool);
        uint32_t off = 0;
        const uint32_t nblk = c.rng.below(7);
        for (uint32_t k = 0; k < nblk; ++k) {
            const uint32_t hdr = 0x30 + 4 * c.rng.below(5);
            lab::put32(pool, off, hdr);
            pool[off + 4] = c.rng.below(3) == 0 ? 0 : (uint8_t)(1 + c.rng.below(255));
            lab::put32(pool, off + 5, c.rng.below(9));                       // rec[0]
            lab::put32(pool, off + 5 + 8, c.rng.below(9));                   // rec[2]
            lab::put32(pool, off + 5 + 4, c.rng.below(4) == 0 ? c.rng.u32() : 0x006997D0u + 20 * c.rng.below(40) + c.rng.below(20));
            off += hdr;
        }
        lab::put32(self, 0xC, nblk == 0 ? 0u : (c.rng.below(4) == 0 ? off - c.rng.below(0x28) : off));   // used (the loop stops once off >= used)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::FUN_005b1b10(self, nullptr, strm); });
    }
}
