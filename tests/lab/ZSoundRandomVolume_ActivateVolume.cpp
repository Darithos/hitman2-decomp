// Differential test: ZSoundRandomVolume_ActivateVolume (0x004A4580, `mov al,[esp+4] ; mov [ecx+0xA2],al ; ret 4`) against the original code. Only AL is written: EAX = (entry EAX & 0xFFFFFF00) | AL,
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the argument's upper bytes are random (only the low byte is stored).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZSoundRandomVolume_ActivateVolume.cpp"

LAB_TEST(0x004A4580, 13, ZSoundRandomVolume_ActivateVolume) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004A4580);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        const uint32_t a = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZSoundRandomVolume_ActivateVolume(self, k, a); });
    }
}
