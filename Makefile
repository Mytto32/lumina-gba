.RECIPEPREFIX = >
CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
CFLAGS := -mthumb -mthumb-interwork -O2 -mcpu=arm7tdmi -mtune=arm7tdmi -I$(DEVKITPRO)/libgba/include
LDFLAGS := -specs=gba.specs -L$(DEVKITPRO)/libgba/lib -lgba
all: lumina.gba
lumina.elf: main.c
> $(CC) $(CFLAGS) main.c -o lumina.elf $(LDFLAGS)
lumina.gba: lumina.elf
> $(OBJCOPY) -O binary lumina.elf lumina.gba
clean:
> rm -f lumina.elf lumina.gba
