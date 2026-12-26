// Differential test: ZItemTemplateAmmo_vf196_GetType (0x004787D0) against the original code. EAX = the dword at this+0x8C (full 32 bits compared); nothing is written.
#include "lab.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf196_GetType.cpp"

LAB_TEST(0x004787D0, 7, ZItemTemplateAmmo_vf196_GetType) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004787D0;
    alignas(16) uint8_t obj[0xA0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::Both(c, sc, 0, [&] { return original(obj); }, [&] { return h2::impl::ZItemTemplateAmmo_vf196_GetType(obj, nullptr); });
    }
}
