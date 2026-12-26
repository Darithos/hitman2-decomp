// Differential test: CUnderCarriageCar_Save (0x00593760, __thiscall, one stack argument (ZSaveGame*), RET 4) against the original code. All of EAX compared.
// Every direct callee is a __thiscall with one stack argument (RET 4), mocked with MockU32 (logs ECX and the argument, random EAX): the ZSaveGame operators
// 0x0042BE80 / 0x0042BEC0 / 0x0042BDC0 / 0x0042C0B0 on `save`, and the sub-object Save methods 0x00597CF0 / 0x00596C10 / 0x005968E0 on this+offsets. The this block is random.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CUnderCarriageCar_Save.cpp"

LAB_TEST(0x00593760, 487, CUnderCarriageCar_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00593760;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042C0B0, (void*)&lab::MockU32<0x0042C0B0, uint32_t>::fn);
    cm.mock(0x00597CF0, (void*)&lab::MockU32<0x00597CF0, uint32_t>::fn);
    cm.mock(0x00596C10, (void*)&lab::MockU32<0x00596C10, uint32_t>::fn);
    cm.mock(0x005968E0, (void*)&lab::MockU32<0x005968E0, uint32_t>::fn);
    cm.sites({0x0059376D, 0x00593778, 0x00593783, 0x0059378E, 0x00593799, 0x005937A4, 0x005937AF, 0x005937BA, 0x005937C9, 0x005937D4, 0x005937DF,
              0x005937EA, 0x005937F5, 0x00593800, 0x0059380B, 0x00593816, 0x00593821, 0x0059382C, 0x0059383A, 0x00593848, 0x00593856, 0x00593864,
              0x00593872, 0x00593880, 0x0059388E, 0x0059389C, 0x005938AA, 0x005938B8, 0x005938C6, 0x005938D9, 0x005938F5, 0x00593913, 0x00593933});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0xD00];
    alignas(16) uint8_t save[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(save, sizeof save);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, save, sizeof save);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, save); }, [&] { return h2::impl::CUnderCarriageCar_Save(self, nullptr, save); });
    }
}
