// ZWINDOW::vf048 -- 0x004C40C0 -- run the ZGEOM part (0x0043D200), then talk to this window's owner object (vtable +0x2A8): flag == 0 passes it vf177's object, flag != 0
// passes it the object returned by its vf181 when that object is this window or one of its descendants (the guesses about meaning are not part of the contract).
//
//   uint32_t __thiscall ZWINDOW_vf048(ZWINDOW* this, uint32_t flag);          // RET 4; only the LOW BYTE of `flag` is tested (`test bl, bl`); EAX as described below
//
// 0x0043D200(this, flag)                 (__thiscall, RET 4 -- a thunk to 0x005BC210; the full dword is passed on; result ignored)
// if ((flag & 0xFF) == 0) {
//     v = this.vf177();                  (vtable +0x2C4)
//     if (v == 0) return 0;              (EAX = v = 0)
//     return this.vf170()->vf180(v);     (vtable +0x2A8 gives the manager; +0x2D0 of the manager, one stack arg; EAX = its result)
// }
// head = this.vf170()->vf181();          (manager vtable +0x2D4, no args; a guess: the manager's current focus object)
// if (head == 0) return 0;               (EAX = 0)
// for (p = head; p != this; ) { p = p->vf9(); if (p == 0) return 0; }   (vtable +0x24 = parent; walk up from head until `this` or the root; the first compare is before any call)
// return this.vf170()->vf182(head, 1);   (manager vtable +0x2D8, two stack args: head, 1; EAX = its result; `this`'s vtable is re-read for the second vf170 call)
// All EAX values are fully defined by the original (call results or 0).
//
// EAX AT THE MANAGER CALLS (HOOKED in the played set; fixed 2026-10-11): the original reaches each `CALL [EDX+disp]` on the manager with EAX = the manager pointer (the vf170 result stays in EAX
// through `MOV EDX,[EAX]` / `MOV ECX,EAX`), and a manager method that returns without writing EAX completely hands that pointer back (0x004070F0 of ZBoxPrimitive / ZWinGfxHandler is
// `xor al,al ; ret`, for instance, and the ZWINDOW code cannot know the manager's class: it is whatever object this window's id resolves to). The results of vf180 (+0x2D0) and vf182 (+0x2D8) are
// the function's result; the result of vf181 (+0x2D4) is the `head` object that is compared / walked. A plain C++ vcall returns whatever EAX the compiler had, so those three calls go through small
// naked thunks (ZWINDOW_vf048_CallMgr0 / CallMgr1 / CallMgr2) that load ECX = EAX = manager, read its vtable into EDX and push the arguments, exactly like the original.
// The other virtual calls need no preload: `this` is always a ZWINDOW (0x004C40C0 sits only in the ZWINDOW vtable) whose slots 170 / 177 (0x004C4220, 0x004C3F70) write EAX completely, and so does
// the vf9 target (0x0043EDE0) of the objects in the parent chain.
// Verified in the function lab (tests/lab/ZWINDOW_vf048.cpp), full EAX compared; the manager's mocks are naked EAX pass-throughs that sometimes write no / only the low byte of EAX.
// (MSVC 2022 /O2 happens to keep EAX = manager across a plain `vcall` here -- it loads the vtable into EDX -- so the lab does not fail on a plain call by itself; the thunks make the
// result independent of code generation. A deliberately wrong preload, e.g. EAX = the vtable pointer, does fail the lab at each of the three calls.)
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, mgr ; mov eax, ecx ; mov edx, [eax] ; call [edx + 0x2D4]   (vtable slot 181, __thiscall, no stack arguments, plain RET; this thunk pops its own dword)
__declspec(naked) uint32_t __stdcall ZWINDOW_vf048_CallMgr0(void* mgr) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2D4]
        ret  4
    }
}
// mov ecx, mgr ; mov eax, ecx ; mov edx, [eax] ; push v ; call [edx + 0x2D0]   (vtable slot 180, one stack argument, RET 4; this thunk pops its own two dwords)
__declspec(naked) uint32_t __stdcall ZWINDOW_vf048_CallMgr1(void* mgr, uint32_t v) {
    __asm {
        push dword ptr [esp + 8]                            // v
        mov  ecx, [esp + 8]                                 // mgr
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2D0]
        ret  8
    }
}
// mov ecx, mgr ; mov eax, ecx ; mov edx, [eax] ; push flag ; push head ; call [edx + 0x2D8]   (vtable slot 182, two stack arguments, RET 8; this thunk pops its own three dwords)
__declspec(naked) uint32_t __stdcall ZWINDOW_vf048_CallMgr2(void* mgr, void* head, uint32_t flag) {
    __asm {
        push dword ptr [esp + 12]                           // flag
        push dword ptr [esp + 12]                           // head   (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        mov  ecx, [esp + 12]                                // mgr
        mov  eax, ecx
        mov  edx, [eax]
        call dword ptr [edx + 0x2D8]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZWINDOW_vf048(void* self, void* /*edx*/, uint32_t flag) {
    h2::callThis<void>(0x0043D200, self, flag);
    if ((flag & 0xFFu) == 0u) {
        const uint32_t v = h2::vcall<uint32_t>(self, 177);
        if (v == 0u) return 0u;
        void* const mgr = h2::vcall<void*>(self, 170);
        return ZWINDOW_vf048_CallMgr1(mgr, v);
    }
    void* const mgr = h2::vcall<void*>(self, 170);
    void* const head = reinterpret_cast<void*>(static_cast<uintptr_t>(ZWINDOW_vf048_CallMgr0(mgr)));
    if (head == nullptr) return 0u;
    void* p = head;
    while (p != self) {
        p = h2::vcall<void*>(p, 9);
        if (p == nullptr) return 0u;
    }
    void* const mgr2 = h2::vcall<void*>(self, 170);
    return ZWINDOW_vf048_CallMgr2(mgr2, head, 1u);
}

} // namespace h2::impl
