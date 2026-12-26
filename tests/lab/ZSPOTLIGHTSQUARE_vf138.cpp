// Differential test: ZSPOTLIGHTSQUARE_vf138 (0x00443580) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object, vtable
// slots 24 = 0x60 and 32 = 0x80, __thiscall with 2 stack arguments (value, frame), RET 8). The slot-24 mock fills the callee's WHOLE 0x44-byte frame room with random dwords and
// sometimes changes [X+0x68] / [P+0x18] behind the caller's back (the original re-reads both, and the global, after the call). The slot-32 mock is a naked EAX pass-through: it
// logs the value and every dword of the frame (frame+0x18 = the argument is checked) and returns a full EAX, only AL, the EAX it was entered with (the object's vtable pointer),
// or the entry EDX (= the value): the full EAX of the original is compared, which proves the preload of ECX/EAX/EDX. `this` has mock slot 139 (0x22C, no args).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZSPOTLIGHTSQUARE_vf138.cpp"

namespace {
uint8_t* s_X = nullptr;
uint8_t* s_P = nullptr;
uint8_t* s_O2 = nullptr;
uint32_t __fastcall M24(void* self, void*, uint32_t v, uint32_t* frame) {
    lab::rec(24, self, v);
    for (int i = 0; i < 17; ++i) frame[i] = lab::ret32();                       // 0x44 bytes: the whole frame room
    const uint32_t r = lab::ret32();
    if (r & 1) *reinterpret_cast<uint32_t*>(s_X + 0x68) = lab::ret32();          // memory changed by the callee: must be re-read
    if (r & 2) *reinterpret_cast<uint32_t*>(s_P + 0x18) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s_O2));
    return lab::ret32();
}
uint32_t __cdecl H32(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t v, const uint32_t* frame) {
    lab::rec(32, self, v);
    for (int i = 0; i < 17; ++i) lab::g_env.log.push_back(frame[i]);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                    // writes nothing: the original's EAX = the vtable pointer
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);           // only AL
        case 2: return edxIn;
        default: return lab::ret32();
    }
}
__declspec(naked) void M32() {                                                   // __thiscall(ecx, 2 stack args), RET 8: H32(ecx, eax, edx, v, frame)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call H32
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00443580, 96, ZSPOTLIGHTSQUARE_vf138) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = the result of obj->vf32(v, frame)
    const Fn original = (Fn)0x00443580;
    lab::MockVT tvt, ovt, ovt2;
    tvt.set(139, (void*)&lab::MockU32<139>::fn);
    ovt.set(24, (void*)&M24);
    ovt.set(32, (void*)&M32);
    ovt2.set(24, (void*)&M24);
    ovt2.set(32, (void*)&M32);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x80];                   // this->+8
    alignas(16) uint8_t P[0x40];                   // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x80];                   // P->+0x18: the renderer object
    alignas(16) uint8_t O2[0x80];                  // what a callee may switch P->+0x18 to
    s_X = X; s_P = P; s_O2 = O2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sc.add(P, sizeof P);
    sc.add(O, sizeof O);
    sc.add(O2, sizeof O2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, O2, sizeof O2);
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        lab::putp(self, 8, X);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, O);
        lab::putp(O, 0, ovt.slot);
        lab::putp(O2, 0, ovt2.slot);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZSPOTLIGHTSQUARE_vf138(self, nullptr, arg); });
    }
}
