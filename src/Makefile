# Author: Dtek (modified with claude) 
# Prompt:
#	Det här är vår ursprungliga make file som vi fick, 
# 	gör så att den fungerar för vår struktur, ändra inget 
# 	som inte krävs för att make file ska fungera för vår map struktur. 
#
# Context:
#	Hela orignal Makefilen + bild på vår folders struktur		

SRC_DIR ?= ./
OBJ_DIR ?= ./build
SOURCES ?= $(shell find $(SRC_DIR) -name '*.c' -or -name '*.S')
OBJECTS ?= $(addsuffix .o, $(basename $(notdir $(SOURCES))))
LINKER ?= $(SRC_DIR)/platform/dtekv-script.lds

TOOLCHAIN ?= riscv32-unknown-elf-
CFLAGS ?= -Wall -nostdlib -O0 -mabi=ilp32 -march=rv32imzicsr -fno-builtin \
          -I$(CURDIR) -I$(CURDIR)/platform -I$(CURDIR)/graphics -I$(CURDIR)/game -I$(CURDIR)/common


build: clean main.bin

main.elf: 
	mkdir -p $(OBJ_DIR)
	cd $(OBJ_DIR) && $(TOOLCHAIN)gcc -c $(CFLAGS) $(addprefix $(CURDIR)/, $(SOURCES))
	cd $(OBJ_DIR) && $(TOOLCHAIN)ld -o $(CURDIR)/$@ -T $(CURDIR)/$(LINKER) $(filter-out boot.o, $(OBJECTS)) $(CURDIR)/platform/softfloat.a

main.bin: main.elf
	$(TOOLCHAIN)objcopy --output-target binary $< $@
	$(TOOLCHAIN)objdump -D $< > $<.txt

clean:
	rm -rf $(OBJ_DIR)
	rm -f *.o *.elf *.bin *.txt

TOOL_DIR ?= ./tools
run: main.bin
	make -C $(TOOL_DIR) "FILE_TO_RUN=$(CURDIR)/$<"