// Differential test: ZSTDOBJ_vf089 (0x004551C0) against the original code. Global fixture: g_pSysInterface (sysif.h): +0x18A0 -> P, P+0x1C -> O (mock renderer object, vtable slot 25 = 0x64,
// __thiscall with six stack arguments, RET 0x18), +0x98 -> the engine block (ECX of the direct call 0x00424300, mocked; the +0x98 field is RE-READ after the slot-25 call, the mock sometimes
// re-points it at a second block).
// The slot-25 mock is NAKED (it sees the entry ECX/EAX/EDX): it logs the arguments, the layout of the pointers it receives relative to the frame, whether the entry EAX equals the first argument
// (the original's `lea eax,[esp+0x38]`) and whether EDX = the vtable pointer, then the seven input dwords of the frame, and finally overwrites the WHOLE 0x60-byte frame with random dwords
// (the callee may write all of it). Its result has AL = 0 half of the time (failure: EAX returned in full, random upper bits, or the canonical value of an untouched EAX) and AL != 0 otherwise.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSTDOBJ_vf089.cpp"

namespace {
uint8_t* s_blk = nullptr;
uint8_t* s_eng2 = nullptr;
uint32_t __cdecl H64(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(25, self, a1, a4, a5);
    lab::g_env.log.push_back(a2 - a3);                                             // 0x0C
    lab::g_env.log.push_back(a0 - a3);                                             // 0x18
    lab::g_env.log.push_back(eaxIn == a0 ? 1u : 0u);                               // the preloaded EAX
    lab::g_env.log.push_back(edxIn == *reinterpret_cast<const uint32_t*>(self) ? 1u : 0u);   // the preloaded EDX = the vtable pointer
    uint32_t* frame = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a3));
    for (int i = 0; i < 7; ++i) lab::g_env.log.push_back(frame[i]);                // the inputs (frame+0x18 = 1.0f)
    for (int i = 0; i < 24; ++i) frame[i] = lab::ret32();                          // all 0x60 bytes
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    if ((r & 4) != 0) *reinterpret_cast<uint32_t*>(s_blk + 0x98) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s_eng2));
    switch (r & 3) {
        case 0: return eaxIn == a0 ? (k & 0xFFFFFF00u) : (k ^ 0xDEADBEEFu);       // untouched EAX (canonical: the stack address itself cannot be compared)
        case 1: return k & 0xFFFFFF00u;                                           // AL = 0, random upper bits
        default: return (k & 0xFFFFFF00u) | ((k & 0xFFu) | 1u);                   // AL != 0
    }
}
__declspec(naked) void M64() {                                                     // __thiscall(ecx, 6 stack args), RET 0x18: H64(ecx, eax, edx, a0..a5)
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push edx
        push eax
        push ecx
        call H64
        add  esp, 36
        ret  24
    }
}
} // namespace

LAB_TEST(0x004551C0, 197, ZSTDOBJ_vf089) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);                      // EAX = failure: the slot-25 result; success: (frame[0x24] & ~0xFF) | 1
    const Fn original = (Fn)0x004551C0;
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);            // __thiscall, one stack arg (RET 4), result stored by the caller
    cm.sites({0x00455248});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT ovt;
    ovt.set(25, (void*)&M64);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x80];
    alignas(16) uint8_t P[0x40];                    // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x80];                    // P->+0x1C: the renderer object
    alignas(16) uint8_t eng2[0x80];                 // an alternative object for sys+0x98 (the engine block of the fixture is the other one)
    lab::SysIf sys;
    s_blk = sys.blk; s_eng2 = eng2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(P, sizeof P);
    sc.add(O, sizeof O);
    sc.add(eng2, sizeof eng2);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, eng2, sizeof eng2);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x1C, O);
        lab::putp(O, 0, ovt.slot);
        if (c.rng.below(4) == 0) rec[0x6C] = 0;
        const uint32_t arg1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec, arg1); }, [&] { return h2::impl::ZSTDOBJ_vf089(self, nullptr, rec, arg1); });
    }
}
