// Differential test: ZItemWeapon_vf005 (0x00475D80), a save-game serialiser. Mocked: the base serialiser 0x004735F0 and the stream operators 0x0042BDC0 (int), 0x0042BE00 (byte), 0x0042BE80 (float*),
// 0x0042BFF0 (LINKSORTREFTAB*), all thiscall/RET 4 with SCRIPTED RANDOM results (the real ones return their receiver; random results prove the chains `ecx = eax` pass the previous result), and 0x005E5F20,
// whose mock does what the real one does (copy the dword behind its argument into the stack temporary at ECX) and logs only its argument (the temporary's address differs between the two runs).
// The call log shows the exact order, receivers and arguments (bytes zero-extended). EAX = (result of the last 0x42BE00 call & 0xFFFFFF00) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf005.cpp"

namespace {
uint32_t __fastcall Mock5E5F20(void* self, void*, uint32_t p) {
    lab::rec(0x005E5F20, nullptr, p);
    *(uint32_t*)self = *(const uint32_t*)(uintptr_t)p;
    return (uint32_t)(uintptr_t)self;
}
} // namespace

LAB_TEST(0x00475D80, 464, ZItemWeapon_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00475D80;
    lab::CallMocks cm;
    cm.mock(0x004735F0, (void*)&lab::MockU32<0x004735F0, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, uint32_t>::fn);
    cm.mock(0x005E5F20, (void*)&Mock5E5F20);
    cm.sites({0x00475D89, 0x00475D97, 0x00475DA5, 0x00475DB3, 0x00475DC8, 0x00475DCF, 0x00475DEE, 0x00475DF5, 0x00475DFC, 0x00475E03, 0x00475E1F, 0x00475E26, 0x00475E2D, 0x00475E3B, 0x00475E49,
              0x00475E6C, 0x00475E73, 0x00475E7A, 0x00475E81, 0x00475E8F, 0x00475EA4, 0x00475EAB, 0x00475EC4, 0x00475ECB, 0x00475EFF, 0x00475F06, 0x00475F0D, 0x00475F14, 0x00475F1B, 0x00475F29,
              0x00475F34, 0x00475F44});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[0x100];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, stream); }, [&] { return h2::impl::ZItemWeapon_vf005(obj, nullptr, stream); });
    }
}
