// Differential test: ZPlayer::SolveActiveMovement (0x0045DA80) against the original code. __thiscall, two stack arguments (RET 8); EAX = the result of the last vf386 call (+0x608), entered with EAX = [this].
// One shared mock vtable for `this` and for every object; vtable slot 0 holds the vtable's own address, so a pass-through result that is the vtable pointer ([this]) is still a valid object when the
// original uses a vf386 result as a pointer. Mocks: 0x0045D830 (plain-RET thiscall, AL = bool, mocked at 0x0045DA83), slot 386 (naked pass-through: entry EAX unchanged or a valid object pointer;
// 1 stack arg), slot 3 (3 args, AL = bool), slots 2 (AL), 5, 4 (no args), 387 (1 arg). Count 0..4 with null / non-null entries drives the loop, found / not found and the vf2 branch.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_SolveActiveMovement.cpp"

namespace {
alignas(16) uint8_t Tsam_obj[3][0x20];
uint32_t __fastcall Tsam_M45d830(void* self, void*) { lab::rec(0x0045D830u, self); return (lab::ret32() & 0xFFFFFF00u) | (lab::ret32() & 1u); }
uint32_t __cdecl Tsam_H386(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(386u, ecxIn, a);
    lab::g_env.log.push_back(eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tsam_obj[(r >> 4) % 3]));
}
__declspec(naked) void Tsam_M386() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call Tsam_H386
                                            add  esp, 12
                                            ret  4 } }
} // namespace

LAB_TEST(0x0045DA80, 203, ZPlayer_SolveActiveMovement) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0045DA80;
    lab::CallMocks cm;
    cm.mock(0x0045D830, (void*)&Tsam_M45d830);
    cm.sites({0x0045DA83});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0xA00];
    static lab::MockVT vt;
    vt.set(0, (void*)vt.slot);
    vt.set(386, (void*)&Tsam_M386);
    vt.set(387, (void*)&lab::MockU32<387, uint32_t>::fn);
    vt.set(3, (void*)&lab::MockBool<3, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(2, (void*)&lab::MockBool<2>::fn);
    vt.set(5, (void*)&lab::MockU32<5>::fn);
    vt.set(4, (void*)&lab::MockU32<4>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : Tsam_obj) sc.add(o, sizeof o);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : Tsam_obj) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        lab::putp(self, 0, vt.slot);
        const uint32_t n = c.rng.below(5);
        lab::put32(self, 0x9B5, n);
        for (uint32_t k = 1; k <= 4; ++k) lab::putp(self, 0x9B9 + 4 * k, c.rng.below(3) == 0 ? nullptr : (void*)Tsam_obj[c.rng.below(3)]);
        lab::putp(self, 0x9B1, Tsam_obj[c.rng.below(3)]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZPlayer_SolveActiveMovement(self, nullptr, a1, a2); });
    }
}
