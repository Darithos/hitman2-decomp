// FUN_00585f60 -- 0x00585F60 -- actor_if.cpp (module guess, account r1225c; referenced only by the pointer immediate `push 0x585F60` at
// 0x00584F03 (row 00584DB0), which hands it to 0x00584D70 = the script interface's method registration (50-slot table 0x006B5F38); no direct
// caller): script-interface method, the sibling of 0x00585D30 / 0x00585E00 without their extra steps. It finds the object named by
// argument 0 (0x00424330 on the engine object [g_pSysInterface+0x98]); if none, it calls [this+0x18]->vf9(); else it gets the object's
// matrix + position (ZGEOM vf33), if the object is a 0x2000E1 (ZGEOM vf115 = IsA) calls 0x00585C10(obj, &m, &p) on this, and ends with
// [this+0x18]->vf211(&m, &p).
//
//   uint32_t __thiscall FUN_00585f60(void* this, ScriptArgs* a1);   // RET 4; ECX = this (copied to EDI at 0x00585F6C before any other use)
//
//   desc = a1->+4;                                    // {cell -> data block, index +4, count +8}
//   if (desc->count != 0) e = *(desc->cell) + desc->index * 8;
//   else { h = [0x006A8C88]; if (h) { h(); e = a1; } else { INT3; e = 0; } }   // null-handler hook; after a resumed INT3 EAX = 0 (faults)
//   obj = 0x00424330(engine, *e);                      // __thiscall, RET 4 (its own thunk `mov ecx,[ecx+4] ; jmp 0x00428470`)
//   if (!obj) return [this+0x18]->vf9();               // slot 9 (+0x24), pops 0
//   char loc[0x30];                                    // +0x00 vector (12 bytes), +0x0C 3x3 matrix (0x24 bytes): the original's whole frame (R2)
//   obj->vf33(loc + 0x0C, loc);                        // ZGEOM vf33 (RET 8): matrix + position out
//   if (obj->vf115(0x2000E1) & 0xFF) 0x00585C10(this, obj, loc + 0x0C, loc);   // __thiscall, RET 12
//   return [this+0x18]->vf211(loc + 0x0C, loc);       // slot 211 (+0x34C), pops 2
//
// EAX AT THE RET: the result of vf211 or of vf9 (virtual results on a pointer loaded from this+0x18: callee-EAX rule). Both are entered through
// a naked thunk with EAX = the receiver's vtable pointer, as the original has it (`mov eax,[ecx] ; call [eax+N]`), and the thunk TAIL-jumps
// into the slot, so the slot's own RET pops its stack arguments (computed tail jump kept as `jmp`, R9).
// Pop counts (frame evidence of the original): vf9 pops 0 and vf211 pops 2 (each followed directly by `pop edi ; pop esi ; add esp,0x30 ;
// ret 4`); vf33 + vf115 pop 12 together (`lea ecx,[esp+8]` / `[esp+0x18]` at 0x00585FD4 name the same locals as at 0x00585FAF), the split
// 8 / 4 is read from the receiver family: the object 0x00424330 returns is a ZGEOM (ZGEOM_vf033 0x0043D140 RET 8, ZGEOM_vf115 0x0043E880 RET 4).
// Receivers of vf9 / vf211 ([this+0x18]): class not known from this code (`receiver unknown slot 9 / 211`).
// Handler 0x006A8C88: called as a `void(*)()` with no argument (as in CBar_dtor_CBar); the registers it is entered with differ from the original.
// The 0x30-byte local is uninitialised until vf33 writes it (ZGEOM vf33 copies a full matrix and vector); nothing here reads it itself.
// Globals: 0x006A8C64 (pointer, read once on the lookup path), 0x006A8C88 (read once, only when the count is 0). Size 179 (0x00585F60..0x00586012).
// Verified in the function lab (tests/lab/FUN_00585f60.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// Virtual call with EAX = the receiver's vtable pointer (the original's EAX at the call site): ECX = receiver, EDX = slot byte offset.
// Tail jump: the slot returns straight to our caller and pops its own stack arguments.
__declspec(naked) uint32_t __fastcall FUN_00585f60_VcallEax0(void* /*obj*/, uint32_t /*slotOff*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        jmp  dword ptr [eax + edx]
    }
}
__declspec(naked) uint32_t __fastcall FUN_00585f60_VcallEax2(void* /*obj*/, uint32_t /*slotOff*/, void* /*a*/, void* /*b*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        jmp  dword ptr [eax + edx]
    }
}
} // namespace

uint32_t __fastcall FUN_00585f60(void* self, void* /*edx*/, void* a1) {
    const void* desc = h2::rdp(a1, 4);
    const uint8_t* elem;
    if (h2::rd<uint32_t>(desc, 8) != 0u) {
        const void* cell = h2::rdp(desc, 0);
        const uint32_t index = h2::rd<uint32_t>(desc, 4);
        elem = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(cell, 0) + index * 8u));
    } else {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) {
            reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(handler))();
            elem = static_cast<const uint8_t*>(a1);
        } else {
            __debugbreak();                       // the original's INT3 at 0x00585F92; after a resumed trap EAX = 0
            elem = nullptr;
        }
    }
    const uint32_t key = h2::rd<uint32_t>(elem, 0);
    void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* obj = h2::callThis<void*>(0x00424330, engine, key);
    if (obj == nullptr) return FUN_00585f60_VcallEax0(h2::rdp(self, 0x18), 0x24u);
    uint8_t loc[0x30];                            // +0x00 vector, +0x0C matrix (the original's `sub esp,0x30`)
    h2::vcall<uint32_t>(obj, 33, static_cast<void*>(loc + 0x0C), static_cast<void*>(loc));
    if ((h2::vcall<uint32_t>(obj, 115, 0x2000E1u) & 0xFFu) != 0u)
        h2::callThis<uint32_t>(0x00585C10, self, obj, static_cast<void*>(loc + 0x0C), static_cast<void*>(loc));
    return FUN_00585f60_VcallEax2(h2::rdp(self, 0x18), 0x34Cu, loc + 0x0C, loc);
}

} // namespace h2::impl
