#pragma once

#ifdef LIBTWL_ARM9
#ifdef __cplusplus
extern "C" void* memUncached(void* address);
#else
void* memUncached(void* address);
#endif
#define SHARED_MEM_U16(addr)        (*(vu16*)memUncached((void*)(addr)))
#else
#define SHARED_MEM_U16(addr)        (*(vu16*)(addr))
#endif

#define SHARED_KEY_XY               SHARED_MEM_U16(0x02FFFFA8)
#define SHARED_TOUCH_X              SHARED_MEM_U16(0x02FFFFAA)
#define SHARED_TOUCH_Y              SHARED_MEM_U16(0x02FFFFAC)
#define SHARED_BATTERY_STATUS       SHARED_MEM_U16(0x02FFFFAE)

#define SHARED_BATTERY_LEVEL_MASK   0x0007
#define SHARED_BATTERY_CHARGING     (1 << 7)
#define SHARED_BATTERY_VALID        (1 << 8)
