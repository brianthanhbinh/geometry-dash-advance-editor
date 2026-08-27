all:
	C:/devkitPro/devkitARM/bin/arm-none-eabi-gcc -mthumb -mthumb-interwork -O2 -Wall -fomit-frame-pointer -ffast-math -o gda_obby_maker.elf main.c -specs=gba.specs
	C:/devkitPro/devkitARM/bin/arm-none-eabi-objcopy -O binary gda_obby_maker.elf gda_obby_maker.gba
	rm -f gda_obby_maker.elf
