// ZSHOTOBJ vtable slot 87 -- 0x00487AF0 -- message handler: when the 16-bit message id equals this+0x55, copy two floats of the shot's target object into this+0x20 / this+0x28,
// report the object's geometry references through this->vf132 and, when the object can give a vector, pass it with a float and a value of the target to this->vf131; then this->vf85().
//
//   uint32_t __thiscall ZSHOTOBJ_vf087(ZSHOTOBJ* this, uint32_t msg, void* obj);        // RET 8; EAX = 0 (`xor eax,eax`, a full write) on both exits
//
// if ((uint16_t)msg != *(uint16_t*)(this+0x55)) return 0;                              // cmp ax,[esi+0x55]
// this->vf128();                                                                       // [this]+0x200, RET 0, result ignored
// B = obj->vf203();           [EAX = obj's vtable pointer at the call]                 // 0x32C, RET 0; B is used unchecked as an object pointer
// vt = [this];                                                                         // read HERE (after vf203), kept in EBP: used for the vf132 call, not re-read
// r0 = obj->vf180();          [EAX = B]                                                // 0x2D0, RET 0; result passed on
// r1 = 0x00424310([[0x006A8C64]+0x98], r0);                                            // GeomPtrToRef: __thiscall, RET 4 (jmp 0x004283E0); g_pSysInterface read
// r2 = 0x00424310([[0x006A8C64]+0x98], obj);                                           // ... and RE-READ; r1 stays on the stack (the original's `push eax` before `push edi`)
// vt[0x210/4](this, r2, r1);                                                           // vf132, RET 8: the leftover r1 is its second argument
// this+0x20 = (float)(B->vf201() * [0x0063BD34]);     [x87: call, fmul dword ptr [..], fstp dword ptr [this+0x20]; EAX = r of vf132]   // 0x324, float result in ST0
// this+0x28 = (float)B->vf203();                      [EAX = B's vtable pointer]                                                       // 0x32C, float result in ST0
// uint8_t buf[12];                                                                      // the original's 12-byte local, directly below the return address
// al = obj->vf194(buf);       [EAX = &buf]                                             // 0x308, RET 4; only AL is tested, the full EAX is kept for the next call
// if (al) {
//     vt2 = [this];                                                                    // read here, kept in EBP across the next two calls
//     e = B->vf195();         [EAX = the full result of vf194]                         // 0x30C, RET 0; result passed on
//     f = (float)obj->vf199();    [EAX = obj's vtable pointer]                         // 0x31C, NO arguments, float result in ST0, stored once with fstp dword ptr [esp]
//     vt2[0x20C/4](this, buf, f, e);                                                   // vf131, THREE arguments: the real 0x00487CB0 is RET 0xC. `push e` before the vf199 call
//                                                                                      // is vf131's third argument (the lea that follows reads [esp+0x18] = buf with e still pushed)
// 2026-11-18: read before as vf199(e) + vf131(buf + 4, f). The pops add up the same and the lab mocks shared the reading, so the lab passed; in the game the real slot 131 popped
// one argument more than the source pushed (the former crash of this function). Found by tools/audit_mock_pops.py (the mock for slot 131 popped 2, the real target pops 3).
// }
// this->vf85();                                                                        // [this]+0x154, RET 0, result ignored; the vtable is read fresh
// return 0;
//
// Callee-EAX and x87: the results of vf203 / vf180 / vf195 are used as pointers / arguments, the receivers are unknown classes whose slots 203 / 180 / 195 may return without writing EAX
// (e.g. 0x403FE0 is a bare `ret`), so those calls go through naked preload thunks with EAX exactly as the original has it at each call site. The three float results stay in ST0 in the
// original until the fmul / fstp that follows: the thunks do the `call; fmul; fstp` themselves (no extra rounding to float or double, whatever the live precision control is).
// vf194 is a getter that writes only AL (or not even that on foreign classes): its result goes through a thunk with EAX = &buf like the original (a stack address; the lab mock for it never
// returns the entry EAX because the two runs have different stack addresses). The calls on `this` (vf128, vf132, vf131, vf85) have ignored results.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZSHOTOBJ_vf087.cpp) at precision control 24, 53 and 64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn                         (__thiscall virtual method, no stack arguments, may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZSHOTOBJ_vf087_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        ret 12
    }
}
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn               (one stack argument)
__declspec(naked) uint32_t __stdcall ZSHOTOBJ_vf087_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov edx, [esp + 8]
        mov ecx, [esp + 12]
        mov eax, [esp + 16]
        call edx
        ret 16
    }
}
// mov ecx,ecxv ; mov eax,eaxIn ; call fn ; fmul dword ptr [kaddr] ; fstp dword ptr [dst]     (float result in ST0, no stack arguments)
__declspec(naked) void __stdcall ZSHOTOBJ_vf087_CallFMulStore(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t kaddr, float* dst) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        mov eax, [esp + 16]
        fmul dword ptr [eax]
        mov eax, [esp + 20]
        fstp dword ptr [eax]
        ret 20
    }
}
// mov ecx,ecxv ; mov eax,eaxIn ; call fn ; fstp dword ptr [dst]
__declspec(naked) void __stdcall ZSHOTOBJ_vf087_CallFStore(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, float* dst) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        mov eax, [esp + 16]
        fstp dword ptr [eax]
        ret 16
    }
}
uint32_t ZSHOTOBJ_vf087_slot(uint32_t obj, unsigned slot) {
    const void* o = reinterpret_cast<const void*>(static_cast<uintptr_t>(obj));
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(o, 0))), slot * 4);
}
uint32_t ZSHOTOBJ_vf087_ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZSHOTOBJ_vf087(void* self, void* /*edx*/, uint32_t msg, void* obj) {
    if (static_cast<uint16_t>(msg) != h2::rd<uint16_t>(self, 0x55)) return 0u;
    h2::vcall<uint32_t>(self, 0x200 / 4);
    const uint32_t edi = ZSHOTOBJ_vf087_ptrBits(obj);
    const uint32_t objVt = h2::rd<uint32_t>(obj, 0);
    const uint32_t ebx = ZSHOTOBJ_vf087_CallEax0(ZSHOTOBJ_vf087_slot(edi, 0x32C / 4), edi, objVt);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                           // EBP
    const uint32_t r0 = ZSHOTOBJ_vf087_CallEax0(ZSHOTOBJ_vf087_slot(edi, 0x2D0 / 4), edi, ebx);
    void* const engine1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, engine1, r0);
    void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, engine2, obj);
    const uint32_t fn132 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x210);
    const uint32_t r132 = reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn132))(self, r2, r1);
    ZSHOTOBJ_vf087_CallFMulStore(ZSHOTOBJ_vf087_slot(ebx, 0x324 / 4), ebx, r132, 0x0063BD34u, reinterpret_cast<float*>(static_cast<uint8_t*>(self) + 0x20));
    const void* const ebxp = reinterpret_cast<const void*>(static_cast<uintptr_t>(ebx));
    ZSHOTOBJ_vf087_CallFStore(ZSHOTOBJ_vf087_slot(ebx, 0x32C / 4), ebx, h2::rd<uint32_t>(ebxp, 0), reinterpret_cast<float*>(static_cast<uint8_t*>(self) + 0x28));
    uint8_t buf[12];                                                                         // the original's local area: `sub esp,0xc`
    const uint32_t bufBits = ZSHOTOBJ_vf087_ptrBits(buf);
    const uint32_t r194 = ZSHOTOBJ_vf087_CallEax1(ZSHOTOBJ_vf087_slot(edi, 0x308 / 4), edi, bufBits, bufBits);
    if ((r194 & 0xFFu) != 0) {
        const uint32_t vt2 = h2::rd<uint32_t>(self, 0);                                      // EBP, re-read
        const uint32_t e = ZSHOTOBJ_vf087_CallEax0(ZSHOTOBJ_vf087_slot(ebx, 0x30C / 4), ebx, r194);
        float f;
        ZSHOTOBJ_vf087_CallFStore(ZSHOTOBJ_vf087_slot(edi, 0x31C / 4), edi, h2::rd<uint32_t>(obj, 0), &f);
        const uint32_t fn131 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt2)), 0x20C);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn131))(self, bufBits, h2::rd<uint32_t>(&f, 0), e);
    }
    h2::vcall<uint32_t>(self, 0x154 / 4);
    return 0u;
}

} // namespace h2::impl
