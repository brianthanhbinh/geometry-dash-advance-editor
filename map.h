#ifndef MAP_H
#define MAP_H

#define GRID_COLS 100
#define GRID_ROWS 10
#define TILE_SIZE 16

// ĐÃ SỬA CHUẨN CHỈ: Ép ma trận 2 chiều 3 tầng Slot ăn khớp kịch khung 100% với main.c!
extern unsigned char gd_map_slots[3][GRID_COLS * GRID_ROWS];

const int tab_sizes[] = {6, 6, 4, 7, 4, 5, 2}; 
const unsigned char tab_brushes[7][8] = {
    {1, 2, 3, 8, 19, 20, 0, 0},     // Tab 0: SOLID
    {4, 9, 11, 13, 15, 21, 0, 0},   // Tab 1: ORB
    {7, 10, 12, 14, 0, 0, 0, 0},    // Tab 2: PAD
    {5, 6, 16, 17, 18, 0, 0, 0},    // Tab 3: DECO & TROLL (Fake Block, Fake Spike)
    {22, 23, 24, 25, 0, 0, 0, 0},   // Tab 4: HALF BLOCK
    {26, 27, 28, 29, 30, 0, 0, 0},   // Tab 5: PORTALS
    {31, 32, 0, 0, 0, 0, 0, 0}      // Tab 6: SETTINGS (31=Classic công tắc, 32=Plat công tắc)
};

#endif
