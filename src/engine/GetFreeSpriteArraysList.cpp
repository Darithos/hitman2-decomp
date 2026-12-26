// GetFreeSpriteArraysList -- 0x004B9C30 -- (interface.cpp) looks up the geometry named "rWINOBJSPRITEHOLDER" (string at 0x0068AAD0) through the scene COM object of the engine and returns the
// dword at +0x18 of its draw record (the free-sprite-arrays list), or 0.
//
//   uint32_t __cdecl GetFreeSpriteArraysList(void);      // plain RET, no argument, ECX is NOT read (the leading `push ecx` only reserves the 4-byte local); EAX = [rec+0x18] or 0 (full EAX)
//
//   eng  = [g_pSysInterface + 0x98];
//   com  = 0x00422270(eng)                    // GetSceneCom: `lea eax,[ecx+0x1C4B] ; ret`, __thiscall, no stack argument, writes the whole EAX
//   local = 0;  com.vf34(0x0068AAD0 /*address of the string*/, &local)   // `mov edx,[eax] ; call [edx+0x88]`, 0x88/4 = 34, __thiscall, TWO stack arguments (`push &local ; push 0x68AAD0`), the call is
//                                                                       // balanced by the callee's RET 8 (the code then reads the local at [esp+8]); receiver = the CCom object of the scene
//   ref  = local;  rec = 0x00424330([[g_pSysInterface] + 0x98], ref)   // g_pSysInterface RE-READ after the call; GeomRefToPtr (`mov ecx,[ecx+4] ; jmp 0x00428470`, __thiscall, RET 4, writes EAX on all paths)
//   if (ref == 0) { h = [0x006A8C88]; if (h != 0) h(); else INT3 (falls through into the code below, as the original does: `je int3 ; call eax ; jmp on ; int3 ; on:`) }
//   return rec == 0 ? 0 : [rec + 0x18];
//
// The handler call `call eax` (null-handler pattern, global 0x006A8C88 = g_pInt3Handler) is a plain call with no argument; EAX after it is dead (overwritten by `xor eax,eax` / `mov eax,[edi+0x18]`).
// Globals: g_pSysInterface 0x006A8C64 (read twice, pointer fixture), 0x006A8C88 (read once, the handler pointer), address-of 0x0068AAD0. The INT3 path itself is not driven by the lab (cov_waiver
// +0x58: the `int3` at 0x004B9C88 is reached only when the handler pointer is null; the test always installs a handler).
// Receiver of the virtual call: the scene CCom object (class unknown here, slot 34 of its vtable is read from the object, mock pops 8 = two arguments; the pushes are all popped by the call, so
// no leftover is relied on). Verified in the function lab (tests/lab/GetFreeSpriteArraysList.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl GetFreeSpriteArraysList() {
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    void* const com = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, eng)));
    uint32_t local = 0;
    h2::vcall<void>(com, 34, h2::gaddr(0x0068AAD0), &local);
    void* const sys2 = h2::gp(0x006A8C64);
    const uint32_t ref = local;
    const uint32_t rec = h2::callThis<uint32_t>(0x00424330, h2::rdp(sys2, 0x98), ref);
    if (ref == 0) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
        else __debugbreak();
    }
    if (rec == 0) return 0u;
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0x18);
}

} // namespace h2::impl
