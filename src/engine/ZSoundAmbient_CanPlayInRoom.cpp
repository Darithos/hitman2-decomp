// ZSoundAmbient_CanPlayInRoom -- 0x004AA9A0 -- can this ambient sound play in the room of geometry `a`? False when `a` is the current room (engine+0xAD8); otherwise
// walks one of the two geometry-ref lists embedded in the object (this+0x86 first, this+0x132 when the first list is empty): a hit in the first list returns 1, a hit in the
// second returns 0 (see below).
//
//   uint32_t __thiscall ZSoundAmbient_CanPlayInRoom(void* this, uint32_t a);   // RET 4; EAX = (some value & 0xFFFFFF00) | AL, see below
//
//   eng = [[g_pSysInterface]+0x98]
//   if (a == [eng+0xAD8]) return AL 0                                     (EAX = sys & 0xFFFFFF00: `mov eax,[0x006A8C64]` ... `xor al,al`)
//   L1 = this+0x86
//   if (L1.vf5() != 0) {                                                  (slot 0x14/4 = 5, no stack args; "list is not empty")
//       L1.vf18(&buf)                                                     (slot 0x48/4 = 18, 1 arg: rewind)
//       r = L1.vf20(&buf)                                                 (slot 0x50/4 = 20, 1 arg: next ref -> r, buf[0] = more flag)
//       while (buf[0] != 0) {
//           p = 0x00424330(eng', r)                                       (GeomRefToPtr: __thiscall on [[g]+0x98], 1 stack arg, RET 4)
//           if (a == p) return AL 1                                       (EAX = p & 0xFFFFFF00 | 1)
//           r = L1.vf20(&buf)
//       }
//       return AL 0                                                       (EAX = r & 0xFFFFFF00)
//   }
//   L2 = this+0x132
//   if (L2.vf5() == 0) return AL 1                                        (EAX = result of vf5 & 0xFFFFFF00 | 1)
//   L2.vf18(&buf) ; r = L2.vf20(&buf)
//   if (buf[0] == 0) return AL 1 (EAX = r & ~0xFF | 1)
//   do { p = 0x00424330(eng', r); if (a == p) return AL 0 (EAX = p & ~0xFF); r = L2.vf20(&buf); } while (buf[0] != 0);
//   return AL 1                                                           (EAX = r & ~0xFF | 1)
//
// EAX: only AL is written at every return; bits 8..31 are the last EAX (the system pointer, a vf5 / vf20 result or the GeomRefToPtr result). Callee-EAX: the two list slots (5 and 20)
// are reached through preload thunks: vf5 is entered with EAX = the list's vtable pointer (`mov eax,[esi]`) for the first list, with EAX = the first vf5 result (0) for the second;
// vf20 is entered with EAX = &buf (`lea eax,[esp+0xC]`); GeomRefToPtr (-> 0x00428470) writes EAX on every path. 0x004AA9D4..0x004AA9E4 (`this+0x86 == 0` and the `this+0x132 == 0`
// tests that follow) are kept as in the original; they are reachable only for `this == 0xFFFFFF7A`, where the original faults at once.
// receiver unknown slots 5 / 18 / 20 (the embedded lists; the audit reports pop sets {0..4}, {0..7}, {0..7} over every class; mocked as 0 / 4 / 4 bytes, the pushes are exactly those of the call).
// The `nop` at 0x004AAA7F is alignment filler (executed in the original, skipped here). Verified in the function lab (tests/lab/ZSoundAmbient_CanPlayInRoom.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x14]       (slot 5, no stack args)
__declspec(naked) uint32_t __stdcall ZSoundAmbient_CPIR_V5Eax(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x14]
        ret  8
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push buf ; call [edx+0x50]   (slot 20, one stack arg)
__declspec(naked) uint32_t __stdcall ZSoundAmbient_CPIR_V20Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x50]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSoundAmbient_CanPlayInRoom(void* self, void* /*edx*/, uint32_t a) {
    uint32_t buf[3];                                   // the original's `sub esp,0xC`
    void* sys = h2::gp(0x006A8C64);
    if (a == h2::rd<uint32_t>(h2::rdp(sys, 0x98), 0xAD8)) return (uint32_t)(uintptr_t)sys & 0xFFFFFF00u;
    void* const l1 = static_cast<uint8_t*>(self) + 0x86;
    uint32_t eaxAt2;                                   // EAX when the second list's slot-5 call is entered
    if (l1 != nullptr) {
        const uint32_t r5 = ZSoundAmbient_CPIR_V5Eax(l1, h2::rd<uint32_t>(l1, 0));
        if (r5 != 0) {
            h2::vcall<uint32_t>(l1, 18, &buf[0]);
            uint32_t r = ZSoundAmbient_CPIR_V20Eax(l1, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
            if (buf[0] == 0) return r & 0xFFFFFF00u;
            for (;;) {
                void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t p = h2::callThis<uint32_t>(0x00424330, eng, r);
                if (a == p) return (p & 0xFFFFFF00u) | 1u;
                r = ZSoundAmbient_CPIR_V20Eax(l1, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
                if (buf[0] == 0) return r & 0xFFFFFF00u;
            }
        }
        eaxAt2 = r5;
    } else {
        // only for this == 0xFFFFFF7A (the original then faults)
        if (static_cast<uint8_t*>(self) + 0x132 == nullptr) return ((uint32_t)(uintptr_t)sys & 0xFFFFFF00u) | 1u;
        eaxAt2 = (uint32_t)(uintptr_t)sys;
    }
    void* const l2 = static_cast<uint8_t*>(self) + 0x132;
    if (l2 == nullptr) return (eaxAt2 & 0xFFFFFF00u) | 1u;
    const uint32_t r5b = ZSoundAmbient_CPIR_V5Eax(l2, eaxAt2);
    if (r5b == 0) return (r5b & 0xFFFFFF00u) | 1u;
    h2::vcall<uint32_t>(l2, 18, &buf[0]);
    uint32_t r = ZSoundAmbient_CPIR_V20Eax(l2, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
    if (buf[0] == 0) return (r & 0xFFFFFF00u) | 1u;
    for (;;) {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t p = h2::callThis<uint32_t>(0x00424330, eng, r);
        if (a == p) return p & 0xFFFFFF00u;
        r = ZSoundAmbient_CPIR_V20Eax(l2, (uint32_t)(uintptr_t)&buf[0], &buf[0]);
        if (buf[0] == 0) return (r & 0xFFFFFF00u) | 1u;
    }
}

} // namespace h2::impl
