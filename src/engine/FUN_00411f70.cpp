// FUN_00411f70 -- 0x00411F70 -- sysinputhaptics.cpp (module guess; census r1225, no Ghidra function; referenced only by the pointer immediate at 0x00412C20,
// i.e. handed out as a callback; no direct caller): a DirectInput enumeration-style callback that sets the axis range of one device object to -999..999:
// builds a DIPROPRANGE {dwSize 0x18, dwHeaderSize 0x10, dwObj = [obj+0x18] (the object instance's dwType), dwHow 2 (DIPH_BYID), lMin -999, lMax 999} on
// its stack and calls dev->SetProperty(4 = DIPROP_RANGE, &range) (COM slot 6, +0x18, __stdcall with the interface on the stack).
//
//   uint32_t __stdcall FUN_00411f70(const void* obj, void* dev);   // RET 8; ECX NOT read (written by `mov ecx,[eax+0x18]` first)
//
// EAX AT THE RET: 1 when the HRESULT is >= 0, else 0 (`xor edx,edx ; test eax,eax ; setge dl ; mov eax,edx`): all of EAX.
// COM slot 6 pops 12 (this + 2 arguments): frame evidence: after the call `add esp,0x18 ; ret 8` needs ESP back at the 0x18-byte local block, i.e. the three
// pushed dwords popped by the callee. The 0x18-byte local is exactly the struct (R2: same room).
// Declared __fastcall with unread ECX / EDX placeholders (rule (n): __stdcall with RET 8).
// Verified in the function lab (tests/lab/FUN_00411f70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00411f70(void* /*ecx*/, void* /*edx*/, const void* obj, void* dev) {
    uint32_t range[6];
    range[2] = h2::rd<uint32_t>(obj, 0x18);
    range[0] = 0x18;
    range[1] = 0x10;
    range[3] = 2;
    range[4] = 0xFFFFFC19u;      // -999
    range[5] = 0x3E7u;           // 999
    typedef int32_t(__stdcall * SetProperty)(void*, uint32_t, void*);
    const SetProperty fn = reinterpret_cast<SetProperty>(h2::rdp(h2::rdp(dev, 0), 0x18));
    return (fn(dev, 4, range) >= 0) ? 1u : 0u;
}

} // namespace h2::impl
