// FUN_0040ca70 -- 0x0040CA70 -- actions.cpp (module guess, census r1225; no Ghidra function): virtual slot 5 of the "ZDebug" window class whose
// constructor / destructor store the vtable 0x0063B8D0 into [this] (0x0040C98F, 0x0040CA0D); referenced only by that vtable (dword 0x0063B8E4 =
// 0x0063B8D0 + 5*4); no direct caller. Remembers the window handle argument, notifies slot 6 (+0x18) with (9, hwnd, 0), and if a window titled
// "ZDebug" exists pumps that window's messages (PeekMessage / GetMessage / Translate / Dispatch) until the queue is empty, polling up to 200 times
// with Sleep(5) while [this+0x24] is still 0; finally sets the byte [this+0x10] = 1.
//
//   void* __thiscall FUN_0040ca70(void* this, HWND hwnd);   // RET 4; ECX read first (`mov edi,ecx`): thiscall
//
//   [this+0x20] = hwnd;  this->vf6(9, hwnd, 0);                      // vtable 0x0063B8D0 slot 6 = 0x0040D370, RET 0xC
//   if (!FindWindowA(0, "ZDebug" 0x0063B8C8)) { [this+0x10] = 1; return 0; }        // EAX = FindWindowA's 0
//   peek = [0x0063B25C], tr = [0x0063B260], disp = [0x0063B264]       // IAT slots read ONCE (EDI / EBX / EBP in the original)
//   for (n = 0; ; ) {                                                 // n lives in the original's own argument slot (writes own arg slot)
//     if (peek(&msg, hwnd, 0, 0, 0)) do { if (!GetMessageA(&msg, hwnd, 0, 0)) break; tr(&msg); disp(&msg); } while (peek(&msg, hwnd, 0, 0, 0));
//     if ([this+0x24]) break;  Sleep(5);  if (++n >= 200) break;      // GetMessageA [0x0063B268] and Sleep [0x0063B064] read at each call
//   }
//   [this+0x10] = 1;  return this;
//
// EAX AT THE RET: this (`mov eax,[esp+0x10]`, the local copy of this) on the message-loop path, 0 (FindWindowA's result) when no window exists.
// msg is the original's 0x1C-byte frame region [esp+0x14..0x30) (MSG); the IAT mocks of the lab write all of it before it is read.
// Slot 6's pop count 3: read from 0x0040D370's `ret 0xC` (the class's own slot 6 in vtable 0x0063B8D0) and matched by frame evidence: the local
// `[esp+0x10]` read after the call is the value stored at `[esp+0x1C]` with the three pushes outstanding.
// pad 0x0040CABD (3 bytes `lea ecx,[ecx]`, executed once, before the loop head 0x0040CAC0): not reproduced by this C++ version.
// The original keeps the loop counter n in its own argument slot [esp+0x34] (callee-pop RET 4: the caller never reads it); this version uses a local.
// Verified in the function lab (tests/lab/FUN_0040ca70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040ca70(void* self, void* /*edx*/, uint32_t hwnd) {
    typedef uint32_t(__stdcall * FindWindowFn)(uint32_t, uint32_t);
    typedef uint32_t(__stdcall * PeekFn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * GetFn)(void*, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__stdcall * MsgFn)(void*);
    typedef uint32_t(__stdcall * SleepFn)(uint32_t);
    uint8_t msg[0x1C];                                                   // MSG, the original's frame region [esp+0x14..0x30)
    h2::wr<uint32_t>(self, 0x20, hwnd);
    h2::vcall<uint32_t>(self, 6, 9u, hwnd, 0u);                          // vtable 0x0063B8D0 slot 6 (+0x18)
    const FindWindowFn findWindow = reinterpret_cast<FindWindowFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B228)));
    if (findWindow(0u, 0x0063B8C8u) == 0u) {                             // "ZDebug"
        h2::wr<uint8_t>(self, 0x10, 1);
        return 0u;
    }
    const PeekFn peek = reinterpret_cast<PeekFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B25C)));
    const MsgFn translate = reinterpret_cast<MsgFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B260)));
    const MsgFn dispatch = reinterpret_cast<MsgFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B264)));
    for (uint32_t n = 0;;) {
        if (peek(msg, hwnd, 0u, 0u, 0u) != 0u) {
            do {
                if (reinterpret_cast<GetFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B268)))(msg, hwnd, 0u, 0u) == 0u) break;
                translate(msg);
                dispatch(msg);
            } while (peek(msg, hwnd, 0u, 0u, 0u) != 0u);
        }
        if (h2::rd<uint32_t>(self, 0x24) != 0u) break;
        reinterpret_cast<SleepFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B064)))(5u);
        if (++n >= 200u) break;
    }
    h2::wr<uint8_t>(self, 0x10, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
