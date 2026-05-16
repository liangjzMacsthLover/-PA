#include <am.h>
#include <x86.h>

#define RTC_PORT 0x48   // Note that this is not standard
#define I8042_DATA_PORT 0x60
#define I8042_STATUS_PORT 0x64

static unsigned long boot_time;

void _ioe_init() {
  boot_time = inl(RTC_PORT);
}

unsigned long _uptime() {

  return inl(RTC_PORT) - boot_time;
}

uint32_t* const fb = (uint32_t *)0x40000;

_Screen _screen = {
  .width  = 400,
  .height = 300,
};

extern void* memcpy(void *, const void *, int);

void _draw_rect(const uint32_t *pixels, int x, int y, int w, int h) {
  for (int i = 0; i < h; i++) {
        memcpy(fb + (y + i) * _screen.width + x,
               pixels + i * w,
               w * 4);
  }
}

void _draw_sync() {
}

int _read_key() {
  // 1. 读取键盘状态端口 0x64
    uint8_t impresskey = inb(I8042_STATUS_PORT);

    // 2. 判断：状态位 bit0 == 1 表示有按键就绪
    if (impresskey & 0x01) {
        // 3. 从数据端口 0x60 读取 8 位扫描码
        return inb(I8042_DATA_PORT);
    } else {
        // 4. 无按键
        return _KEY_NONE;
    }
}


