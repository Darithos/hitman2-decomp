// ZConditionList vtable slot 141 -- 0x0046D850 -- poll four key queries on the key-state object of the system interface and update the selection index (this->0x2C) and the flags at this->0x30 / 0x34 / 0x38.
//
//   uint32_t __thiscall ZConditionList_vf141(ZConditionList* this);          // plain RET; EAX: see below (the caller's EAX on the first path)
//
// if (this->0x20 != 1) return <entry EAX>;
// if (this->0x30 == 0) {
//     if (this->0x38 (byte) != 0) {                                          // initialise this->0x2C from a scene lookup
//         sys = [0x006A8C64];                                                // g_pSysInterface (global POINTER, used unchecked; re-read below)
//         scene = 0x00422270(sys->0x98);                                      // __thiscall, plain RET: lea eax,[ecx+0x1C4B]
//         X = 0;  scene->vf34(0x00684EB4 /*address of a string*/, &X);        // vtable +0x88, 2 stack args; X is a local dword
//         obj = 0x00424330([0x006A8C64]->0x98, X);  if (!obj) return 0;       // GeomRefToPtr (__thiscall RET 4, writes the whole EAX)
//         Y = {0,0,0};  obj->vf34(&Y);                                        // 12 bytes
//         this->0x2C = this->vf144(&Y);                                       // vtable +0x240 on this, 1 stack arg (the address of Y); EAX = the result
//     }
//     k = [0x006A8C64]->0x1704;                                              // the key-state object (a pointer inside the system interface), vtable +0x38 = IsKey(name, 0): AL
//     if (k->vf14(0x00686968, 0) & 0xFF) { i = ++this->0x2C; n = this->0x28->8; if (i > n - 1 /*unsigned*/) this->0x2C = n - 1; }
//     if (k'->vf14(0x00686960, 0) & 0xFF) { if ((int)--this->0x2C < 0) this->0x2C = 0; }
// }
// if (k'->vf14(0x00686958, 0) & 0xFF) { if (this->0x30 == 0) this->0x30 = 1; else this->0x34 = 1; }
// r = k'->vf14(0x0068693C, 0);  if (r & 0xFF) { this->0x38 = (this->0x38 == 0); return (r & 0xFFFFFF00) | this->0x38_new; }  return r;
// (k' = [0x006A8C64]->0x1704 re-read from the global each time.)
//
// EAX AT THE RET (entry-EAX + callee-EAX): the first path returns the caller's EAX unchanged (`entryEax`). Otherwise EAX is the result of the last key query (`vtable +0x38`), whose class is
// unknown and which returns only AL: the upper bytes of EAX are the EAX it was called with. EAX at those calls: the system-interface pointer for the 2nd..4th query (`mov eax,[g]` before
// `mov ecx,[eax+0x1704]`), and for the first query whatever the preceding code left (0 after a zero `this->0x30` test + zero byte, or the 0x240 call's result). All five virtual calls whose result
// matters therefore go through naked thunks preloading ECX and EAX like the original; 0x00422270 / 0x00424330 write EAX completely. On the setup path the return value of the 0x240 call
// stays in EAX (stored to this->0x2C) and is what the first key query is called with.
// Original frame: `sub esp,0x10`: X = esp0-0x10, Y = esp0-0xC..esp0 (12 bytes, ends at the return address).
// Global read: 0x006A8C64 (pointer, 6 reads). Address-of: 0x00684EB4 / 0x00686968 / 0x00686960 / 0x00686958 / 0x0068693C (string constants, passed through).
// Verified in the function lab (tests/lab/ZConditionList_vf141.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZConditionList_vf141_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with TWO stack arguments
__declspec(naked) uint32_t __stdcall ZConditionList_vf141_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
// key query k->vf14(name, 0): mov eax,[g] ; mov ecx,[eax+0x1704] ; mov edx,[ecx] ; push 0 ; push name ; call [edx+0x38]   (EAX = the system-interface pointer at the call)
uint32_t keyQuery(uint32_t name) {
    void* const sysp = h2::gp(0x006A8C64);                               // `mov eax,[g]`: read once
    const uint32_t sysv = ptrBits(sysp);
    void* const key = h2::rdp(sysp, 0x1704);
    return ZConditionList_vf141_CallEax2(slotFn(key, 14), ptrBits(key), sysv, name, 0u);
}
} // namespace

uint32_t __fastcall ZConditionList_vf141(void* self, uint32_t entryEax) {
    volatile uint32_t frame[4];                                          // sub esp,0x10: X = frame[0], Y = frame[1..3]
    for (int i = 0; i < 4; ++i) frame[i] = 0;
    if (h2::rd<uint32_t>(self, 0x20) != 1) return entryEax;
    uint32_t eax = h2::rd<uint32_t>(self, 0x30);
    if (eax == 0) {
        const uint32_t al = h2::rd<uint8_t>(self, 0x38);
        eax = al;                                                        // mov al,[esi+0x38] with EAX = 0
        if (al != 0) {
            void* const sys = h2::gp(0x006A8C64);
            void* const scene = h2::callThis<void*>(0x00422270, h2::rdp(sys, 0x98));
            const uint32_t xp = ptrBits(const_cast<uint32_t*>(&frame[0]));
            const uint32_t yp = ptrBits(const_cast<uint32_t*>(&frame[1]));
            frame[0] = 0;
            h2::vcall<uint32_t>(scene, 34, ptrBits(h2::gaddr(0x00684EB4)), xp);
            const uint32_t x = frame[0];
            const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, geo, x)));
            if (obj == nullptr) return 0u;
            frame[1] = 0; frame[2] = 0; frame[3] = 0;
            h2::vcall<uint32_t>(obj, 34, yp);
            eax = ZConditionList_vf141_CallEax1(slotFn(self, 144), ptrBits(self), yp, yp);
            h2::wr<uint32_t>(self, 0x2C, eax);
        }
        {
            // first query: `mov ecx,[g] ; mov ecx,[ecx+0x1704]` -- EAX is whatever the code above left
            void* const key = h2::rdp(h2::gp(0x006A8C64), 0x1704);
            const uint32_t r = ZConditionList_vf141_CallEax2(slotFn(key, 14), ptrBits(key), eax, 0x00686968u, 0u);
            eax = r;
            if ((r & 0xFFu) != 0) {
                uint32_t i = h2::rd<uint32_t>(self, 0x2C) + 1u;
                h2::wr<uint32_t>(self, 0x2C, i);
                const void* const lst = h2::rdp(self, 0x28);
                const uint32_t n = h2::rd<uint32_t>(lst, 8);
                if (i > n - 1u) h2::wr<uint32_t>(self, 0x2C, n - 1u);
            }
        }
        {
            const uint32_t r = keyQuery(0x00686960u);
            if ((r & 0xFFu) != 0) {
                const uint32_t v = h2::rd<uint32_t>(self, 0x2C) - 1u;
                h2::wr<uint32_t>(self, 0x2C, v);
                if (static_cast<int32_t>(v) < 0) h2::wr<uint32_t>(self, 0x2C, 0u);
            }
        }
    }
    {
        const uint32_t r = keyQuery(0x00686958u);
        if ((r & 0xFFu) != 0) {
            if (h2::rd<uint32_t>(self, 0x30) == 0) h2::wr<uint32_t>(self, 0x30, 1u);
            else h2::wr<uint32_t>(self, 0x34, 1u);
        }
    }
    const uint32_t r4 = keyQuery(0x0068693Cu);
    if ((r4 & 0xFFu) == 0) return r4;
    const uint32_t al = (h2::rd<uint8_t>(self, 0x38) == 0) ? 1u : 0u;
    h2::wr<uint8_t>(self, 0x38, static_cast<uint8_t>(al));
    return (r4 & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
