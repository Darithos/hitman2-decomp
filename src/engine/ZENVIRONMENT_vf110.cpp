// ZENVIRONMENT vtable slot 110 -- 0x0043A110 -- load from a stream: base loader (0x00442B80), skip two optional records, read four flag values, fold them into this+0x18.
//
//   uint32_t __thiscall ZENVIRONMENT_vf110(ZENVIRONMENT* this, ZStream* stream);        // RET 4; EAX = the result of the LAST call 0x005BF900 (EAX at the call = the 4th flag local)
//
//   frame[0x120] (the original's `sub esp,0x120`; frame+off = esp_body + 0x0C + off):
//     +0x000 D (dword, 0)   +0x004 C (0)   +0x008 B (1)   +0x00C A (1)                 // the four flag locals, initialised in the order A, B, C, D
//     +0x010 u0  +0x014 u1  +0x018 u2  +0x01C u3                                         // dword destinations of 0x005C0460 (u0) / 0x005C0150 (u1, u2, u3); never read back
//     +0x020 obj1 (0x80 bytes)   +0x0A0 obj2 (0x80 bytes)                               // string objects constructed by vf113 and destroyed by 0x005B28D0
//   0x00442B80(this, stream);                                       // __thiscall RET 4 (ZLIGHT_vf110, the base loader); result unused
//   if (type(stream) == 2) {                                        // 0x005BF8E0(stream): __thiscall RET 0, only AL is compared (`cmp al,2`)
//       r = this->vf9();                                            // +0x24; the object used below
//       s = r->vf113(&obj1, 1);                                     // +0x1C4, 2 stack args (&obj1 pushed last = first); EAX at the call = r
//       0x005B3060(s);                                              // `mov eax,[ecx]; ret`, ECX = s (the vf113 result); result unused
//       0x005B28D0(&obj1);                                          // string dtor, __thiscall, no args
//       if (type(stream) == 3) 0x005C0460(stream, &u0, 1);          // RET 8
//       else {
//           r = this->vf9();  s = r->vf113(&obj2, 1);  0x005B3060(s);  0x005B28D0(&obj2);                    // same with the other string object
//           0x005C0150(stream, &u1, 1);  0x005C0150(stream, &u2, 1);  0x005C0150(stream, &u3, 1);            // RET 8 each
//       }
//   }
//   0x005C0460(stream, &A, 1);  0x005C0460(stream, &B, 1);
//   if (type(stream) == 3) 0x005C0460(stream, &C, 1);
//   if (type(stream) == 3) 0x005C0460(stream, &D, 1);
//   f = [this+0x18] & 0xFFFFCFFF;  [this+0x18] = f;  if (A) { f |= 0x1000; [this+0x18] = f; }  if (B) [this+0x18] |= 0x2000;  if (C) [this+0x18] |= 0x4000;  if (D) [this+0x18] |= 0x8000;   // A..D re-read from the frame
//   return 0x005BF900(stream);                                      // __thiscall RET 0; EAX = its result, FULL: it leaves the entry EAX in bits 8..31 on its 0xFF-record path (known partial-EAX callee),
//                                                                   // and the original calls it with EAX = D (`mov eax,[esp+0xC]` just before): naked thunk with EAX = D
//
// R2: the frame has the original's layout (flags at the low end, u0..u3 next, the two 0x80-byte string objects above); the callees 0x005C0460 / 0x005C0150 write exactly one dword
// through their pointer argument (checked in their code: `mov [ebx],eax`, `fstp [ebx]`), vf113 and the string dtor work on the 0x80-byte objects.
// EAX at the vf113 calls: the object r returned by vf9 (the thunk preloads it; the only vf113 target and both vf9 targets write EAX in full: tools/audit_callee_eax.py).
// NOT reproduced (not observable unless an exception propagates out of a callee): the MSVC 6 SEH frame (push -1 / push 0x0062C316 / fs:[0] chain, trylevel stores 0 / 1 / -1 around the string
// objects). Unchecked by the lab: the real callees (mocked), the real string objects' size (0x80, from the decompile), `jnz` compares of AL only: the upper bits of the 0x005BF8E0 result are ignored.
// Verified in the function lab (tests/lab/ZENVIRONMENT_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; push a0 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with TWO stack arguments (a0 = first C argument, pushed last)
__declspec(naked) uint32_t __stdcall ZENVIRONMENT_vf110_Call2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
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
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall, no stack arguments (RET 0), result may be partial
__declspec(naked) uint32_t __stdcall ZENVIRONMENT_vf110_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint8_t typeOf(void* stream) { return static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BF8E0, stream)); }   // only AL is ever compared
} // namespace

uint32_t __fastcall ZENVIRONMENT_vf110(void* self, void* /*edx*/, void* stream) {
    alignas(4) uint8_t frame[0x120];                      // the original's `sub esp,0x120`
    volatile uint32_t* const D = reinterpret_cast<volatile uint32_t*>(frame + 0x000);
    volatile uint32_t* const C = reinterpret_cast<volatile uint32_t*>(frame + 0x004);
    volatile uint32_t* const B = reinterpret_cast<volatile uint32_t*>(frame + 0x008);
    volatile uint32_t* const A = reinterpret_cast<volatile uint32_t*>(frame + 0x00C);
    uint8_t* const u0 = frame + 0x010;
    uint8_t* const u1 = frame + 0x014;
    uint8_t* const u2 = frame + 0x018;
    uint8_t* const u3 = frame + 0x01C;
    uint8_t* const obj1 = frame + 0x020;
    uint8_t* const obj2 = frame + 0x0A0;

    h2::callThis<uint32_t>(0x00442B80, self, stream);
    *A = 1u;
    *B = 1u;
    *C = 0u;
    *D = 0u;
    if (typeOf(stream) == 2) {
        {
            void* const r = h2::vcall<void*>(self, 9);
            const uint32_t s = ZENVIRONMENT_vf110_Call2(h2::rd<uint32_t>(h2::rdp(r, 0), 0x1C4), ptrBits(r), ptrBits(r), ptrBits(obj1), 1u);
            h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<void*>(static_cast<uintptr_t>(s)));
            h2::callThis<uint32_t>(0x005B28D0, obj1);
        }
        if (typeOf(stream) == 3) {
            h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(u0), 1u);
        } else {
            void* const r = h2::vcall<void*>(self, 9);
            const uint32_t s = ZENVIRONMENT_vf110_Call2(h2::rd<uint32_t>(h2::rdp(r, 0), 0x1C4), ptrBits(r), ptrBits(r), ptrBits(obj2), 1u);
            h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<void*>(static_cast<uintptr_t>(s)));
            h2::callThis<uint32_t>(0x005B28D0, obj2);
            h2::callThis<uint32_t>(0x005C0150, stream, ptrBits(u1), 1u);
            h2::callThis<uint32_t>(0x005C0150, stream, ptrBits(u2), 1u);
            h2::callThis<uint32_t>(0x005C0150, stream, ptrBits(u3), 1u);
        }
    }
    h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(const_cast<uint32_t*>(A)), 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(const_cast<uint32_t*>(B)), 1u);
    if (typeOf(stream) == 3) h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(const_cast<uint32_t*>(C)), 1u);
    if (typeOf(stream) == 3) h2::callThis<uint32_t>(0x005C0460, stream, ptrBits(const_cast<uint32_t*>(D)), 1u);
    uint32_t f = h2::rd<uint32_t>(self, 0x18) & 0xFFFFCFFFu;
    h2::wr<uint32_t>(self, 0x18, f);
    if (*A != 0u) {
        f |= 0x1000u;
        h2::wr<uint32_t>(self, 0x18, f);
    }
    if (*B != 0u) h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(self, 0x18) | 0x2000u);
    if (*C != 0u) h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(self, 0x18) | 0x4000u);
    const uint32_t eaxD = *D;                              // `mov eax,[esp+0xC]` (loaded for the test, still in EAX at the call)
    if (eaxD != 0u) h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(self, 0x18) | 0x8000u);
    return ZENVIRONMENT_vf110_Call0(h2::resolveCall(0x005BF900), ptrBits(stream), eaxD);
}

} // namespace h2::impl
