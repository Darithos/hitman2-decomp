// ZBUTTON vtable slot 82 -- 0x004BEB40 -- lazily resolve two resources through the object at g_pSysInterface+0x189C, then tail-jump to 0x004BF0B0.
//
//   uint32_t __thiscall ZBUTTON_vf082(ZBUTTON* this);          // RET 0 (0x004BF0B0 is a plain `ret`); EAX = 0x004BF0B0's EAX
//
//   sys = [0x006A8C64];  mgr = [sys + 0x189C];                  // g_pSysInterface (POINTER global); mgr is an object with a vtable (may be null)
//   if (mgr != 0) {
//       if (!(this->0xAC != 0 && this->0xB0 != 0)) {             // nothing to do when both are already set
//           h = mgr.vf25(&0x68AE70);                             // +0x64, 1 stack arg (address of a global string); EAX at the call = 0
//           if (this->0xAC == 0) {                               // re-read; sys and mgr RE-READ from the global before the call
//               mgr = [[0x006A8C64] + 0x189C];  this->0xAC = mgr.vf24(h, &0x68AE64);        // +0x60, 2 stack args (h pushed LAST = first); EAX at the call = sys
//           }
//           if (this->0xB0 == 0) {
//               mgr = [[0x006A8C64] + 0x189C];  this->0xB0 = mgr.vf24(h, &0x68AE58);
//           }
//       }
//   }
//   return 0x004BF0B0(this);                                     // tail jump, ECX = this
//
// EAX AT THE TAIL JUMP (the callee 0x004BF0B0 gets it and returns it if it writes nothing; every virtual call can be any class): tracked exactly like the original:
//   mgr == 0                         -> EAX = sys (the global's value);        both fields already set -> EAX = this->0xB0 (non-zero);
//   after vf25                       -> EAX = vf25's result (preloaded EAX = 0 at the call, because EAX is the zero just tested); this->0xAC set -> EAX = the vf24 result,
//   else (this->0xAC != 0) EAX = this->0xAC (non-zero);   then likewise for 0xB0:  EAX = vf24 result, or this->0xB0 (non-zero).
// Each virtual call goes through a naked thunk that loads ECX and EAX like the original (the callee-EAX rule); the final call preloads EAX with the value above.
// Globals: 0x006A8C64 is read FOUR times (once at entry, then again before each vf24 call, as in the original); 0x0068AE58/64/70 are passed by ADDRESS (h2::gaddr).
// Verified in the function lab (tests/lab/ZBUTTON_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- original __thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZBUTTON_vf082_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a0 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- ONE stack argument
__declspec(naked) uint32_t __stdcall ZBUTTON_vf082_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// TWO stack arguments: a0 is the first C argument (pushed last)
__declspec(naked) uint32_t __stdcall ZBUTTON_vf082_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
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
} // namespace

uint32_t __fastcall ZBUTTON_vf082(void* self, void* /*edx*/) {
    void* sys = h2::gp(0x006A8C64);
    void* mgr = h2::rdp(sys, 0x189C);
    uint32_t eax = ptrBits(sys);                                    // EAX = [0x006A8C64]
    if (mgr != nullptr) {
        bool done = false;
        eax = h2::rd<uint32_t>(self, 0xAC);
        if (eax != 0) {
            eax = h2::rd<uint32_t>(self, 0xB0);
            if (eax != 0) done = true;                              // jnz 0x4BEBBF: EAX = this->0xB0 (non-zero)
        }
        if (!done) {                                                // here EAX == 0
            const uint32_t h = ZBUTTON_vf082_CallEax1(slotFn(mgr, 25), ptrBits(mgr), 0u, ptrBits(h2::gaddr(0x0068AE70)));
            eax = h;                                                // mov edi,eax: EAX still the result
            eax = h2::rd<uint32_t>(self, 0xAC);
            if (eax == 0) {
                sys = h2::gp(0x006A8C64);
                mgr = h2::rdp(sys, 0x189C);
                eax = ZBUTTON_vf082_CallEax2(slotFn(mgr, 24), ptrBits(mgr), ptrBits(sys), h, ptrBits(h2::gaddr(0x0068AE64)));
                h2::wr<uint32_t>(self, 0xAC, eax);
            }
            eax = h2::rd<uint32_t>(self, 0xB0);
            if (eax == 0) {
                sys = h2::gp(0x006A8C64);
                mgr = h2::rdp(sys, 0x189C);
                eax = ZBUTTON_vf082_CallEax2(slotFn(mgr, 24), ptrBits(mgr), ptrBits(sys), h, ptrBits(h2::gaddr(0x0068AE58)));
                h2::wr<uint32_t>(self, 0xB0, eax);
            }
        }
    }
    return ZBUTTON_vf082_CallEax0(h2::resolveCall(0x004BF0B0), ptrBits(self), eax);
}

} // namespace h2::impl
