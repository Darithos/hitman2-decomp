// Differential test: ZBOXSTDOBJ_vf110 (0x0046AF70) against the original code. Lab v2 + global fixtures g_pSysInterface (0x006A8C64, sysif.h) and the pool descriptor pointer 0x006A8C58.
// A stream loader: allocate the replacement object by name (slot 2 of [[sys+0x98]+4]), ask the pool descriptor (vtable slot 7) whether it owns this object / the new one, call the
// descriptor's function pointer ([g+8], `call eax`) or read the header dword before the object (slot 41 when it is zero), then slots 128 / 9 / 155 / 30 / 0, and finally 0x005BBFA0.
//   * the local frame (0x30 bytes: B = frame, A = frame + 0x0C) is filled by the 0x005BCCA0 mock with 12 + 36 scripted bytes (the whole frame); the slot-30 mock logs the BYTES behind
//     both pointers and the pointers' distance (stack addresses differ between the two runs, so they are never logged);
//   * every call whose EAX matters is a NAKED pass-through that returns its ENTRY EAX unchanged some of the time: slot 2 (EAX = name; passes through only when that is a valid
//     name block), slot 7 twice (EAX = vtable of g / the slot-30 result), the function pointer [g+8] (EAX = its own address), slot 30 (EAX = &B), the final 0x005BBFA0 (EAX = e);
//   * both pool_header branches are driven for `this` and for the new object: [g+8] zero / non-zero, range test lo <= p < hi at its boundaries, header dword zero / non-zero.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBOXSTDOBJ_vf110.cpp"

namespace {
uint8_t* g_nameBlk = nullptr;
uint8_t* g_made = nullptr;
uint8_t* g_xobj = nullptr;
bool g_pass = false;                         // the slot-2 mock hands back its entry EAX (= the valid name block) when the name is given

uint32_t __cdecl H2(void* self, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(2u, self, a0, a1, a2, a3);
    const uint32_t r = lab::ret32();
    (void)r;
    if (g_pass && eaxIn == (uint32_t)(uintptr_t)g_nameBlk) return eaxIn;
    return (uint32_t)(uintptr_t)g_made;
}
__declspec(naked) void Mock2() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H2
        add  esp, 24
        ret  16
    }
}
uint32_t __cdecl H7(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(7u, self, a0);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return 0;
        case 2: return lab::ret32() | 1u;
        default: return lab::ret32();
    }
}
__declspec(naked) void Mock7() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H7
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HF(void* self, uint32_t eaxIn) {
    lab::rec(0xF0F0u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MockF() {
    __asm {
        push eax
        push ecx
        call HF
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H30(void* self, uint32_t eaxIn, const uint8_t* A, const uint8_t* B) {
    lab::rec(30u, self, (uint32_t)(A - B));
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(lab::get32(A, k * 4));          // the matrix by value
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(B, k * 4));          // the position by value
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock30() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H30
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall M9(void* self, void*) {
    lab::rec(9u, self);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_xobj;
}
uint32_t __fastcall M5BCCA0(void* self, void*, uint8_t* A, uint8_t* B) {
    lab::rec(0x005BCCA0u, self, (uint32_t)(A - B));
    for (int k = 0; k < 9; ++k) lab::put32(A, k * 4, lab::ret32());                      // 36 bytes: up to the end of the 0x30-byte frame
    for (int k = 0; k < 3; ++k) lab::put32(B, k * 4, lab::ret32());                      // 12 bytes
    return lab::ret32();
}
uint32_t __cdecl HBF(void* self, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    lab::rec(0x005BBFA0u, self, a0, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M5BBFA0() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HBF
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0046AF70, 365, ZBOXSTDOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0046AF70;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x005BCCA0, (void*)&M5BCCA0);
    cm.mock(0x005BAA20, (void*)&lab::MockU32<0x005BAA20, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&M5BBFA0);
    cm.sites({0x0046AF7D, 0x0046AF84, 0x0046AF99, 0x0046B03A, 0x0046B055, 0x0046B0CF});
    if (!cm.ok()) c.fail("call mock setup failed");

    lab::MockVT svt, nvt, xvt, avt, gvt;
    svt.set(0, (void*)&lab::MockU32<0>::fn);
    svt.set(9, (void*)&M9);
    nvt.set(128, (void*)&lab::MockU32<128, uint32_t>::fn);
    nvt.set(30, (void*)&Mock30);
    xvt.set(155, (void*)&lab::MockU32<155, uint32_t, uint32_t, uint32_t>::fn);
    avt.set(2, (void*)&Mock2);
    gvt.set(7, (void*)&Mock7);
    gvt.set(41, (void*)&lab::MockU32<41, uint32_t>::fn);

    alignas(16) uint8_t selfBlk[0x100];
    alignas(16) uint8_t objA[0x100];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t nameBlk[0x100];
    alignas(16) uint8_t madeBlk[0x100];
    alignas(16) uint8_t newBlk[0x100];
    alignas(16) uint8_t newBlk2[0x100];
    alignas(16) uint8_t xobj[0x40];
    alignas(16) uint8_t allocObj[0x40];
    alignas(16) uint8_t g58blk[0x80];
    uint8_t* const self = selfBlk + 0x10;
    uint8_t* const nobjA = newBlk + 0x10;
    uint8_t* const nobjB = newBlk2 + 0x10;
    g_nameBlk = nameBlk;
    g_made = madeBlk;
    g_xobj = xobj;

    lab::SysIf sys;
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(objA, sizeof objA);
    sc.add(stream, sizeof stream);
    sc.add(nameBlk, sizeof nameBlk);
    sc.add(madeBlk, sizeof madeBlk);
    sc.add(newBlk, sizeof newBlk);
    sc.add(newBlk2, sizeof newBlk2);
    sc.add(xobj, sizeof xobj);
    sc.add(allocObj, sizeof allocObj);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g58blk, sizeof g58blk);

    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, nameBlk, sizeof nameBlk);
        lab::fill(c.rng, madeBlk, sizeof madeBlk);
        lab::fill(c.rng, newBlk, sizeof newBlk);
        lab::fill(c.rng, newBlk2, sizeof newBlk2);
        lab::fill(c.rng, xobj, sizeof xobj);
        lab::fill(c.rng, allocObj, sizeof allocObj);
        lab::fill(c.rng, g58blk, sizeof g58blk);
        sys.fill(c.rng);

        lab::putp(self, 0, svt.slot);
        lab::putp(self, 8, objA);
        lab::putp(nobjA, 0, nvt.slot);
        lab::putp(nobjB, 0, nvt.slot);
        lab::putp(nobjA, 8, (c.rng.u32() & 1) ? (void*)objA : (void*)stream);      // ECX for 0x005BAA20 / 0x005BBFA0: any pointer
        lab::putp(nobjB, 8, (c.rng.u32() & 1) ? (void*)objA : (void*)stream);
        lab::putp(nameBlk, 0x54, nobjB);                                           // the object the pass-through of EAX = name leads to
        lab::putp(madeBlk, 0x54, nobjA);                                           // the object a real allocator result leads to
        lab::putp(xobj, 0, xvt.slot);
        lab::putp(allocObj, 0, avt.slot);
        lab::putp(sys.engine, 4, allocObj);
        lab::putp(g58blk, 0, gvt.slot);
        // name: this->4 is the valid name block, or 0 (the default string 0x00684A94)
        const bool named = (c.rng.u32() & 1) != 0;
        lab::putp(self, 4, named ? (void*)nameBlk : nullptr);
        g_pass = (c.rng.u32() & 1) != 0;
        uint8_t* const nobj = (named && g_pass) ? nobjB : nobjA;                  // the object the function ends up using (edi)
        // header dwords before `this` and before the new objects: zero half of the time
        if (c.rng.u32() & 1) lab::put32(self, (size_t)-4, 0);
        if (c.rng.u32() & 1) lab::put32(nobjA, (size_t)-4, 0);
        if (c.rng.u32() & 1) lab::put32(nobjB, (size_t)-4, 0);
        // the pool descriptor: function pointer and range
        const uint32_t sA = (uint32_t)(uintptr_t)self, sN = (uint32_t)(uintptr_t)nobj;
        lab::put32(g58blk, 8, (c.rng.u32() % 5 == 0) ? 0u : (uint32_t)(uintptr_t)&MockF);
        uint32_t lo, hi;
        switch (c.rng.u32() % 10) {
            case 0: lo = sA; hi = sA + 1; break;                    // this only (lo == this: not skipped)
            case 1: lo = sA + 1; hi = 0xFFFFFFFFu; break;
            case 2: lo = 0; hi = sA; break;                         // this == hi: skipped
            case 3: lo = 0; hi = 0xFFFFFFFFu; break;                // both
            case 4: lo = sN; hi = sN + 1; break;                    // the new object only
            case 5: lo = sN + 1; hi = 0xFFFFFFFFu; break;
            case 6: lo = 0; hi = sN; break;
            case 7: lo = 0; hi = 0; break;
            case 8: lo = sA < sN ? sA : sN; hi = (sA < sN ? sN : sA) + 1; break;
            default: lo = c.rng.u32(); hi = c.rng.u32(); break;
        }
        lab::put32(g58blk, 0xC, lo);
        lab::put32(g58blk, 0x10, hi);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZBOXSTDOBJ_vf110(self, nullptr, stream); });
    }
    g_nameBlk = g_made = g_xobj = nullptr;
}
