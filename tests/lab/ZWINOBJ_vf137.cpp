// Differential test: ZWINOBJ_vf137 (0x004B9FF0) against the original code (a1 0..6 -> constant via the exe's jump table at 0x004BA09C; anything else builds a temporary).
//  * a1 covers 0..6 (every table target executes), 7, 8, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF and random (the compare is UNSIGNED); a2 (unused, popped by RET 8) is random;
//  * the default path: slot 114 (+0x1C8) of `this` is a NAKED RET 8 mock: it logs ECX and the second argument (1), FILLS THE WHOLE 0x80-BYTE BUFFER it is given (the original's frame
//    region; a smaller buffer in the reimplementation would smash the stack) and returns a test pointer; 0x005B3060 (site 0x004BA067, __thiscall, no stack argument, ECX = that
//    pointer) and 0x005B28D0 (site 0x004BA07B, ECX = the buffer) are mocked: the latter logs the BUFFER CONTENTS by value (the stack addresses of the two versions differ);
//  * the SEH frame of the original is not compared (the lab cannot see FS:[0] consumers), see the header.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf137.cpp"

namespace {
uint32_t __cdecl H114(void* ecxv, uint8_t* buf, uint32_t flag) {
    lab::rec(114u, ecxv, flag);
    memset(buf, (int)(lab::ret32() & 0xFF), 0x80);                       // the whole region (a byte loop through ret32 would make the traced run crawl)
    for (int k : {0, 0x20, 0x40, 0x60, 0x7C}) lab::put32(buf, (size_t)k, lab::ret32());
    return (uint32_t)(uintptr_t)lab::retPtr();
}
__declspec(naked) void M114() {             // __thiscall, two stack arguments (buf, 1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        call H114
        add  esp, 12
        ret  8
    }
}
uint32_t __fastcall M5B28D0(void* buf, void*) {
    lab::rec(0x005B28D0, nullptr);
    for (int k : {0, 0x1C, 0x3C, 0x5C, 0x7C}) lab::g_env.log.push_back(lab::get32(buf, (size_t)k));      // buffer contents samples (by value)
    lab::g_env.log.push_back((uint32_t)static_cast<const uint8_t*>(buf)[0x7F]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B9FF0, 170, ZWINOBJ_vf137) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B9FF0;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x004BA067, 0x004BA07B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(114, (void*)&M114);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t resA[0x20];
    alignas(16) uint8_t resB[0x20];
    lab::g_retPtrs = {resA, resB};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(resA, sizeof resA);
    sc.add(resB, sizeof resB);
    static const uint32_t fixed[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x100u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, resA, sizeof resA);
        lab::fill(c.rng, resB, sizeof resB);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = (c.rng.below(4) == 0) ? c.rng.u32() : fixed[c.rng.below(13)];
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZWINOBJ_vf137(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
