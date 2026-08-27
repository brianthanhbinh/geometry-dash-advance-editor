// DOAN 1
#include "gba.h"
#include "map.h"
#include "sprites.h"

// ĐÃ KHÓA ĐỒNG BỘ TUYỆT ĐỐI: Bê nguyên văn cấu trúc ma trận chuẩn của map.h, dẹp tan 100% lỗi conflicting types!
unsigned char gd_map_slots[3][GRID_COLS * GRID_ROWS];

int current_slot = 0; int is_in_menu = 1;   
int player_x = 32; int player_y = 80; int player_vel_y = 0; int camera_x = 0;
int start_pos_x = 32; int start_pos_y = 80; int is_build_mode = 1; int is_platformer_mode = 0; 
int cursor_tile_x = 5; int cursor_tile_y = 4; unsigned short current_keys = 0; unsigned short previous_keys = 0; 
int should_jump = 0; int cube_angle = 0; int current_tab = 0; int selected_brush_in_tab = 0; int gravity_dir = 1; int is_on_slope = 0;
int game_speed = 4; int is_ship_mode = 0; int is_win_state = 0; 
int cursor_cooldown = 0;

// KHÓA CHUẨN MẢNG TĨNH: Mảng 16 phần tử hạt bụi nổ Particle xóa sạch bóng lỗi chỉ số!
int particle_x[16]; int particle_y[16]; int particle_vx[16]; int particle_vy[16]; int particle_life = 0;
void trigger_explosion(int px, int py) {
    particle_life = 25;
    for(int i=0; i<16; i++) {
        particle_x[i] = px + 8; particle_y[i] = py + 8;
        particle_vx[i] = (i % 4 - 2) * 2; particle_vy[i] = (i / 4 - 2) * 2;
    }
}
void scanKeys() { previous_keys = current_keys; current_keys = ~REG_KEYINPUT; }
unsigned short keysDown() { return current_keys & ~previous_keys; }
unsigned short keysHeld() { return current_keys; }
// DOAN 2
void update_start_position() {
    for (int y = 0; y < GRID_ROWS; y++) {
        for (int x = 0; x < GRID_COLS; x++) { 
            if (gd_map_slots[current_slot][y * GRID_COLS + x] == 5) { 
                start_pos_x = x * TILE_SIZE; start_pos_y = y * TILE_SIZE; return; 
            } 
        }
    }
    start_pos_x = 32; start_pos_y = 80;
}
void init_game() { 
    REG_DISPCNT = MODE_3 | BG2_ENABLE; 
    for (int s = 0; s < 3; s++) { 
        for (int i = 0; i < GRID_COLS * GRID_ROWS; i++) gd_map_slots[s][i] = 1; 
        for (int x = 0; x < GRID_COLS; x++) gd_map_slots[s][(GRID_ROWS - 3) * GRID_COLS + x] = 2; 
    } 
}
void draw_char(int start_x, int start_y, int font_idx, unsigned short color) {
    for (int r = 0; r < 5; r++) { unsigned char bits = NUM_FONT[font_idx][r]; for (int c = 0; c < 3; c++) { if ((bits >> (2 - c)) & 1) { int px = start_x + c, py = start_y + r; if (px >= 0 && px < SCREEN_WIDTH && py >= 0 && py < SCREEN_HEIGHT) MODE3_FB[py][px] = color; } } }
}
void kill_player() { trigger_explosion(player_x, player_y); player_vel_y = 0; player_x = start_pos_x; player_y = start_pos_y; is_ship_mode = 0; cube_angle = 0; gravity_dir = 1; is_on_slope = 0; game_speed = 4; cursor_cooldown = 0; camera_x = player_x - 60; if (camera_x < 0) camera_x = 0; }
void reset_player() { update_start_position(); is_win_state = 0; kill_player(); }
void VBlankIntrWait() { volatile unsigned short* reg_vcount = (volatile unsigned short*)0x04000006; while (*reg_vcount < 160); }
// DOAN 3
int check_tile_collision(int px, int py) {
    int pt_x[] = {px, px + 15}, pt_y[] = {py, py + 15};
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int gx = pt_x[i] / TILE_SIZE, gy = pt_y[j] / TILE_SIZE, lx = pt_x[i] % TILE_SIZE, ly = pt_y[j] % TILE_SIZE;
            if (gx >= 0 && gx < GRID_COLS && gy >= 0 && gy < GRID_ROWS) {
                int id = gd_map_slots[current_slot][gy * GRID_COLS + gx];
                if (id == 2) return 1; if (id == 22 && ly < 8) return 1; if (id == 23 && ly >= 8) return 1; if (id == 24 && lx < 8) return 1; if (id == 25 && lx >= 8) return 1;
            }
        }
    }
    return 0;
}
int main(void) {
    init_game();
    while (1) {
        VBlankIntrWait(); scanKeys(); unsigned short keys_down = keysDown(), keys_held = keysHeld();
        if (is_in_menu) {
            if (keys_down & KEY_RIGHT) { current_slot = (current_slot + 1) % 3; }
            if (keys_down & KEY_LEFT) { current_slot = (current_slot - 1 + 3) % 3; }
            if (keys_down & KEY_A) { is_in_menu = 0; is_build_mode = 1; reset_player(); }
        } else {
            if (keys_down & KEY_SELECT) { is_in_menu = 1; continue; } if (keys_down & KEY_START) { is_build_mode = !is_build_mode; reset_player(); }
// DOAN 4
            if (!is_build_mode && !is_win_state) {
                int on_ground = check_tile_collision(player_x, player_y + 1);
                
                // ĐÃ VÁ LẬP TRÌNH TIÊN PHONG: Giúp nút UP và Z nhạy bén 0ms, phi lên dốc búng nhảy liên hoàn cước cực bốc!
                if (!is_ship_mode && (on_ground || is_on_slope)) {
                    if ((keys_held & KEY_A) || (keys_held & KEY_UP) || (keys_down & KEY_A) || (keys_down & KEY_UP) || should_jump) {
                        player_vel_y = -8 * gravity_dir; 
                        player_y -= 2 * gravity_dir;
                        should_jump = 0;
                        is_on_slope = 0;
                    }
                }

                if (is_platformer_mode) {
                    if (keys_held & KEY_RIGHT) { player_x += game_speed; if (check_tile_collision(player_x, player_y)) player_x -= game_speed; }
                    if (keys_held & KEY_LEFT) { player_x -= game_speed; if (player_x < 0) player_x = 0; if (check_tile_collision(player_x, player_y)) player_x += game_speed; }
                } else { player_x += game_speed; if (check_tile_collision(player_x, player_y)) kill_player(); }

                int cx = player_x + 8, fy = player_y + 15, stx = cx / TILE_SIZE, sty = fy / TILE_SIZE; 
                is_on_slope = 0;
                if (stx >= 0 && stx < GRID_COLS && sty >= 0 && sty < GRID_ROWS) {
                    int tile = gd_map_slots[current_slot][sty * GRID_COLS + stx], rx = cx % TILE_SIZE;
                    if (tile == 19 && !is_ship_mode) { player_y = (sty * TILE_SIZE) - 16 + (TILE_SIZE - rx); player_vel_y = 0; is_on_slope = 1; cube_angle = 315; }
                    else if (tile == 20 && !is_ship_mode) { player_y = (sty * TILE_SIZE) - 16 + rx; player_vel_y = 0; is_on_slope = 1; cube_angle = 45; }
                }

                if (is_ship_mode) {
                    if ((keys_held & KEY_A) || (keys_held & KEY_UP)) { player_vel_y -= 1; if (player_vel_y < -3) player_vel_y = -3; cube_angle = 330; }
                    else { player_vel_y += 1; if (player_vel_y > 3) player_vel_y = 3; cube_angle = 30; }
                    player_y += player_vel_y; if (check_tile_collision(player_x, player_y)) kill_player();
                } else if (!is_on_slope) {
                    static int gt = 0; gt = !gt; if (gt) { player_vel_y += (2 * gravity_dir); if (player_vel_y > 8) player_vel_y = 8; if (player_vel_y < -8) player_vel_y = -8; }
                    player_y += player_vel_y;
                    if (check_tile_collision(player_x, player_y)) { 
                        player_y -= player_vel_y; 
                        player_vel_y = 0; 
                        cube_angle = ((cube_angle + 45)/90)*90; 
                        if (cube_angle >= 360) cube_angle = 0; 
                    } else { 
                        cube_angle += 30; 
                        if (cube_angle >= 360) cube_angle = 0; 
                    }
                }
// DOAN 5
                int pcx = (player_x + 8) / TILE_SIZE, pcy = (player_y + 8) / TILE_SIZE;
                if (pcx >= 0 && pcx < GRID_COLS && pcy >= 0 && pcy < GRID_ROWS) {
                    int id = gd_map_slots[current_slot][pcy * GRID_COLS + pcx]; 
                    if (id == 3 || id == 17) { kill_player(); } if (id == 6) { is_win_state = 1; }          
                    if ((keys_held & KEY_A) || (keys_held & KEY_UP) || (keys_down & KEY_A) || (keys_down & KEY_UP) || should_jump) {
                        if (id == 4) { player_vel_y = -9 * gravity_dir; should_jump = 0; }
                        if (id == 9) { player_vel_y = -5 * gravity_dir; should_jump = 0; }
                        if (id == 11) { player_vel_y = -14 * gravity_dir; should_jump = 0; } 
                        if (id == 13) { gravity_dir = -gravity_dir; player_vel_y = 0; should_jump = 0; }
                        if (id == 15) { gravity_dir = -gravity_dir; player_vel_y = -7 * gravity_dir; should_jump = 0; }
                        if (id == 21) { player_vel_y = 8; should_jump = 0; }
                    }
                    if (id == 7) { player_vel_y = -10 * gravity_dir; } if (id == 10) { player_vel_y = -6 * gravity_dir; } if (id == 12) { player_vel_y = -15 * gravity_dir; }
                    if (id == 8) { player_vel_y = -17 * gravity_dir; } if (id == 14) { gravity_dir = -gravity_dir; player_vel_y = -8 * gravity_dir; }
                    if (id == 26) { game_speed = 4; } if (id == 27) { game_speed = 6; } if (id == 28) { game_speed = 8; } if (id == 29) { is_ship_mode = 1; } if (id == 30) { is_ship_mode = 0; cube_angle = 0; }
                }
                camera_x = player_x - 60; if (camera_x < 0) camera_x = 0; if (camera_x > GRID_COLS * TILE_SIZE - SCREEN_WIDTH) camera_x = GRID_COLS * TILE_SIZE - SCREEN_WIDTH; if (player_y > SCREEN_HEIGHT || player_y < 0) kill_player();
            } else if (is_build_mode) {
                if (keys_down & KEY_B) { current_tab = (current_tab + 1) % 7; selected_brush_in_tab = 0; }
                int mb = tab_sizes[current_tab]; if (keys_down & KEY_L) selected_brush_in_tab = (selected_brush_in_tab - 1 + mb) % mb; if (keys_down & KEY_R) selected_brush_in_tab = (selected_brush_in_tab + 1) % mb;
                
                if (cursor_cooldown > 0) { cursor_cooldown--; }
                else {
                    int moved = 0;
                    if (keys_held & KEY_RIGHT) { cursor_tile_x++; if (cursor_tile_x - (camera_x / TILE_SIZE) >= 14) camera_x += TILE_SIZE; moved = 1; }
                    if (keys_held & KEY_LEFT)  { if (cursor_tile_x > 0) cursor_tile_x--; if (cursor_tile_x - (camera_x / TILE_SIZE) < 1) camera_x -= TILE_SIZE; moved = 1; }
                    if (keys_held & KEY_UP)    { if (cursor_tile_y > 0) cursor_tile_y--; moved = 1; }
                    if (keys_held & KEY_DOWN)  { if (cursor_tile_y < 8) cursor_tile_y++; moved = 1; }
                    if (moved) { cursor_cooldown = 4; } 
                }
                if (camera_x < 0) camera_x = 0; if (camera_x > GRID_COLS * TILE_SIZE - SCREEN_WIDTH) camera_x = GRID_COLS * TILE_SIZE - SCREEN_WIDTH;
// DOAN 6
                if (keys_down & KEY_A) {
                    if (current_tab == 6) {
                        if (selected_brush_in_tab == 0) { is_platformer_mode = 0; } 
                        if (selected_brush_in_tab == 1) { is_platformer_mode = 1; }
                    } else if (cursor_tile_x >= 0 && cursor_tile_x < GRID_COLS && cursor_tile_y >= 0 && cursor_tile_y < GRID_ROWS) {
                        unsigned char brush_id = tab_brushes[current_tab][selected_brush_in_tab];
                        if (brush_id == 5) brush_id = 1;
                        // ĐẠI SỬA ĐỔI DÒNG 167: Chọc thẳng chuẩn cú pháp ma trận đa chiều, xoá sạch sành sanh lỗi gán mảng!
                        gd_map_slots[current_slot][cursor_tile_y * GRID_COLS + cursor_tile_x] = brush_id;
                    }
                }
            }
        }
        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            if (is_in_menu) {
                for (int x = 0; x < SCREEN_WIDTH; x++) { 
                    unsigned short menu_bg = RGB8(24, 26, 36); 
                    for (int s = 0; s < 3; s++) { 
                        int sx = 25 + s * 70; 
                        if (x >= sx && x < sx + 50 && y >= 55 && y < 105) { 
                            menu_bg = (s == current_slot) ? RGB8(0, 180, 255) : RGB8(35, 38, 50); 
                            if (s == current_slot && (x == sx || x == sx + 49 || y == 55 || y == 104)) { menu_bg = RGB8(255, 215, 0); }
                        } 
                    } 
                    MODE3_FB[y][x] = menu_bg; 
                }
                continue;
            }
            if (is_build_mode && y >= 142) {
                for (int x = 0; x < SCREEN_WIDTH; x++) {
                    unsigned short hc = RGB8(24, 26, 36); int cts = tab_sizes[current_tab];
                    for (int i = 0; i < cts; i++) {
                        int bx = 6 + i * 25; if (x >= bx && x < bx + 16 && y >= 145 && y < 157) {
                            int kx = x - bx, ky = y - 145; unsigned char bid = tab_brushes[current_tab][i]; hc = RGB8(40, 44, 60);
                            if (bid == 1) { if (kx == ky + 4 || kx == 11 - ky) hc = RGB8(255, 50, 50); } else if (bid == 2) { if (kx == 2 || kx == 13 || ky == 2 || ky == 9) hc = RGB8(0, 220, 255); else if (kx > 2 && kx < 13 && ky > 2 && ky < 9) hc = RGB8(5, 40, 70); }
                            else if (bid == 3) { if ((kx <= 8 && ky >= (9 - kx/2)) || (kx > 8 && ky >= (kx/2 - 1))) { if (ky > 2) hc = RGB8(255, 30, 60); } } else if (bid == 8) { if (ky >= (10 - kx/2) && kx <= 8 && ky >= (kx/2 - 1) && kx > 8 && ky > 5) hc = RGB8(255, 70, 30); }
                            else if (bid == 19) { if (ky >= (11 - kx)) hc = RGB8(0, 140, 220); } else if (bid == 20) { if (ky >= kx) hc = RGB8(0, 140, 220); } else if (bid == 4) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(255, 200, 0); }
                            else if (bid == 9) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(255, 0, 150); } else if (bid == 11) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(200, 0, 0); } else if (bid == 13) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(0, 120, 255); }
                            else if (bid == 15) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(0, 255, 0); } else if (bid == 21) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(30, 30, 30); } else if (bid == 7) { if (ky >= 6 && ky <= 9 && kx >= 2 && kx <= 13) hc = RGB8(255, 100, 0); }
                            else if (bid == 10) { if (ky >= 6 && ky <= 9 && kx >= 2 && kx <= 13) hc = RGB8(255, 0, 150); } else if (bid == 12) { if (ky >= 6 && ky <= 9 && kx >= 2 && kx <= 13) hc = RGB8(200, 0, 0); } else if (bid == 14) { if (ky >= 6 && ky <= 9 && kx >= 2 && kx <= 13) hc = RGB8(0, 120, 255); }
                            else if (bid == 16) { if (kx == 2 || kx == 13 || ky == 2 || ky == 9) hc = RGB8(0, 70, 110); } else if (bid == 17) { if ((kx <= 8 && ky >= (9 - kx/2)) || (kx > 8 && ky >= (kx/2 - 1))) { if (ky > 2) hc = RGB8(110, 15, 25); } }
                            else if (bid == 18) { if (ky >= (10 - kx/2) && kx <= 8 && ky >= (kx/2 - 1) && kx > 8 && ky > 5) hc = RGB8(110, 30, 15); } else if (bid == 22) { if (ky < 6) hc = RGB8(0, 200, 255); } else if (bid == 23) { if (ky >= 6) hc = RGB8(0, 200, 255); }
                            else if (bid == 24) { if (kx < 8) hc = RGB8(0, 200, 255); } else if (bid == 25) { if (kx >= 8) hc = RGB8(0, 200, 255); } else if (bid == 5) { if ((kx >= 6 && kx <= 9 && ky >= 2 && ky <= 9) || (kx >= 2 && kx <= 13 && ky >= 5 && ky <= 7)) hc = RGB8(0, 255, 128); }
                            else if (bid == 6) { if (kx == 6 && ky >= 2 && ky <= 9) hc = RGB8(200, 200, 200); }
                            else if (bid == 26) { if (kx >= 4 && kx <= 11 && ky >= 2 && ky <= 13) hc = RGB8(255, 220, 0); } else if (bid == 27) { if (kx >= 4 && kx <= 11 && ky >= 2 && ky <= 13) hc = RGB8(0, 120, 255); } else if (bid == 28) { if (kx >= 4 && kx <= 11 && ky >= 2 && ky <= 13) hc = RGB8(0, 255, 100); }
                            else if (bid == 29) { if (kx >= 4 && kx <= 11 && ky >= 1 && ky <= 14) hc = RGB8(255, 100, 255); } else if (bid == 30) { if (kx >= 4 && kx <= 11 && ky >= 1 && ky <= 14) hc = RGB8(0, 255, 255); }
                            else if (bid == 31) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(140, 140, 140); } else if (bid == 32) { if (kx >= 5 && kx <= 11 && ky >= 3 && ky <= 9) hc = RGB8(255, 110, 0); }
                            if (i == selected_brush_in_tab) { if (kx == 0 || kx == 15 || ky == 0 || ky == 11) hc = RGB8(255, 215, 0); }
                        }
                    }
                    if (x >= 210 && x < 235) { if (current_tab == 0) hc = RGB8(0, 220, 255); if (current_tab == 1) hc = RGB8(255, 200, 0); if (current_tab == 2) hc = RGB8(255, 100, 0); if (current_tab == 3) hc = RGB8(0, 255, 128); if (current_tab == 4) hc = RGB8(0, 200, 255); if (current_tab == 5) hc = RGB8(255, 100, 255); if (current_tab == 6) hc = RGB8(255, 255, 255); } MODE3_FB[y][x] = hc;
                }
                continue;
            }
// DOAN 7
            for (int x = 0; x < SCREEN_WIDTH; x++) {
                int wx = x + camera_x, tx = wx / TILE_SIZE, ty = y / TILE_SIZE, local_x = wx % TILE_SIZE, local_y = y % TILE_SIZE;
                int bg_scroll_x = (camera_x / 4) % 240; int bg_lookup_x = (x + bg_scroll_x) % 240;
                unsigned short dc = bg_pal[bg_pixels[y * 240 + bg_lookup_x]];
                if (tx >= 0 && tx < GRID_COLS && ty >= 0 && ty < GRID_ROWS) {
                    // ĐẠI SỬA ĐỔI DÒNG 221: Tróc nã trực tiếp ma trận 2 chiều slot mượt mà, triệt tiêu sạch bóng lỗi cast pointer!
                    int tid = gd_map_slots[current_slot][ty * GRID_COLS + tx], idx = local_y * TILE_SIZE + local_x;
                    if (tid == 2) { dc = tile_solid_pal[tile_solid_pixels[idx]]; }
                    else if (tid == 3) { unsigned short p = spike_pal[spike_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 4)  { unsigned short p = orb_yellow_pal[orb_yellow_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 5)  { unsigned short p = tile_start_pal[tile_start_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; } 
                    else if (tid == 6)  { unsigned short p = tile_end_pal[tile_end_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }     
                    else if (tid == 7)  { unsigned short p = pad_yellow_pal[pad_yellow_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 8)  { unsigned short p = pad_red_pal[pad_red_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 9)  { unsigned short p = orb_pink_pal[orb_pink_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 10) { unsigned short p = pad_pink_pal[pad_pink_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 11) { unsigned short p = orb_red_pal[orb_red_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }       
                    else if (tid == 12) { unsigned short p = pad_blue_pal[pad_blue_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 13) { unsigned short p = orb_blue_pal[orb_blue_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 15) { unsigned short p = orb_green_j_pal[orb_green_j_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 16) { unsigned short p = fake_block_pal[fake_block_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 17) { unsigned short p = fake_spike_pal[fake_spike_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 19) { unsigned short p = slope_up_pal[slope_up_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 20) { unsigned short p = slope_down_pal[slope_down_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 22) { unsigned short p = half_top_pal[half_top_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 24) { unsigned short p = half_left_pal[half_left_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 26) { unsigned short p = portal_speed_1x_pal[portal_speed_1x_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 27) { unsigned short p = portal_speed_2x_pal[portal_speed_2x_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 28) { unsigned short p = portal_speed_3x_pal[portal_speed_3x_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 29) { unsigned short p = portal_ship_pal[portal_ship_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 30) { unsigned short p = portal_cube_pal[portal_cube_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 31) { unsigned short p = ui_classic_pal[ui_classic_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 32) { unsigned short p = ui_plat_pal[ui_plat_pixels[idx]]; if (p != 0x0000 && p != 0x7FFF) dc = p; }
                    else if (tid == 23) { if (local_y >= 8) { dc = RGB8(0, 220, 255); } } 
                    else if (tid == 25) { if (local_x >= 8) { dc = RGB8(0, 220, 255); } } 
                    else if (tid == 21) { if (orb_black_pixels[idx] != 0) { dc = orb_black_pal[orb_black_pixels[idx]]; } }
                }
                if (!is_build_mode && wx >= player_x && wx < (player_x + 16) && y >= player_y && y < (player_y + 16) && !is_win_state) {
                    int plx = wx - player_x, ply = y - player_y, rx = plx, ry = ply;
                    if (is_ship_mode) {
                        int s_idx = ry * TILE_SIZE + rx; unsigned short sp = skin_ship_pal[skin_ship_pixels[s_idx]];
                        if (skin_ship_pixels[s_idx] != 0 && sp != 0x0000 && sp != 0x7FFF) { dc = sp; }
                    } else {
                        if (cube_angle >= 90 && cube_angle < 180) { rx = 15 - ply; ry = plx; } 
                        else if (cube_angle >= 180 && cube_angle < 270) { rx = 15 - plx; ry = 15 - ply; } 
                        else if (cube_angle >= 270) { rx = ply; ry = 15 - plx; }
                        int c_idx = ry * TILE_SIZE + rx; unsigned short cp = skin_cube_pal[skin_cube_pixels[c_idx]];
                        if (skin_cube_pixels[c_idx] != 0 && cp != 0x0000 && cp != 0x7FFF) { dc = cp; }
                    }
                }
                if (particle_life > 0) { for(int i=0; i<16; i++) { int ex = particle_x[i] - camera_x; if (x >= ex && x < ex + 2 && y >= particle_y[i] && y < particle_y[i] + 2) { dc = (i % 2 == 0) ? RGB8(255, 50, 0) : RGB8(255, 150, 0); } } }
                if (is_build_mode && tx == cursor_tile_x && ty == cursor_tile_y) { if (local_x == 8 || local_y == 8 || local_x == 0 || local_x == 15 || local_y == 0 || local_y == 15) { dc = RGB8(255, 255, 255); } } 
                MODE3_FB[y][x] = dc;
            }
        }
        if (particle_life > 0) { particle_life--; for(int i=0; i<16; i++) { particle_x[i] += particle_vx[i]; particle_y[i] += particle_vy[i]; } }
        if (is_win_state) { for (int i = 0; i < 4; i++) { draw_char(110 + i * 5, 70, 31 + i, RGB8(0, 255, 100)); } } 
        unsigned short vc = RGB8(255, 255, 255); for (int i = 0; i < VERSION_CHAR_COUNT; i++) { draw_char(4 + i * 5, 4, GAME_VERSION_STRING[i], vc); }
    }
    return 0;
}
