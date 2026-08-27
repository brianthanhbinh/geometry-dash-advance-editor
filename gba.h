#ifndef GBA_H
#define GBA_H
#define REG_BASE     0x04000000
#define REG_DISPCNT  *(volatile unsigned short*)(REG_BASE + 0x00)
#define REG_KEYINPUT *(volatile unsigned short*)(REG_BASE + 0x130)
#define MODE_3       3
#define BG2_ENABLE   (1 << 10)
#define KEY_A 1
#define KEY_B 2
#define KEY_SELECT 4
#define KEY_START 8
#define KEY_RIGHT 16
#define KEY_LEFT 32
#define KEY_UP 64
#define KEY_DOWN 128
#define KEY_R 256
#define KEY_L 512
#define RGB8(r,g,b) ((((b)>>3)<<10)|(((g)>>3)<<5)|((r)>>3))
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 160
#define TILE_SIZE 16
typedef unsigned short MODE3_LINE;
#define MODE3_FB ((MODE3_LINE (*)[SCREEN_WIDTH])0x06000000)

const unsigned short COLORS[] = {
    RGB8(15,18,28), RGB8(15,18,28), RGB8(0,180,255), RGB8(255,30,60),
    RGB8(255,200,0), RGB8(0,255,128), RGB8(255,0,200), RGB8(255,100,0), 
    RGB8(255,70,30), RGB8(255,0,150), RGB8(255,0,150), RGB8(200,0,0), 
    RGB8(200,0,0), RGB8(0,160,255), RGB8(0,160,255), RGB8(0,255,0),
    RGB8(0,70,110), RGB8(110,15,25), RGB8(110,30,15), RGB8(0,140,220), 
    RGB8(0,140,220), RGB8(30,30,30), RGB8(0,200,255), RGB8(0,200,255), 
    RGB8(0,200,255), RGB8(0,200,255),
    RGB8(255,220,0), RGB8(0,120,255), RGB8(0,255,100) // Màu cổng 1X, 2X, 3X
};

const unsigned char NUM_FONT[8][5] = {
    {7,5,5,5,7}, {2,2,2,2,2}, {7,1,7,4,7}, {7,1,7,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {1,2,4,0,0}, {0,0,0,0,1}
};
const int GAME_VERSION_STRING[] = {1,7,3,6,5,7,5,6}; // Đổi số hiệu HUD: 0 . 9 / 5
#define VERSION_CHAR_COUNT 8
#endif
