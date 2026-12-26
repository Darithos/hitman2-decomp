// Differential test: ZVertAnim_Command (0x004B8B70, __thiscall, two stack arguments (command id word, unused), RET 8) against the original code. No direct calls. Virtual: this's own vtable
// slots 22 (1 arg, RET 4), 23 (2 args, RET 8) and 11 (no arg, RET 0), and slot 44 (2 args, RET 8) of the object [[g_pSysInterface+0x18A0]+0x18]. Everything lives in ONE arena block so that
// `this+0x80 == g_pSysInterface+0x38` (the original's pointer compare, `jz` path) can be driven: in half of the 0x[this+0x72] cases `this` is placed at sys+0x38-0x80. The ids driven: 0x401,
// 0x400, the word at this+0x72, and a random one; byte this+0x88 is zero in half of the cases. EAX is 0 on every path (compared in full).
#include "lab.h"
#include "../../src/game/ZVertAnim_Command.cpp"

namespace {
uint32_t __fastcall syb_8b70_V22(void* self, void*, uint32_t a) { lab::rec(22, self, a); return lab::ret32(); }
uint32_t __fastcall syb_8b70_V23(void* self, void*, uint32_t a, uint32_t b) { lab::rec(23, self, a, b); return lab::ret32(); }
uint32_t __fastcall syb_8b70_V11(void* self, void*) { lab::rec(11, self); return lab::ret32(); }
uint32_t __fastcall syb_8b70_V44(void* self, void*, uint32_t a, uint32_t b) { lab::rec(44, self, a, b); return lab::ret32(); }
} // namespace

LAB_TEST(0x004B8B70, 161, ZVertAnim_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B8B70;
    alignas(16) uint8_t arena[0x4000];
    uint8_t* const sysp = arena + 0x100;                 // g_pSysInterface points here (0x2000 bytes of arena follow)
    uint8_t* const obj2 = arena + 0x2200;                // [sys+0x18A0]
    uint8_t* const obj3 = arena + 0x2300;                // [obj2+0x18], its vtable has slot 44
    uint8_t* const geom = arena + 0x2400;                // [this+0x6E]; +8 = a dword
    uint8_t* const selfNA = arena + 0x1000;              // `this`, not aliased with sys+0x38 - 0x80
    uint8_t* const selfAL = sysp + 0x38 - 0x80;          // `this`: this+0x80 == sys+0x38
    lab::MockVT svt, ovt;
    svt.set(22, (void*)&syb_8b70_V22);
    svt.set(23, (void*)&syb_8b70_V23);
    svt.set(11, (void*)&syb_8b70_V11);
    ovt.set(44, (void*)&syb_8b70_V44);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C64, sysp, 0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const bool alias = c.rng.below(2) == 0;
        uint8_t* const self = alias ? selfAL : selfNA;
        lab::putp(sysp, 0x18A0, obj2);
        lab::putp(obj2, 0x18, obj3);
        lab::putp(obj3, 0, ovt.slot);
        lab::putp(self, 0, svt.slot);
        lab::putp(self, 0x6E, geom);
        if (c.rng.below(2) == 0) self[0x88] = 0;
        uint32_t id;
        switch (c.rng.below(5)) {
            case 0: id = 0x401u; break;
            case 1: id = 0x400u; break;
            case 2: case 3: id = (c.rng.u32() & 0xFFFF0000u) | (lab::get32(self, 0x72) & 0xFFFFu); break;
            default: id = c.rng.u32(); break;
        }
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, unused); }, [&] { return h2::impl::ZVertAnim_Command(self, nullptr, id, unused); });
    }
}
