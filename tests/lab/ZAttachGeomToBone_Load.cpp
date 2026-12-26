// Differential test: ZAttachGeomToBone_Load (0x004B2AD0, __thiscall, one stack argument = the ZLoadGame stream, RET 4) against the original code. Direct callees (mocked, ECX = the stream):
// 0x0042BDE0 (dword operator>>, RET 4, sites 0x004B2AE8 / 0x004B2B1D / 0x004B2B28 / 0x004B2B33), 0x0042BE20 (byte, site 0x004B2B12), 0x0042BDA0 (word, sites 0x004B2B3E / 0x004B2B49): each
// writes a random value of its width through the destination pointer. The pointer is logged as its offset from `this` when it points into `this`, else as a marker (the first call writes into
// the original's stack-argument slot, a local in ours: no stack address is compared). 0x00424330 (RET 4, site 0x004B2AFE): the written ref goes in, random full EAX comes out. The upper
// 24 bits of the LAST result reach EAX (compared in full); post-state includes the cleared bit 6 of this+8 and the unaligned dword at this+0x83.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZAttachGeomToBone_Load.cpp"

namespace {
uint8_t* g_syc_2ad0_self = nullptr;
uint32_t syc_2ad0_norm(uint32_t p) {
    const uint32_t b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syc_2ad0_self));
    return (p - b < 0x100u) ? (0xC0DE0000u + (p - b)) : 0xDEAD0000u;
}
template <class T> uint32_t syc_2ad0_put(uint32_t dest) {
    const T v = static_cast<T>(lab::ret32());
    std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(dest)), &v, sizeof v);
    return lab::ret32();
}
uint32_t __fastcall syc_2ad0_Dw(void* self, void*, uint32_t dest) { lab::rec(0x0042BDE0, self, syc_2ad0_norm(dest)); return syc_2ad0_put<uint32_t>(dest); }
uint32_t __fastcall syc_2ad0_By(void* self, void*, uint32_t dest) { lab::rec(0x0042BE20, self, syc_2ad0_norm(dest)); return syc_2ad0_put<uint8_t>(dest); }
uint32_t __fastcall syc_2ad0_Wd(void* self, void*, uint32_t dest) { lab::rec(0x0042BDA0, self, syc_2ad0_norm(dest)); return syc_2ad0_put<uint16_t>(dest); }
} // namespace

LAB_TEST(0x004B2AD0, 133, ZAttachGeomToBone_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B2AD0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&syc_2ad0_Dw);
    cm.mock(0x0042BE20, (void*)&syc_2ad0_By);
    cm.mock(0x0042BDA0, (void*)&syc_2ad0_Wd);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004B2AE8, 0x004B2AFE, 0x004B2B12, 0x004B2B1D, 0x004B2B28, 0x004B2B33, 0x004B2B3E, 0x004B2B49});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    g_syc_2ad0_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZAttachGeomToBone_Load(self, nullptr, stream); });
    }
}
