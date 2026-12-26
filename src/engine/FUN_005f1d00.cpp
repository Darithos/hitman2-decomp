// FUN_005f1d00 -- 0x005F1D00 -- (sound.cpp) load the OpenAL runtime: LoadLibraryA("openal32.dll") into the global 0x006CD26C, then look up 70 alc* / al* entry points with
// GetProcAddress and store each one in its own global function-pointer slot (0x006CD140..0x006CD258). Returns AL = 0 when the library did not load, AL = 1 when it did.
//
//   uint32_t FUN_005f1d00(void);   // plain RET, no stack argument, ECX / EDX not read (its only caller 0x005F2488 `call ; test al,al`); declared __fastcall(ecx, edx) unread
//
//   lib = KERNEL32!LoadLibraryA(&"openal32.dll" 0x0069D3BC)    // `call [0x0063B040]` (IAT, __stdcall 1 arg)
//   [0x006CD26C] = lib                                          // stored BEFORE the test
//   if (lib == 0) return 0;                                     // `xor al,al ; ret` with EAX = 0: all of EAX is 0
//   gpa = [0x0063B088]                                          // KERNEL32!GetProcAddress, read ONCE into ESI, then `call esi` 70 times (__stdcall, 2 args)
//   [slot_0] = gpa(lib, name_0)                                 // the first call passes the register copy of lib (`push eax`)
//   [slot_i] = gpa([0x006CD26C], name_i)  for i = 1..69         // every later call RE-READS the global 0x006CD26C
//   return (last gpa result & 0xFFFFFF00) | 1                   // `mov al,1 ; pop esi ; ret`: bits 8..31 = the last GetProcAddress result (all of EAX defined)
//
// The 70 (name, slot) pairs are a straight-line call list in the original (no loop); here they are a table walked in the original's order (script draft from the .asm +
// hand review of every pair). The only reordering: the original sometimes reloads 0x006CD26C for call i+1 before it stores result i; the two globals never alias and no call
// lies between, so that is not observable. The names are strings in .data (passed by address, never read here).
// Verified in the function lab (tests/lab/FUN_005f1d00.cpp; both IAT slots patched with logging mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
struct FUN_005f1d00_Proc { uint32_t name; uint32_t slot; };
const FUN_005f1d00_Proc kFUN_005f1d00_Procs[70] = {
    {0x0069D3AC, 0x006CD160},   // alcGetString
    {0x0069D39C, 0x006CD164},   // alcGetIntegerv
    {0x0069D38C, 0x006CD24C},   // alcOpenDevice
    {0x0069D37C, 0x006CD1F0},   // alcCloseDevice
    {0x0069D368, 0x006CD230},   // alcCreateContext
    {0x0069D350, 0x006CD1E4},   // alcMakeContextCurrent
    {0x0069D33C, 0x006CD1E0},   // alcProcessContext
    {0x0069D324, 0x006CD234},   // alcGetCurrentContext
    {0x0069D30C, 0x006CD244},   // alcGetContextsDevice
    {0x0069D2F8, 0x006CD1B8},   // alcSuspendContext
    {0x0069D2E4, 0x006CD1DC},   // alcDestroyContext
    {0x0069D2D8, 0x006CD1D8},   // alcGetError
    {0x0069D2C0, 0x006CD144},   // alcIsExtensionPresent
    {0x0069D2AC, 0x006CD248},   // alcGetProcAddress
    {0x0069D29C, 0x006CD1F4},   // alcGetEnumValue
    {0x0069D290, 0x006CD15C},   // alEnable
    {0x0069D284, 0x006CD21C},   // alDisable
    {0x0069D278, 0x006CD1D4},   // alIsEnabled
    {0x0069D270, 0x006CD1AC},   // alHint
    {0x0069D260, 0x006CD1D0},   // alGetBoolean
    {0x0069D250, 0x006CD190},   // alGetInteger
    {0x0069D244, 0x006CD204},   // alGetFloat
    {0x0069D238, 0x006CD214},   // alGetDouble
    {0x0069D228, 0x006CD258},   // alGetBooleanv
    {0x0069D218, 0x006CD1CC},   // alGetIntegerv
    {0x0069D20C, 0x006CD220},   // alGetFloatv
    {0x0069D1FC, 0x006CD168},   // alGetDoublev
    {0x0069D1F0, 0x006CD208},   // alGetString
    {0x0069D1E4, 0x006CD1C0},   // alGetError
    {0x0069D1CC, 0x006CD174},   // alIsExtensionPresent
    {0x0069D1B8, 0x006CD1B0},   // alGetProcAddress
    {0x0069D1A8, 0x006CD180},   // alGetEnumValue
    {0x0069D19C, 0x006CD20C},   // alListeneri
    {0x0069D190, 0x006CD210},   // alListenerf
    {0x0069D180, 0x006CD188},   // alListener3f
    {0x0069D170, 0x006CD218},   // alListenerfv
    {0x0069D160, 0x006CD194},   // alGetListeneri
    {0x0069D150, 0x006CD18C},   // alGetListenerf
    {0x0069D140, 0x006CD240},   // alGetListener3f
    {0x0069D130, 0x006CD184},   // alGetListenerfv
    {0x0069D120, 0x006CD170},   // alGenSources
    {0x0069D110, 0x006CD1BC},   // alDeleteSources
    {0x0069D104, 0x006CD1A0},   // alIsSource
    {0x0069D0F8, 0x006CD14C},   // alSourcei
    {0x0069D0EC, 0x006CD148},   // alSourcef
    {0x0069D0E0, 0x006CD1B4},   // alSource3f
    {0x0069D0D4, 0x006CD16C},   // alSourcefv
    {0x0069D0C4, 0x006CD154},   // alGetSourcei
    {0x0069D0B4, 0x006CD158},   // alGetSourcef
    {0x0069D0A4, 0x006CD150},   // alGetSource3f
    {0x0069D094, 0x006CD198},   // alGetSourcefv
    {0x0069D084, 0x006CD238},   // alSourcePlayv
    {0x0069D074, 0x006CD250},   // alSourcePausev
    {0x0069D064, 0x006CD1A8},   // alSourceStopv
    {0x0069D054, 0x006CD17C},   // alSourceRewindv
    {0x0069D044, 0x006CD1C8},   // alSourcePlay
    {0x0069D034, 0x006CD19C},   // alSourcePause
    {0x0069D024, 0x006CD1A4},   // alSourceStop
    {0x0069D014, 0x006CD140},   // alSourceRewind
    {0x0069D004, 0x006CD23C},   // alGenBuffers
    {0x0069CFF4, 0x006CD1FC},   // alDeleteBuffers
    {0x0069CFE8, 0x006CD1EC},   // alIsBuffer
    {0x0069CFD8, 0x006CD1E8},   // alBufferData
    {0x0069CFC8, 0x006CD228},   // alGetBufferi
    {0x0069CFB8, 0x006CD22C},   // alGetBufferf
    {0x0069CFA0, 0x006CD254},   // alSourceQueueBuffers
    {0x0069CF88, 0x006CD1F8},   // alSourceUnqueueBuffers
    {0x0069CF78, 0x006CD1C4},   // alDistanceModel
    {0x0069CF68, 0x006CD224},   // alDopplerFactor
    {0x0069CF54, 0x006CD178},   // alDopplerVelocity
};
} // namespace

uint32_t __fastcall FUN_005f1d00(void* /*ecx*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * LoadLibraryA_t)(const void*);
    typedef uint32_t(__stdcall * GetProcAddress_t)(uint32_t, const void*);
    const uint32_t lib = reinterpret_cast<LoadLibraryA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B040)))(h2::gaddr(0x0069D3BC));
    h2::gset<uint32_t>(0x006CD26C, lib);
    if (lib == 0) return 0u;
    const GetProcAddress_t gpa = reinterpret_cast<GetProcAddress_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B088)));
    uint32_t r = 0;
    for (int i = 0; i < 70; ++i) {
        const uint32_t module = (i == 0) ? lib : h2::g<uint32_t>(0x006CD26C);
        r = gpa(module, h2::gaddr(kFUN_005f1d00_Procs[i].name));
        h2::gset<uint32_t>(kFUN_005f1d00_Procs[i].slot, r);
    }
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
