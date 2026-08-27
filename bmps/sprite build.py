# File: convert_palette.py
import os
from PIL import Image

# MAP KHÓA CỨNG TOÀN VŨ TRỤ 24 ASSET - ĐỒNG BỘ ĐỒNG LOẠT HỆ KHUNG 16X16!
assets = {
    2:  ("block.bmp",          "tile_solid"),
    3:  ("spike.bmp",          "spike"),
    4:  ("yellow_orb.bmp",     "orb_yellow"),    
    5:  ("start.bmp",          "tile_start"),    
    6:  ("end.bmp",            "tile_end"),      
    7:  ("yellow_pad.bmp",     "pad_yellow"),    
    8:  ("pad_red.bmp",        "pad_red"),       
    9:  ("pink_orb.bmp",       "orb_pink"),      
    10: ("pink_pad.bmp",       "pad_pink"),      
    11: ("orb_red.bmp",        "orb_red"),       
    12: ("blue_pad.bmp",       "pad_blue"),      
    13: ("blue_orb.bmp",       "orb_blue"),      
    15: ("green_orb.bmp",      "orb_green_j"),   
    16: ("fake_block.bmp",     "fake_block"),    
    17: ("fake_spike.bmp",     "fake_spike"),    
    19: ("slope-u.bmp",        "slope_up"),   
    20: ("slope-d.bmp",        "slope_down"), 
    21: ("black_orb.bmp",      "orb_black"),     
    22: ("half-h.bmp",         "half_top"),   
    24: ("half_v.bmp",         "half_left"),  
    26: ("speed_1.bmp",        "portal_speed_1x"),
    27: ("speed_2.bmp",        "portal_speed_2x"),
    28: ("speed_3.bmp",        "portal_speed_3x"),
    29: ("ship_portal.bmp",    "portal_ship"),
    30: ("cube_portal.bmp",    "portal_cube"),
    31: ("classic.bmp",        "ui_classic"),    
    32: ("plat.bmp",           "ui_plat"),
    98: ("cube.bmp",           "skin_cube"),     # Ép phẳng chuẩn vuông 16x16!
    99: ("ship.bmp",           "skin_ship")      # Ép phẳng chuẩn vuông 16x16!
}

with open("sprites.h", "w") as f:
    f.write("#ifndef SPRITES_H\n#define SPRITES_H\n\n")
    if os.path.exists("bg.bmp"):
        bg_img = Image.open("bg.bmp")
        if bg_img.mode != 'P': bg_img = bg_img.convert('P', palette=Image.Palette.ADAPTIVE, colors=16)
        bg_pal = bg_img.getpalette()
        f.write("static const unsigned short bg_pal[] = {")
        for i in range(16):
            r, g, b = bg_pal[i*3], bg_pal[i*3+1], bg_pal[i*3+2]
            f.write("0x" + "{:04X}".format(((b>>3)<<10)|((g>>3)<<5)|(r>>3)) + ",")
        f.write("};\nstatic const unsigned char bg_pixels[] = {")
        for y in range(160):
            for x in range(240): f.write(str(bg_img.getpixel((x, y))) + ",")
        f.write("};\n\n")
    else:
        f.write("static const unsigned short bg_pal[] = {0};\nstatic const unsigned char bg_pixels[] = {0};\n\n")

    for tid, (file_name, name) in assets.items():
        if not os.path.exists(file_name):
            f.write("static const unsigned short " + name + "_pal[] = {0};\nstatic const unsigned char " + name + "_pixels[] = {0};\n\n")
            continue
        raw_img = Image.open(file_name)
        img = raw_img.convert('P') if raw_img.mode != 'P' else raw_img
        
        # ĐỒNG BỘ KỊCH KHUÂN: Tất cả asset bao gồm cả Cube và Ship đều chạy phẳng hệ 16x16!
        sz = 16
        fixed_img = Image.new("P", (sz, sz), 0)
        fixed_img.putpalette(img.getpalette())
        fixed_img.paste(img.crop((0, 0, min(sz, img.width), min(sz, img.height))))
        palette = fixed_img.getpalette()
        num_colors = min(256, len(palette) // 3) if palette else 16
        
        f.write("static const unsigned short " + name + "_pal[] = {")
        for i in range(num_colors):
            r, g, b = palette[i*3], palette[i*3+1], palette[i*3+2]
            f.write("0x" + "{:04X}".format(((b>>3)<<10)|((g>>3)<<5)|(r>>3)) + ",")
        f.write("};\nstatic const unsigned char " + name + "_pixels[] = {")
        for y in range(sz):
            for x in range(sz): f.write(str(fixed_img.getpixel((x, y))) + ",")
        f.write("};\n\n")
    f.write("#endif\n")
print("\n-> ĐẠI TOÀN THẮNG v1.7.0 ÔNG ƠI!!! Đã giải phóng hoàn toàn skin Cube và Ship chuẩn hệ 16x16!")
