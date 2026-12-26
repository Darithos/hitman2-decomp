// Differential test: ZCONTROL_vf050 (0x004BF660) against the original code. Lab v2 (twin of the vf048 test, base setter 0x0043D210):
//   vtable of the control: slot 170 (no args) = the owner. The FIRST call may return 0 or an owner; every later call (the original calls it a second time and uses ITS
//   result as `this` of the vf182 call) returns one of two owner objects at random, so reusing the first result instead of the second shows in the log. The owner
//   pointers have a zero low byte (objects aligned to 256), so a "test al,al" instead of "test eax,eax" would be caught.
//   vtable of the owners: slot 182 (this=owner, args (control, 1)).
//   0x0043D210  __thiscall(this, flag), RET 4 (loads ecx=[this+8] and jumps on): mocked, scripted full EAX, which must come back unchanged (EAX at the RET).
// The stack argument is a byte: its upper 24 bits are random.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf050.cpp"

namespace {
struct alignas(256) Block256 { uint8_t b[0x100]; };
Block256 g_owner[2];
int g_n170 = 0;

uint32_t __fastcall V170(void* self, void*) {
    lab::rec(170, self);
    const uint32_t r = lab::ret32();
    const int n = g_n170++;
    if (n == 0 && (r & 1u)) return 0;                                                   // only the first call may say "no owner"
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_owner[(r >> 1) & 1].b));
}
}

LAB_TEST(0x004BF660, 78, ZCONTROL_vf050) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                                // RET 4
    const Fn original = (Fn)0x004BF660;
    lab::CallMocks cm;
    cm.mock(0x0043D210, (void*)&lab::MockU32<0x0043D210, uint32_t>::fn);
    cm.sites({0x004BF692, 0x004BF6A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCtl, vtOwner;
    vtCtl.set(170, (void*)&V170);
    vtOwner.set(182, (void*)&lab::MockU32<182, const void*, uint32_t>::fn);
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_owner[0].b, sizeof g_owner[0].b);
    sc.add(g_owner[1].b, sizeof g_owner[1].b);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_owner[0].b, sizeof g_owner[0].b);
        lab::fill(c.rng, g_owner[1].b, sizeof g_owner[1].b);
        lab::putp(self, 0, vtCtl.slot);
        lab::putp(g_owner[0].b, 0, vtOwner.slot);
        lab::putp(g_owner[1].b, 0, vtOwner.slot);
        uint32_t flag = c.rng.u32();
        switch (i & 7) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0xFFFFFF00u; break;                                          // low byte zero, upper bytes set: the byte test must say "false"
            case 3: flag = 0x00000100u; break;
            case 4: flag = 0xFFFFFFFFu; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { g_n170 = 0; return original(self, flag); },
                  [&] { g_n170 = 0; return h2::impl::ZCONTROL_vf050(self, nullptr, flag); });
    }
}
