// Differential test: FUN_005b1bc0 (0x005B1BC0, __thiscall (ZLoadGame* stream), RET 4; EAX = the result of the last stream read). The object has a MockVT with slot 3 (`call [vt+0xC]`, no stack argument: 0x005B1360
// plain RET). The stream is a mock object whose slot 6 (`call [vt+0x18]`, 2 stack arguments (buf, n), RET 8: inferred from operator>>(int*) 0x0042BDE0, see the source) alternates: even calls are the size reads
// (NAKED pass-through: the mock writes -1 or a size 8..0x30 into the 4-byte local, logs which EAX identity it was entered with (buffer pointer / vtable pointer; a stack address is replaced by a sentinel) and returns
// its entry EAX / only AL replaced / random); odd calls read n bytes of scripted data into the alloca'd record (stack addresses are never logged). The .rdata cell 0x006643E0 (0x0042BDE0, __thiscall RET 4) is
// patched to a mock that writes a scripted index and logs by value. 0x005B1CC0 (__thiscall, 1 stack argument = the stack record, RET 4, site 0x005B1C28) logs ECX and the first 8 bytes of the record by value.
// 0x005A1750 (the alloca probe) runs for real in the original. The call counter resets before each run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1bc0.cpp"

namespace {
struct DwordPatch1bc0 {
    uintptr_t slot; uint32_t old;
    DwordPatch1bc0(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch1bc0() { memcpy((void*)slot, &old, 4); }
};
int g_rd_1bc0 = 0;
uint32_t __cdecl H6_1bc0(uint32_t eaxIn, void* ecxIn, uint32_t p, uint32_t n) {
    const int k = g_rd_1bc0++;
    uint8_t* b = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    if ((k & 1) == 0) {                                  // a size read: the 4-byte local
        uint32_t vtp; std::memcpy(&vtp, ecxIn, 4);
        lab::rec(6, ecxIn, n, (uint32_t)(eaxIn == p) | ((uint32_t)(eaxIn == vtp) << 1));
        const uint32_t r = lab::ret32();
        const uint32_t v = (k >= 10 || r % 4 == 0) ? 0xFFFFFFFFu : 8 + ((r >> 4) % 0x29);
        std::memcpy(b, &v, 4);
        const uint32_t keep = (eaxIn == p) ? 0xA5A5A5A5u : eaxIn;
        switch (lab::ret32() % 3) {
            case 0: return keep;
            case 1: return (keep & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
            default: return lab::ret32();
        }
    }
    lab::rec(6, ecxIn, n);
    for (uint32_t i = 0; i < n; ++i) b[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
__declspec(naked) void M6_1bc0() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push ecx
                                           push eax
                                           call H6_1bc0
                                           add  esp, 16
                                           ret  8 } }
uint32_t __fastcall MRI_1bc0(void* self, void*, uint32_t* p) {        // operator>>(int*): __thiscall, 1 stack arg, RET 4
    lab::rec(0x0042BDE0, self);
    *p = lab::ret32() % 40;
    return (uint32_t)(uintptr_t)self;
}
uint32_t __fastcall M1cc0_1bc0(void* self, void*, const uint8_t* rec) {   // 0x005B1CC0: __thiscall, 1 stack arg (the stack record), RET 4
    lab::rec(0x005B1CC0, self);
    for (int i = 0; i < 8; ++i) lab::g_env.log.push_back(rec[i]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B1BC0, 142, FUN_005b1bc0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    DwordPatch1bc0 pr(0x006643E0, (void*)&MRI_1bc0);
    const Fn original = (Fn)0x005B1BC0;
    lab::CallMocks cm;
    cm.mock(0x005B1CC0, (void*)&M1cc0_1bc0);
    cm.sites({0x005B1C28});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t strm[0x20];
    lab::MockVT vtSelf, vtStrm;
    vtSelf.set(3, (void*)&lab::MockU32<3>::fn);
    vtStrm.set(6, (void*)&M6_1bc0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(strm, 0, vtStrm.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { g_rd_1bc0 = 0; return original(self, strm); }, [&] { g_rd_1bc0 = 0; return h2::impl::FUN_005b1bc0(self, nullptr, strm); });
    }
}
