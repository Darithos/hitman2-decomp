// FUN_005e1400 -- 0x005E1400 -- opaquetype_string.cpp: pop and release every entry of a stack-like array of 8-byte entries {dword value, byte type at +4} (array base at this+0xC, count at this+0x14),
// last entry first. For an entry of type 4 the value is an object: it is asked for its inner object (slot 9, +0x24) and released (slot 10, +0x28); that inner object is released with slot 10 too.
//
//   void __thiscall FUN_005e1400(void* this);            // plain RET, no stack argument, ECX read first (`mov edi,ecx`); EAX = 0 at every exit (the last `mov eax,[this+0x14]` / test sees 0)
//
//   while ([this+0x14] != 0) {
//       count = [this+0x14] - 1;  [this+0x14] = count;  e = [this+0xC] + count*8;
//       ebp = 0; bl = 0;
//       if (e != &dummy) {                                  // `lea edx,[esp+0x10] ; cmp esi,edx`: the address of an uninitialised local (an inlined container's dummy slot)
//           if (byte[e+4] != 4) ebp = [e]; else { obj = [e]; ebp = obj.vf9(); }          // call [vt+0x24], ECX = obj, result = the inner object
//           bl = byte[e+4];
//       }
//       if (byte[e+4] == 4) { obj = [e]; obj.vf10(); }       // call [vt+0x28]
//       byte[e+4] = 0;
//       if (bl == 4) ebp.vf10();                             // call [vt+0x28], ECX = ebp
//   }
//   return 0;
//
// The `e == &dummy` branch is unreachable in practice (a heap array entry cannot be the address of a local of this frame); the local is kept as a volatile array so the comparison remains a real
// stack-address test. The taken branch of `jz 0x005e1441` (+0x29) is not driven (the lab cannot place the array on the original's stack local); every instruction is executed (cov 49/49).
// Slots 9 and 10 of opaque-type objects: receiver unknown slots 9 and 10 (wide set [0,1,2,3,5,7] / [0,1,2,3,7]); slot 9's result is used as an object pointer (not returned, EAX = 0 at the end); the slot-9 call goes through a naked preload thunk (EAX = the vtable pointer at the call, callee-EAX rule).
// Convention from the asm: ECX read first, no stack argument, plain RET. No global. Size 110.
// Verified in the function lab (tests/lab/FUN_005e1400.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// `mov ecx,[esi] ; mov eax,[ecx] ; call [eax+0x24]` : callee-EAX preload (EAX = the vtable pointer at the call; the slot may return without writing EAX and EBP takes it).
__declspec(naked) uint32_t __stdcall FUN_005e1400_Call9(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
}

uint32_t __fastcall FUN_005e1400(void* self, void* /*edx*/) {
    volatile uint32_t dummy[2];
    dummy[0] = 0;
    (void)dummy;
    while (h2::rd<uint32_t>(self, 0x14) != 0) {
        uint32_t count = h2::rd<uint32_t>(self, 0x14) - 1u;
        h2::wr<uint32_t>(self, 0x14, count);
        const uint32_t e = h2::rd<uint32_t>(self, 0xC) + count * 8u;
        void* inner = nullptr;
        uint8_t bl = 0;
        if (e != static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&dummy[0]))) {
            if (h2::rd<uint8_t>(P(e), 4) != 4) inner = h2::rdp(P(e), 0);
            else inner = reinterpret_cast<void*>(static_cast<uintptr_t>(FUN_005e1400_Call9(h2::rdp(P(e), 0))));
            bl = h2::rd<uint8_t>(P(e), 4);
        }
        if (h2::rd<uint8_t>(P(e), 4) == 4) h2::vcall<void>(h2::rdp(P(e), 0), 10);
        h2::wr<uint8_t>(P(e), 4, 0);
        if (bl == 4) h2::vcall<void>(inner, 10);
    }
    return 0u;
}

} // namespace h2::impl
