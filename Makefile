.RECIPEPREFIX = >
CC := /opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc
OBJCOPY := /opt/devkitpro/devkitARM/bin/arm-none-eabi-objcopy
CFLAGS := -mthumb -mthumb-interwork -O2 -mcpu=arm7tdmi -mtune=arm7tdmi -I/opt/devkitpro/libgba/include
LDFLAGS := -specs=gba.specs -L/opt/devkitpro/libgba/lib -lgba
all: lumina.gba
lumina.elf: main.c
> $(CC) $(CFLAGS) main.c -o lumina.elf $(LDFLAGS)
lumina.gba: lumina.elf
> $(OBJCOPY) -O binary lumina.elf lumina.gba
clean:
> rm -f lumina.elf lumina.gba
