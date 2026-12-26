// Differential test: ZTRACKLNKHM2_vf087 (0x0050A3D0) against the original code (message handler, RET 8, EAX = 0 always; g_pSysInterface incl. +0x98 and +0x189C).
//
// The handler compares the LOW WORD of the first argument with the ids stored in the object at +0x734.. (and the unaligned word at +0xF7). The test picks the message id from one of those fields (or none),
// sometimes makes two of them equal (the id-0x736 block falls through into the other compares; with +0x742 equal the second handler runs too), gives the first argument junk in bits 16..31
// (0x00464A10 must receive the FULL dword) and re-writes the ids from inside the mocks (the compares read memory at the moment they run).
// Mocks: direct 0x00424330 (__thiscall(engine, 1 arg): a block with the name string pointer at +4, or null), 0x0050A5F0 (__fastcall(ECX, EDX), RET 0: logs both registers), 0x00619070 (__cdecl, 2 args),
// 0x0050B930 (RET 4), 0x00464A10 (RET 8). Virtual on this: slots 173 (0x2B4), 58 (0xE8, returns a sub-object pointer or null), 406 (0x658), 407 (0x65C), 417 (0x684), 398 (0x638), 397 (0x634); on the
// sub-object: slot 34 with NO stack argument (the call site pushes none); on the object at engine+0xAE0: slot 0 (a NAKED mock that returns its entry EAX (= g_pSysInterface) half of the time: the original's
// EAX at that call; its result is the EDX argument of 0x0050A5F0); on the object at g_pSysInterface+0x189C: slot 23 (result stored at this+0x128, junk upper bits kept). The last handler's
// out-parameter call (slot 34 of the message argument, 2 args: (const char*, uint32_t*)) writes ONE dword through the pointer (the original passes a pointer to its stack argument slot): sometimes the
// value that [[this+0x7A9]+0x48] holds (then this+0x7A9 is zeroed), sometimes another. EAX must be exactly 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf087.cpp"

namespace {
struct W {
    uint8_t* self; uint8_t* gobj; uint8_t* tObj; uint8_t* a2obj; uint8_t* rec7a9; uint8_t* slot0obj; uint8_t* obj189c; lab::SysIf* sys;
    uint32_t outMode = 0, n424330 = 0;
};
W E;

void scribbleIds() {
    const uint32_t r = lab::ret32();
    if ((r & 7) != 0) return;
    static const uint32_t offs[] = {0x734, 0x736, 0x738, 0x73A, 0x73E, 0x740, 0x742, 0x744};
    const uint32_t off = offs[(r >> 3) % 8];
    lab::put32(E.self, off & ~1u, lab::ret32());
    if ((r & 0x40) != 0) lab::put32(E.self, 0x7A3 & ~3u, lab::ret32());
}
uint32_t __fastcall M424330(void* ctx, void*, uint32_t id) {
    lab::rec(0x00424330u, ctx, id);
    const uint32_t r = lab::ret32();
    if (E.n424330++ != 0) return (uint32_t)(uintptr_t)E.gobj;                 // the second call's result is dereferenced unchecked by the original
    return (r % 4 == 0) ? 0u : (uint32_t)(uintptr_t)E.gobj;
}
uint32_t __fastcall M50A5F0(void* self, uint32_t edx) { lab::rec(0x0050A5F0u, self, edx); return lab::ret32(); }
uint32_t __cdecl M619070(const void* a, const void* b) {
    lab::rec(0x00619070u, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall M50B930(void* self, void*, uint32_t a) { lab::rec(0x0050B930u, self, a); return lab::ret32(); }
uint32_t __fastcall M464A10(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x00464A10u, self, a, b); return lab::ret32(); }
uint32_t __fastcall S173(void* self, void*, uint32_t a) { lab::rec(173, self, a); scribbleIds(); return lab::ret32(); }
uint32_t __fastcall S58(void* self, void*, uint32_t a) {
    lab::rec(58, self, a);
    scribbleIds();
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (uint32_t)(uintptr_t)E.tObj;
}
uint32_t __fastcall S406(void* self, void*, uint32_t a) { lab::rec(406, self, a); return lab::ret32(); }
uint32_t __fastcall S407(void* self, void*) { lab::rec(407, self); return lab::ret32(); }
uint32_t __fastcall S417(void* self, void*) { lab::rec(417, self); return lab::ret32(); }
uint32_t __fastcall S398(void* self, void*, uint32_t a) { lab::rec(398, self, a); return lab::ret32(); }
uint32_t __fastcall S397(void* self, void*, uint32_t a) { lab::rec(397, self, a); return lab::ret32(); }
uint32_t __fastcall T34(void* self, void*) { lab::rec(0x3400, self); return lab::ret32(); }
uint32_t __fastcall A34(void* self, void*, const void* name, uint32_t* out) {
    lab::rec(34, self, (uint32_t)(uintptr_t)name);
    *out = (E.outMode & 1) ? lab::get32(E.rec7a9, 0x48) : lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall V23(void* self, void*, const void* s) { lab::rec(23, self, (uint32_t)(uintptr_t)s); return lab::ret32(); }
uint32_t __cdecl H0(void* obj, uint32_t eaxIn, const void* a1, const void* a2) {
    lab::rec(0x1000u, obj, eaxIn, (uint32_t)(uintptr_t)a1, (uint32_t)(uintptr_t)a2);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M0() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H0
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0050A3D0, 529, ZTRACKLNKHM2_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);                    // RET 8
    const Fn original = (Fn)0x0050A3D0;
    lab::MockVT vtSelf, vtT, vtA2, vtSlot0, vt189c;
    vtSelf.set(173, (void*)&S173); vtSelf.set(58, (void*)&S58); vtSelf.set(406, (void*)&S406); vtSelf.set(407, (void*)&S407);
    vtSelf.set(417, (void*)&S417); vtSelf.set(398, (void*)&S398); vtSelf.set(397, (void*)&S397);
    vtT.set(34, (void*)&T34);
    vtA2.set(34, (void*)&A34);
    vtSlot0.set(0, (void*)&M0);
    vt189c.set(23, (void*)&V23);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x0050A5F0, (void*)&M50A5F0);
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x0050B930, (void*)&M50B930);
    cm.mock(0x00464A10, (void*)&M464A10);
    cm.sites({0x0050A3F9, 0x0050A434, 0x0050A45E, 0x0050A475, 0x0050A57F, 0x0050A5D4});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x800], gobj[0x20], tObj[0x100], a2obj[0x40], rec7a9[0x80], slot0obj[0x40], obj189c[0x40];
    lab::SysIf sys;
    E.self = self; E.gobj = gobj; E.tObj = tObj; E.a2obj = a2obj; E.rec7a9 = rec7a9; E.slot0obj = slot0obj; E.obj189c = obj189c; E.sys = &sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(gobj, sizeof gobj); sc.add(tObj, sizeof tObj); sc.add(a2obj, sizeof a2obj); sc.add(rec7a9, sizeof rec7a9);
    sc.add(slot0obj, sizeof slot0obj); sc.add(obj189c, sizeof obj189c);
    sys.declare(sc);

    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, gobj, sizeof gobj); lab::fill(c.rng, tObj, sizeof tObj); lab::fill(c.rng, a2obj, sizeof a2obj);
        lab::fill(c.rng, rec7a9, sizeof rec7a9); lab::fill(c.rng, slot0obj, sizeof slot0obj); lab::fill(c.rng, obj189c, sizeof obj189c);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot); lab::putp(tObj, 0, vtT.slot); lab::putp(a2obj, 0, vtA2.slot);
        lab::putp(slot0obj, 0, vtSlot0.slot); lab::putp(obj189c, 0, vt189c.slot);
        lab::putp(sys.engine, 0xAE0, slot0obj);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) == 0 ? nullptr : (void*)obj189c);
        lab::putp(gobj, 4, c.rng.below(4) == 0 ? nullptr : (void*)(gobj + 8));
        lab::putp(self, 0x7A9, c.rng.below(3) == 0 ? nullptr : (void*)rec7a9);
        // ids: distinct random words, sometimes two equal
        static const uint32_t idOffs[] = {0x734, 0x736, 0x738, 0x73A, 0x73C, 0x73E, 0x740, 0x742, 0x744, 0xF7};
        uint16_t ids[10];
        for (int k = 0; k < 10; ++k) ids[k] = (uint16_t)(0x1000 + 0x11 * k + c.rng.below(8) * 0x400);
        if (c.rng.below(4) == 0) { const uint32_t a = c.rng.below(10), b = c.rng.below(10); ids[b] = ids[a]; }
        if (c.rng.below(12) == 0) ids[1] = ids[7];                                   // 0x736 == 0x742: the second handler runs after the first block
        for (int k = 0; k < 10; ++k) { uint16_t v = ids[k]; memcpy(self + idOffs[k], &v, 2); }
        uint32_t msg;
        const uint32_t pick = c.rng.below(12);
        if (pick < 10) msg = ids[pick]; else msg = ids[c.rng.below(10)] ^ (uint16_t)(1 + c.rng.below(0xFFFE));     // 10, 11: no match
        msg |= (c.rng.u32() & 0xFFFF0000u);                                            // junk in the high half
        uint32_t arg2 = c.rng.u32();
        if ((uint16_t)msg == ids[9] && lab::get32(self, 0x7A9) != 0) arg2 = (uint32_t)(uintptr_t)a2obj;       // the last handler calls through arg2
        else if (c.rng.below(5) == 0) arg2 = 0;
        E.outMode = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { E.n424330 = 0; return original(self, msg, arg2); },
                  [&] { E.n424330 = 0; return h2::impl::ZTRACKLNKHM2_vf087(self, nullptr, msg, arg2); });
    }
}
