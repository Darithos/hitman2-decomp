// Differential test: ZSIGTE_Save (0x004A2ED0, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream operators are __thiscall on the stream with one stack
// argument, RET 4, random full EAX: 0x0042BDC0 (dword VALUE; sites 0x004A2EE7 .. 0x004A2FBA), 0x0042BE00 (zero-extended byte VALUE; 0x004A2EF7 / 0x004A2FA1), 0x0042BE80 (POINTER to 12 bytes: the mock logs
// the pointer and the 12 bytes behind it). The upper 24 bits of the LAST result reach EAX (`mov al,1`); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSIGTE_Save.cpp"

namespace {
uint32_t __fastcall zs_MockF(void* self, void*, uint32_t p) {
    lab::rec(0x0042BE80, self, p);
    for (int k = 0; k < 12; ++k) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p))[k]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A2ED0, 246, ZSIGTE_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A2ED0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&zs_MockF);
    cm.sites({0x004A2EE7, 0x004A2EF7, 0x004A2F05, 0x004A2F13, 0x004A2F21, 0x004A2F2F, 0x004A2F3D, 0x004A2F4B, 0x004A2F59, 0x004A2F67, 0x004A2F75, 0x004A2F83, 0x004A2F91, 0x004A2FA1, 0x004A2FAF, 0x004A2FBA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSIGTE_Save(self, nullptr, stream); });
    }
}