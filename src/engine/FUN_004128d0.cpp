// FUN_004128d0 -- 0x004128D0 -- per-frame update of the DirectInput mouse of engine/system sysinputhaptics.cpp: does nothing when the byte this+0x10 (enabled) is 0; when the
// byte this+0x11 (acquired) is 0 it tries to (re)acquire the device (0x00412860, __thiscall, one stack argument = 10 retries, RET 4) and returns its result; otherwise, with the
// device (a COM object, this+0x12) present, it clears the 0x14-byte DIMOUSESTATE at this+0x16 and calls the device's GetDeviceState (COM slot 9, __stdcall (device, 0x14,
// &state), RET 0xC). On failure it clears this+0x11, polls the device's slot 7 (__stdcall (device), RET 4; Acquire) until it returns 0 or 0x80070005, sets this+0x11 again and
// returns the last HRESULT. On success it converts the three LONG axes to floats at this+0x3A / +0x3E / +0x42 (x87 fild / fstp), stores button-down flags (state byte != 0)
// for the four buttons at this+0x46..+0x49, copies the three floats into the system interface (+0x7F0 / +0x7F4 / +0x7F8) and adds them to its accumulators +0x7E4 / +0x7E8 /
// +0x7EC (x87 fld / fadd / fstp, kept as the original's instructions).
//
//   uint32_t __thiscall FUN_004128d0(void* this);          // plain RET, no stack argument (ECX read first; no caller cleans the stack)
//   EAX AT THE RET: entry EAX with AL = 0 when this+0x10 is 0 (entryEax: only AL was written, by `mov al,[esi+0x10]`); 0x00412860's EAX (entered with the entry EAX with AL = 0:
//   that callee writes only AL when the device is null, so it is called through a naked preload thunk) when this+0x11 is 0; 0 when the device is null; the last slot-7 HRESULT
//   after a failed GetDeviceState; g_pSysInterface (the last pointer loaded) after a successful one.
// Global: g_pSysInterface 0x006A8C64 read six times (re-read before each store / add, as the original does) through h2::gp. The x87 parts stay x87 instructions (rule for x87
// loads); the integer-to-float conversions are the original's `fild` / `fstp`.
// Pad 0x0041295A (6 bytes `lea ebx,[ebx]`, executed on the success path) is not reproduced (C++ body).
// Verified in the function lab (tests/lab/FUN_004128d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __fastcall(self, eaxIn, arg, target): enters `target` (__thiscall, RET 4) with ECX = self, EAX = eaxIn and one stack argument; returns its EAX.
__declspec(naked) uint32_t __fastcall FUN_004128d0_CallEax(void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*arg*/, uintptr_t /*target*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 4]
        call dword ptr [esp + 12]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004128d0(void* self, uint32_t entryEax) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    if (h2::rd<uint8_t>(self, 0x10) == 0) return entryEax & 0xFFFFFF00u;
    if (h2::rd<uint8_t>(self, 0x11) == 0) return FUN_004128d0_CallEax(self, entryEax & 0xFFFFFF00u, 10u, h2::resolveCall(0x00412860));
    if (h2::rd<uint32_t>(self, 0x12) == 0) return 0u;
    for (int off = 0; off < 0x14; off += 4) h2::wr<uint32_t>(self, 0x16 + off, 0u);
    void* dev = h2::rdp(self, 0x12);
    typedef uint32_t(__stdcall * GetStateFn)(void*, uint32_t, void*);
    const uint32_t hr = reinterpret_cast<GetStateFn>(h2::rdp(h2::rdp(dev, 0), 9 * 4))(dev, 0x14u, s + 0x16);
    if (hr != 0) {
        h2::wr<uint8_t>(self, 0x11, 0);
        uint32_t r;
        typedef uint32_t(__stdcall * AcquireFn)(void*);
        do {
            void* d = h2::rdp(self, 0x12);
            r = reinterpret_cast<AcquireFn>(h2::rdp(h2::rdp(d, 0), 7 * 4))(d);
        } while (r != 0 && r != 0x80070005u);
        h2::wr<uint8_t>(self, 0x11, 1);
        return r;
    }
    __asm {
        mov  ecx, s
        fild dword ptr [ecx + 16h]
        fstp dword ptr [ecx + 3Ah]
        fild dword ptr [ecx + 1Ah]
        fstp dword ptr [ecx + 3Eh]
        fild dword ptr [ecx + 1Eh]
        fstp dword ptr [ecx + 42h]
    }
    for (int i = 0; i < 4; ++i) h2::wr<uint8_t>(self, 0x46 + i, h2::rd<uint8_t>(self, 0x22 + i) != 0 ? 1 : 0);
    h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x7F0, h2::rd<uint32_t>(self, 0x3A));
    { const uint32_t v = h2::rd<uint32_t>(self, 0x3E); h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x7F4, v); }
    { const uint32_t v = h2::rd<uint32_t>(self, 0x42); h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x7F8, v); }
    void* g = h2::gp(0x006A8C64);
    __asm {
        mov  ecx, s
        mov  edx, g
        fld  dword ptr [ecx + 3Ah]
        fadd dword ptr [edx + 7E4h]
        fstp dword ptr [edx + 7E4h]
    }
    g = h2::gp(0x006A8C64);
    __asm {
        mov  ecx, s
        mov  edx, g
        fld  dword ptr [edx + 7E8h]
        fadd dword ptr [ecx + 3Eh]
        fstp dword ptr [edx + 7E8h]
    }
    g = h2::gp(0x006A8C64);
    __asm {
        mov  ecx, s
        mov  edx, g
        fld  dword ptr [ecx + 42h]
        fadd dword ptr [edx + 7ECh]
        fstp dword ptr [edx + 7ECh]
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g));
}

} // namespace h2::impl
