#pragma once

#define SHARED_KEY_XY               (*(vu16*)0x02FFFFA8)
#define SHARED_TOUCH_X              (*(vu16*)0x02FFFFAA)
#define SHARED_TOUCH_Y              (*(vu16*)0x02FFFFAC)
#define SHARED_BATTERY_STATUS       (*(vu16*)0x02FFFFAE)

#define SHARED_BATTERY_LEVEL_MASK   0x0007
#define SHARED_BATTERY_CHARGING     (1 << 7)
#define SHARED_BATTERY_VALID        (1 << 8)
