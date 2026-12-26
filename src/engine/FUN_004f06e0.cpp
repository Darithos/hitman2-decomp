// FUN_004f06e0 -- 0x004F06E0 -- hm2scopecamera.cpp: per-frame update of the scope camera: when the flag byte [this+0x1AF] is set and the sound/key object
// [g_pSysInterface+0x1704] answers slot 14 (0x0068C2E0, 0) with AL == 0, call 0x00409570 on it with the same arguments, clear the flag and call its slots 27 and 5 with
// 0x0068C4AC; then clear the byte [this+0x1B1] and, when [this+0x1A9] is set, run the mode handler for [this+0x15A] (1 / 3 / 4 / other) and tail-jump on.
//
//   uint32_t __thiscall FUN_004f06e0(void* this);       // plain RET (the tail targets 0x004F0640 / 0x004F08C0 end in plain RETs and read no stack argument)
//
//   if ([this+0x1AF]) {
//       o = [g_pSysInterface+0x1704];
//       if (!(uint8_t)o->vf14(0x0068C2E0, 0)) {                  // slot 14 (+0x38), entered with EAX = g_pSysInterface
//           0x00409570([g_pSysInterface+0x1704], 0x0068C2E0, 0);  // thiscall RET 8; the global is re-read before every use
//           [this+0x1AF] = 0;
//           [g_pSysInterface+0x1704]->vf27(0x0068C4AC);           // slot 27 (+0x6C)
//           [g_pSysInterface+0x1704]->vf5(0x0068C4AC);            // slot 5 (+0x14), entered with EAX = g_pSysInterface
//       }
//   }
//   f = [this+0x1A9];  [this+0x1B1] = 0;
//   if (!f) return EAX with AL = 0;
//   switch ([this+0x15A]) {        // compare chain in the original
//   case 1:  0x004F0300(this); 0x004F21B0(this); return 0x004F0640(this);     // tail jmp
//   case 3:  return 0x004F08C0(this);                                       // tail jmp
//   case 4:  0x004F0A00(this); 0x004F21B0(this); return 0x004F0640(this);
//   default: 0x004EFD40(this); 0x004F21B0(this); return 0x004F0640(this);
//   }
// EAX AT THE PLAIN RET (f == 0): `mov al,[this+0x1A9]` (= 0) over the EAX of the moment: the CALLER's EAX when [this+0x1AF] is 0 (`mov al,[this+0x1AF]` wrote only AL:
// entryEax), vf14's EAX when it answered AL != 0, else vf5's EAX. Both slots' receiver is of unknown class and may return without writing EAX, so they are called through
// naked preload thunks entering them with the original's EAX (g_pSysInterface). The tail targets write EAX themselves first (0x004F0640: `mov eax,[0x006A8C64]` at +1;
// 0x004F08C0: `mov eax,[0x006A8C64]` at +0): their results are returned as is.
// tail jmp 0x004F0640 / 0x004F08C0 as call: targets take no stack args (RET).
// Receivers unknown (slots 14, 27, 5 of [g_pSysInterface+0x1704]): pop counts from the original's frame: the path where vf14 answers AL != 0 reaches the same
// `pop esi ; ret` / tail jumps as the path that skips everything, so vf14 pops its 2 pushes; 0x00409570 pops 2 (RET 8); vf27 and vf5 then pop their single pushes
// together (1 + 1 taken).
// No Ghidra function of its own (main 4bdd4651 resized it to its real 221 bytes); the authoritative listing is the capstone .asm.
// Verified in the function lab (tests/lab/FUN_004f06e0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(obj, eaxIn, a, b): ECX = obj, EAX = eaxIn, call [[obj]+0x38] (slot 14) with two stack arguments; returns its EAX.
__declspec(naked) uint32_t __stdcall FUN_004f06e0_CallVf14(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  eax, dword ptr [esp + 16]
        call dword ptr [edx + 0x38]
        ret  16
    }
}
// __stdcall(obj, eaxIn, a): ECX = obj, EAX = eaxIn, call [[obj]+0x14] (slot 5) with one stack argument; returns its EAX.
__declspec(naked) uint32_t __stdcall FUN_004f06e0_CallVf5(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 12]
        call dword ptr [edx + 0x14]
        ret  12
    }
}
inline uint32_t FUN_004f06e0_U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_004f06e0(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    if (h2::rd<uint8_t>(self, 0x1AF) != 0) {
        void* const sys = h2::gp(0x006A8C64);
        eax = FUN_004f06e0_CallVf14(h2::rdp(sys, 0x1704), FUN_004f06e0_U(sys), FUN_004f06e0_U(h2::gaddr(0x0068C2E0)), 0u);
        if (static_cast<uint8_t>(eax) == 0) {
            h2::callThis<uint32_t>(0x00409570, h2::rdp(h2::gp(0x006A8C64), 0x1704), h2::gaddr(0x0068C2E0), 0u);
            h2::wr<uint8_t>(self, 0x1AF, 0);
            h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 27, h2::gaddr(0x0068C4AC));
            void* const sys2 = h2::gp(0x006A8C64);
            eax = FUN_004f06e0_CallVf5(h2::rdp(sys2, 0x1704), FUN_004f06e0_U(sys2), FUN_004f06e0_U(h2::gaddr(0x0068C4AC)));
        }
    }
    const uint8_t f = h2::rd<uint8_t>(self, 0x1A9);
    h2::wr<uint8_t>(self, 0x1B1, 0);
    if (f == 0) return eax & 0xFFFFFF00u;
    switch (h2::rd<uint32_t>(self, 0x15A)) {
    case 1:
        h2::callThis<uint32_t>(0x004F0300, self);
        h2::callThis<uint32_t>(0x004F21B0, self);
        return h2::callThis<uint32_t>(0x004F0640, self);
    case 3:
        return h2::callThis<uint32_t>(0x004F08C0, self);
    case 4:
        h2::callThis<uint32_t>(0x004F0A00, self);
        h2::callThis<uint32_t>(0x004F21B0, self);
        return h2::callThis<uint32_t>(0x004F0640, self);
    default:
        h2::callThis<uint32_t>(0x004EFD40, self);
        h2::callThis<uint32_t>(0x004F21B0, self);
        return h2::callThis<uint32_t>(0x004F0640, self);
    }
}

} // namespace h2::impl
