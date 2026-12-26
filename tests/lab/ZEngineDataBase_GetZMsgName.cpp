// Differential test: ZEngineDataBase_GetZMsgName (0x004206C0) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_GetZMsgName.cpp"

LAB_TEST(0x004206C0, 28, ZEngineDataBase_GetZMsgName) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004206C0;
    static uint8_t eng[0x0C37 + 4 * 65536 + 8];
    lab::fill(c.rng, eng, sizeof eng);
    for (int i = 0; i < 6000; ++i) {
        uint32_t id;
        switch (c.rng.below(5)) {
            case 0: id = 0; break;
            case 1: id = 0xFFFF; break;
            case 2: id = 1; break;
            default: id = c.rng.below(65536); break;
        }
        const uint32_t arg = id | (c.rng.coin() ? 0u : (c.rng.u32() & 0xFFFF0000u));      // the upper half of the stack slot is garbage
        void* o = lab::Orig(c, [&] { return original(eng, arg); });
        void* m = h2::impl::ZEngineDataBase_GetZMsgName(eng, nullptr, (uint16_t)arg);
        c.eq32((uint32_t)(uintptr_t)o, (uint32_t)(uintptr_t)m, "return");
    }
}
