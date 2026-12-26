// FUN_00403420 -- 0x00403420 -- startup.cpp: read the game's install directory from the registry into a string object.
//
//   uint32_t __thiscall FUN_00403420(void* this);       // plain RET, no stack argument (ECX = this, `mov edi,ecx`); EAX = this (full EAX)
//
//   buf = copy of the NUL-terminated default string at 0x00680D4C (the byte loop copies the NUL too; the buffer is the 1024-byte local at esp+0x14);
//   open HKEY_LOCAL_MACHINE (0x80000002) "SOFTWARE" (0x00680D40) -> "Eidos Interactive" (0x00680D2C) -> "Hitman 2" (0x00680D20), each with samDesired 0x20019 (KEY_READ):
//       RegOpenKeyExA through the IAT slot 0x0063B00C (read once, `mov esi,[0x63b00c]`), __stdcall 5 arguments;
//   when all three succeeded: type = 1 ; cb = 0x400 ; RegQueryValueExA(hkey, "InstallDir" (0x00680D14), 0, &type, buf, &cb) through the IAT slot 0x0063B008 (read at the call), __stdcall 6 arguments;
//   0x005B2980(ecx = this, buf)  // __thiscall, RET 4: assigns the string
//   return this;
// R2: the frame is `sub esp,0x40C`: hkey slot (+8), type (+0xC), cb (+0x10), 1024-byte buffer (+0x14..+0x414); the local struct below has the same room. The initial value of type (0) is
// written before the string copy; hkey / cb are not initialised by the original either.
// Globals: 0x00680D4C (the default string, read byte by byte up to and including the NUL). The three key names and the value name are only passed by ADDRESS. The IAT slots are read through h2::g.
// EDX is not read after any call and no direct callee reads EDX on entry (edxall.py). Written as readable C++ (a loop, three nested ifs); no EAX/flags subtlety: EAX = the original's `mov eax,edi`.
// Verified in the function lab (tests/lab/FUN_00403420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00403420(void* self, void* /*edx*/) {
    typedef uint32_t(__stdcall * RegOpenFn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t*);
    typedef uint32_t(__stdcall * RegQueryFn)(uint32_t, uint32_t, uint32_t, uint32_t*, uint8_t*, uint32_t*);
    struct Frame { uint32_t hkey; uint32_t type; uint32_t cb; uint8_t buf[1024]; } L;
    L.type = 0;
    unsigned i = 0;
    uint8_t ch;
    do {
        ch = h2::g<uint8_t>(0x00680D4C + i);
        L.buf[i] = ch;
        ++i;
    } while (ch != 0);
    const RegOpenFn open = reinterpret_cast<RegOpenFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B00C)));
    uint32_t r = open(0x80000002u, 0x00680D40u, 0u, 0x20019u, &L.hkey);
    if (r == 0) {
        r = open(L.hkey, 0x00680D2Cu, r, 0x20019u, &L.hkey);
        if (r == 0) {
            r = open(L.hkey, 0x00680D20u, 0u, 0x20019u, &L.hkey);
            if (r == 0) {
                L.type = 1;
                L.cb = 0x400;
                reinterpret_cast<RegQueryFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B008)))(L.hkey, 0x00680D14u, 0u, &L.type, L.buf, &L.cb);
            }
        }
    }
    h2::callThis<uint32_t>(0x005B2980, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(L.buf)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
