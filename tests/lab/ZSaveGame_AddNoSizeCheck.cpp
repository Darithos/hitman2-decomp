// Differential test: ZSaveGame_AddNoSizeCheck (0x0042AE50), RET 8: `mov ecx,[ecx+0xc]; jmp 0x0042AAD0` (tail call, E9 site 0x0042AE53).
//   0x0042AAD0  __thiscall(ECX = [this+0xC], data, size), RET 8; its single ret is preceded by `mov eax,edx`: MockU32 with two arguments (random full EAX). [this+0xC] is a random value (never dereferenced).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_AddNoSizeCheck.cpp"

LAB_TEST(0x0042AE50, 8, ZSaveGame_AddNoSizeCheck) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0042AE50;
    lab::CallMocks cm;
    cm.mock(0x0042AAD0, (void*)&lab::MockU32<0x0042AAD0, void*, uint32_t>::fn);
    cm.sites({0x0042AE53});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* data = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        const uint32_t size = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, data, size); }, [&] { return h2::impl::ZSaveGame_AddNoSizeCheck(self, nullptr, data, size); });
    }
}
