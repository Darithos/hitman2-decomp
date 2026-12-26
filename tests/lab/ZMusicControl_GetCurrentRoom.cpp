// Differential test: ZMusicControl_GetCurrentRoom (0x004AA330, __thiscall, no stack argument, plain RET) against the original code. Global g_pSysInterface = lab::SysIf fixture
// (blk+0x170C points at a fake camera-like object with a mock vtable, engine = blk+0x98, [engine+0xAD8] random).
// Mocked: 0x00424330 (__thiscall(engine, id), RET 4, sites 004AA34A / 004AA37C) returns a fake object block (never null on the path where the original reads obj+8; null or a block on the
// other); slot 33 of the camera object (ONE stack arg = 0; NAKED pass-through: returns its entry EAX (= the vtable pointer) or 0 or a random value, logs entry EAX - vtable so a missing
// preload fails); 0x005BF190 (site 004AA352, ECX = [obj+8]) and 0x004355C0 (site 004AA383, ECX = the object) return 0 or a random full EAX (no stack arg, plain RET); 0x00424310 (__thiscall
// (engine, ref), RET 4, site 004AA3A5) returns a random full EAX = the function's result. The byte this+0x1D6 is 0 in half of the cases.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZMusicControl_GetCurrentRoom.cpp"

namespace {
alignas(16) uint8_t t_obj[0x40];
alignas(16) uint8_t t_cam[0x40];
bool t_branch1 = false;
uint32_t __fastcall T_Lookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    const uint32_t r = lab::ret32();
    if (!t_branch1 && (r % 4) == 0) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t_obj));
}
uint32_t __cdecl T_H33(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(33, self, eaxIn - lab::get32(self, 0), a1);
    const uint32_t x = lab::ret32() % 4;
    if (x == 0) return eaxIn;
    if (x == 1) return 0u;
    return lab::ret32();
}
__declspec(naked) void T_M33() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T_H33
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x004AA330, 123, ZMusicControl_GetCurrentRoom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004AA330;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T_Lookup);
    cm.mock(0x005BF190, (void*)&lab::MockZ<0x005BF190>::fn);
    cm.mock(0x004355C0, (void*)&lab::MockZ<0x004355C0>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x004AA34A, 0x004AA352, 0x004AA37C, 0x004AA383, 0x004AA3A5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(33, (void*)&T_M33);
    alignas(16) uint8_t self[0x200];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(t_obj, sizeof t_obj);
    sc.add(t_cam, sizeof t_cam);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t_obj, sizeof t_obj);
        lab::fill(c.rng, t_cam, sizeof t_cam);
        sys.fill(c.rng);
        lab::putp(t_cam, 0, vt.slot);
        lab::putp(sys.blk, 0x170C, t_cam);
        t_branch1 = (i & 1) != 0;
        self[0x1D6] = t_branch1 ? 0 : static_cast<uint8_t>(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMusicControl_GetCurrentRoom(self, nullptr); });
    }
}
