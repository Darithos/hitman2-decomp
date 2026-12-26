// Differential test: FUN_00597d70 (0x00597D70). __thiscall, one stack argument (the load stream), RET 4. Eleven direct calls mocked: 0x0042BEA0 (stream, pointer to 3 floats: the mock writes 3 dwords),
// 0x0042BDE0 (stream, pointer to an int: writes one dword), 0x0042BE20 (stream, pointer to a bool: writes one byte), 0x00598820 (ECX = this+0x21, one stream argument, RET 4), 0x005984B0 x2 (ECX = this+0x4D /
// this+0x85, one stream argument, RET 4), 0x00598890 (ECX = this+0x21, 2 stack args: this+0x4D, this+0x85, RET 8; its EAX is the function's EAX upper bits). EAX = (that result & 0xFFFFFF00) | 1 is
// compared in full. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00597d70.cpp"

namespace {
uint32_t __fastcall t7d70_MEA0(void* ecxIn, void*, uint32_t* p) {
    lab::rec(0x0042BEA0, ecxIn, p);
    for (int k = 0; k < 3; ++k) p[k] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall t7d70_MDE0(void* ecxIn, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, ecxIn, p);
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall t7d70_ME20(void* ecxIn, void*, uint8_t* p) {
    lab::rec(0x0042BE20, ecxIn, p);
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00597D70, 138, FUN_00597d70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00597D70;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&t7d70_MEA0);
    cm.mock(0x0042BDE0, (void*)&t7d70_MDE0);
    cm.mock(0x0042BE20, (void*)&t7d70_ME20);
    cm.mock(0x00598820, (void*)&lab::MockU32<0x00598820, uint32_t>::fn);
    cm.mock(0x005984B0, (void*)&lab::MockU32<0x005984B0, uint32_t>::fn);
    cm.mock(0x00598890, (void*)&lab::MockU32<0x00598890, uint32_t, uint32_t>::fn);
    cm.sites({0x00597D7D, 0x00597D88, 0x00597D93, 0x00597D9E, 0x00597DA9, 0x00597DB4, 0x00597DBF, 0x00597DCA, 0x00597DD5, 0x00597DE3, 0x00597DEC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00597d70(self, nullptr, stream); });
    }
}
