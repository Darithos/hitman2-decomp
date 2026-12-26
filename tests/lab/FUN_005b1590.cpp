// Differential test: FUN_005b1590 (0x005B1590, __thiscall (ZLoadGame* stream), RET 4; EAX = 0xFFFFFFFF always). The object has a MockVT with slot 3 (`call [vt+0xC]`, no stack argument: 0x005B1360 plain RET)
// and its list member (this+0x4008) a MockVT with slot 1 (`call [vt+4]`, one stack argument = the record, RET 4: 0x005ADEC0). The stream is a mock object whose slot 6 (`call [vt+0x18]`, 2 stack arguments (buf, n),
// RET 8: inferred from operator>>(int*) 0x0042BDE0, see the source) alternates: even calls are the size reads (the mock writes -1 or a small size into the 4-byte local), odd calls read n bytes of scripted data
// into the record (stack addresses are never logged). The .rdata cell 0x006643E0 (0x0042BDE0, __thiscall RET 4) is patched to a mock that writes a scripted index into its argument and logs by value. 0x005B07F0
// (__thiscall, 2 stack arguments, RET 8, site 0x005B15CF) returns a scripted pool offset and logs ECX + both arguments. The whole pool block is compared. The call counter resets before each run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1590.cpp"

namespace {
struct DwordPatch1590 {
    uintptr_t slot; uint32_t old;
    DwordPatch1590(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch1590() { memcpy((void*)slot, &old, 4); }
};
int g_rd_1590 = 0;
uint32_t __cdecl H6_1590(void* ecxIn, uint32_t p, uint32_t n) {
    lab::rec(6, ecxIn, n);
    const int k = g_rd_1590++;
    uint8_t* b = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    if ((k & 1) == 0) {                                  // a size read: the 4-byte local
        const uint32_t r = lab::ret32();
        const uint32_t v = (k >= 10 || r % 4 == 0) ? 0xFFFFFFFFu : (r >> 4) % 0x21;
        std::memcpy(b, &v, 4);
    } else {
        for (uint32_t i = 0; i < n; ++i) b[i] = (uint8_t)lab::ret32();
    }
    return lab::ret32();
}
__declspec(naked) void M6_1590() { __asm { push dword ptr [esp + 8]
                                           push dword ptr [esp + 8]
                                           push ecx
                                           call H6_1590
                                           add  esp, 12
                                           ret  8 } }
uint32_t __fastcall MRI_1590(void* self, void*, uint32_t* p) {        // operator>>(int*): __thiscall, 1 stack arg, RET 4
    lab::rec(0x0042BDE0, self);
    *p = lab::ret32() % 40;
    return (uint32_t)(uintptr_t)self;
}
uint32_t __fastcall M07F0_1590(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B07F0, self, a, b);
    return (lab::ret32() % 64) * 4;
}
} // namespace

LAB_TEST(0x005B1590, 163, FUN_005b1590) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    DwordPatch1590 pr(0x006643E0, (void*)&MRI_1590);
    const Fn original = (Fn)0x005B1590;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&M07F0_1590);
    cm.sites({0x005B15CF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x4100];
    alignas(16) uint8_t strm[0x20];
    alignas(16) uint8_t pool[0x400];
    lab::MockVT vtSelf, vtList, vtStrm;
    vtSelf.set(3, (void*)&lab::MockU32<3>::fn);
    vtList.set(1, (void*)&lab::MockU32<1, void*>::fn);
    vtStrm.set(6, (void*)&M6_1590);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x4008, vtList.slot);
        lab::putp(self, 0x4004, pool);
        lab::putp(strm, 0, vtStrm.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { g_rd_1590 = 0; return original(self, strm); }, [&] { g_rd_1590 = 0; return h2::impl::FUN_005b1590(self, nullptr, strm); });
    }
}
