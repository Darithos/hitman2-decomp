// Differential test: ZActor_vf110 (0x00463C00) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf: +0x189C is NULL or a pointer, +0x18A0 points at
// a manager block whose +0x18 is the "holder" object (mock vtable: slot 3, a NAKED mock that sometimes returns its entry EAX unchanged, like leaky real callees may).
//  * stream reads (mocked, __thiscall, 2 stack args): 0x005C0250 writes 16 bits at the destination, 0x005C0460 and 0x005C0240 write 32 bits (0 about half of the time; destinations on the
//    original's stack frame are not compared by address - the pointer is logged only when it is not a stack address - but the values written there drive the vf3 / vf343 calls);
//  * 0x005BF8E0 returns a record type in AL (8 / 0xFF / other) with random bits 8..31 (they reach the caller's EAX through 0x005BF900);
//  * 0x005BF900 is a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX ((entry EAX & 0xFFFFFF00) | 0xFF): the full EAX is compared;
//  * `this` vtable: slot 9 (no args) and slot 343 (1 arg).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include <intrin.h>
#include "../../src/player/ZActor_vf110.cpp"

namespace {
bool onStack(const void* p) {
    const intptr_t d = reinterpret_cast<intptr_t>(p) - reinterpret_cast<intptr_t>(_AddressOfReturnAddress());
    return d > -0x100000 && d < 0x100000;
}
void logDst(void* dst) { if (!onStack(dst)) lab::g_env.log.push_back(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst))); }
uint32_t pick32(bool zeroOften) {
    const uint32_t r = lab::ret32();
    if (zeroOften && (r & 1)) return 0u;
    return lab::ret32();
}
uint32_t __fastcall M5C0250(void* stream, void*, uint8_t* dst, uint32_t n) {
    lab::rec(0x005C0250, stream, n);
    logDst(dst);
    const uint16_t v = static_cast<uint16_t>(lab::ret32());
    memcpy(dst, &v, 2);
    return lab::ret32();
}
uint32_t __fastcall M5C0460(void* stream, void*, uint8_t* dst, uint32_t n) {
    lab::rec(0x005C0460, stream, n);
    logDst(dst);
    lab::put32(dst, 0, pick32(true));
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, uint8_t* dst, uint32_t n) {
    lab::rec(0x005C0240, stream, n);
    logDst(dst);
    lab::put32(dst, 0, pick32(true));
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32() % 3;
    return (r & 0xFFFFFF00u) | (k == 0 ? 8u : k == 1 ? 0xFFu : (r & 7));
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H3(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(3, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                    // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M3() {               // __thiscall, 1 stack argument, RET 4: H3(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H3
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00463C00, 264, ZActor_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00463C00;
    lab::CallMocks cm;
    cm.mock(0x00480730, (void*)&lab::MockU32<0x00480730, void*>::fn);
    cm.mock(0x005C0250, (void*)&M5C0250);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BFA50, (void*)&lab::MockU32<0x005BFA50>::fn);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00463C0B, 0x00463C1B, 0x00463C2B, 0x00463C32, 0x00463C42, 0x00463C6E, 0x00463C7C, 0x00463C8A, 0x00463CE1, 0x00463CF5, 0x00463CFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, holderVt;
    selfVt.set(9, (void*)&lab::MockU32<9>::fn);
    selfVt.set(343, (void*)&lab::MockU32<343, uint32_t>::fn);
    holderVt.set(3, (void*)&M3);
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t holder[0x40];
    alignas(16) uint8_t obj189[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(mgr, sizeof mgr);
    sc.add(holder, sizeof holder);
    sc.add(obj189, sizeof obj189);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, obj189, sizeof obj189);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(holder, 0, holderVt.slot);
        lab::putp(mgr, 0x18, holder);
        lab::putp(sys.blk, 0x18A0, mgr);
        lab::putp(sys.blk, 0x189C, c.rng.coin() ? (void*)obj189 : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZActor_vf110(self, nullptr, stream); });
    }
}
