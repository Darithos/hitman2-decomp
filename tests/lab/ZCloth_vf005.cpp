// Differential test: ZCloth_vf005 (0x00435D90) against the original code. Lab v2 + global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the helper object is sys+0x98).
// Direct calls mocked: 0x0043BBF0 (__thiscall, RET 4: AL random, so the early return is driven; upper EAX bytes random), 0x0042BDC0 (operator<<, RET 4),
// 0x00424310 (GeomPtrToRef, RET 4). The stream's virtual method at slot 4 (+0x10, two stack args) is a naked mock that sometimes returns its ENTRY EAX unchanged:
// the original then returns (this->0x84 << 1 & 0xFFFFFF00) | 1, which only a reimplementation that preloads EAX like the original reproduces. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCloth_vf005.cpp"

namespace {
uint32_t __cdecl H5Write(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2) {
    lab::rec(id, ecxv, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MWrite() {                                  // __thiscall(ecx, 2 stack args), RET 8: H5Write(ecx, eax, 4, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 4
        push eax
        push ecx
        call H5Write
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00435D90, 159, ZCloth_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00435D90;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&lab::MockBool<0x0043BBF0, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00435D99, 0x00435DB0, 0x00435DC8, 0x00435DD0, 0x00435DE8, 0x00435DF0, 0x00435DFE, 0x00435E0C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    alignas(16) uint8_t strm[0x40];
    lab::MockVT vtStream;
    vtStream.set(4, (void*)&MWrite);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::putp(strm, 0, vtStream.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::ZCloth_vf005(self, nullptr, strm); });
    }
}
