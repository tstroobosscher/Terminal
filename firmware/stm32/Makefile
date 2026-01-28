CWD = $(shell pwd)

PROJECT_ROOT=$(CWD)
DOWNLOAD_DIR=$(PROJECT_ROOT)/dl

STAMP_DOWNLOADED = $(PROJECT_ROOT)/.stamp_downloaded
STAMP_EXTRACTED = $(PROJECT_ROOT)/.stamp_extracted

###############################################################################

STM32L4XX_HAL_URL=https://github.com/STMicroelectronics/stm32l4xx-hal-driver/archive/refs/tags/v1.13.6.tar.gz
STM32L4XX_HAL_DIR=$(PROJECT_ROOT)/stm32l4xx-hal-driver
STM32L4XX_HAL_FILENAME=v1.13.6.tar.gz

CMSIS_DEVICE_L4_URL=https://github.com/STMicroelectronics/cmsis-device-l4/archive/refs/tags/v1.7.5.tar.gz
CMSIS_DEVICE_L4_DIR=$(PROJECT_ROOT)/cmsis-device-l4
CMSIS_DEVICE_L4_FILENAME=v1.7.5.tar.gz

STM32_CUBE_L4_URL=https://github.com/STMicroelectronics/STM32CubeL4/archive/refs/tags/v1.18.2.tar.gz
STM32_CUBE_L4_DIR=$(PROJECT_ROOT)/stm32-cube-l4
STM32_CUBE_L4_FILENAME=v1.18.2.tar.gz

STM32L4XX_NUCLEO_URL=https://github.com/STMicroelectronics/stm32l4xx-nucleo-32-bsp/archive/refs/tags/v1.0.5.tar.gz
STM32L4XX_NUCLEO_DIR=$(PROJECT_ROOT)/stm32l4xx-nucleo
STM32L4XX_NUCLEO_FILENAME=v1.0.5.tar.gz

# Project specific
TARGET = main.elf
SRC_DIR = $(CWD)
INC_DIR = $(CWD)

LD_SCRIPT = stm32l443kcux.ld

# Toolchain
CC = arm-none-eabi-gcc
DB = arm-none-eabi-gdb

OBJCOPY = arm-none-eabi-objcopy

# Project sources
SRC_FILES = $(wildcard $(SRC_DIR)*.c) $(wildcard $(SRC_DIR)*/*.c)

SRC_FILES += $(STM32L4XX_NUCLEO_DIR)/stm32l4xx_nucleo_32.c

SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal.c
SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_cortex.c
SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_rcc.c
SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_gpio.c
SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_pwr.c
SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_pwr_ex.c

# SRC_FILES += $(wildcard $(STM32L4XX_HAL_DIR)/Src/Legacy/*.c)

ASM_FILES = $(wildcard $(SRC_DIR)*.s) $(wildcard $(SRC_DIR)*/*.s)

ASM_FILES += $(CMSIS_DEVICE_L4_DIR)/Source/Templates/gcc/startup_stm32l432xx.s

# Project includes
INCLUDES   = -I$(INC_DIR)

# Vendor sources: Note that files in "Templates" are normally copied into project for customization,
# but that is not necessary for this simple project.
# ASM_FILES += $(VENDOR_ROOT)Drivers/CMSIS/Device/ST/STM32F7xx/Source/Templates/gcc/startup_stm32f767xx.s
# SRC_FILES += $(VENDOR_ROOT)Drivers/CMSIS/Device/ST/STM32F7xx/Source/Templates/system_stm32f7xx.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/BSP/STM32F7xx_Nucleo_144/stm32f7xx_nucleo_144.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_cortex.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_dma.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_exti.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_flash.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_gpio.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_pwr.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_pwr_ex.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_rcc.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_rcc_ex.c
# SRC_FILES += $(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Src/stm32f7xx_hal_uart.c

# # Vendor includes
# INCLUDES += -I$(VENDOR_ROOT)Drivers/CMSIS/Core/Include
# INCLUDES += -I$(VENDOR_ROOT)Drivers/CMSIS/Device/ST/STM32F7xx/Include
# INCLUDES += -I$(VENDOR_ROOT)Drivers/STM32F7xx_HAL_Driver/Inc
# INCLUDES += -I$(VENDOR_ROOT)Drivers/BSP/STM32F7xx_Nucleo_144

# Compiler Flags
CFLAGS  = -g -O0 -Wall -Wextra -Warray-bounds -Wno-unused-parameter
CFLAGS += -mcpu=cortex-m4
CFLAGS += -mthumb
CFLAGS += -mfloat-abi=hard -mfpu=fpv4-sp-d16
CFLAGS += --specs=nano.specs --specs=nosys.specs
CFLAGS += -DSTM32L432xx -DDEBUG
CFLAGS += -fno-PIC

CFLAGS += -I$(STM32L4XX_HAL_DIR)/Inc
CFLAGS += -I$(PROJECT_ROOT)
CFLAGS += -I$(CMSIS_DEVICE_L4_DIR)/Include/
CFLAGS += -I$(STM32L4XX_NUCLEO_DIR)/
CFLAGS += -I$(STM32_CUBE_L4_DIR)/Drivers/CMSIS/Include

# Linker Flags
LFLAGS = -Wl,--gc-sections -Wl,-T$(LD_SCRIPT) --specs=rdimon.specs

CXX_OBJS = $(SRC_FILES:.c=.o)
ASM_OBJS = $(ASM_FILES:.s=.o)
ALL_OBJS = $(ASM_OBJS) $(CXX_OBJS)

.PHONY: clean gdb-server_stlink gdb-server_openocd gdb-client

all: $(STAMP_EXTRACTED) $(TARGET).bin

# Compile
$(CXX_OBJS): %.o: %.c
$(ASM_OBJS): %.o: %.s
$(ALL_OBJS):
	echo "[CC] $@"
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

# Link
%.elf: $(ALL_OBJS)
	@echo "[LD] $@"
	@$(CC) $(CFLAGS) $(LFLAGS) $(ALL_OBJS) -o $@

define Download
	curl -L -o $(1) $(2)
endef

$(DOWNLOAD_DIR):
	@mkdir -p $(DOWNLOAD_DIR)
	@touch $@

$(STAMP_DOWNLOADED): $(DOWNLOAD_DIR)
	$(call Download,$(DOWNLOAD_DIR)/$(STM32L4XX_HAL_FILENAME),$(STM32L4XX_HAL_URL))
	$(call Download,$(DOWNLOAD_DIR)/$(CMSIS_DEVICE_L4_FILENAME),$(CMSIS_DEVICE_L4_URL))
	$(call Download,$(DOWNLOAD_DIR)/$(STM32L4XX_NUCLEO_FILENAME),$(STM32L4XX_NUCLEO_URL))
	$(call Download,$(DOWNLOAD_DIR)/$(STM32_CUBE_L4_FILENAME),$(STM32_CUBE_L4_URL))
	@touch $@

$(STAMP_EXTRACTED): $(STAMP_DOWNLOADED)
	@mkdir -p $(STM32L4XX_HAL_DIR)
	@tar xzvf $(DOWNLOAD_DIR)/$(STM32L4XX_HAL_FILENAME) --strip-components=1 -C $(STM32L4XX_HAL_DIR)
	@mkdir -p $(CMSIS_DEVICE_L4_DIR)
	@tar xzvf $(DOWNLOAD_DIR)/$(CMSIS_DEVICE_L4_FILENAME) --strip-components=1 -C $(CMSIS_DEVICE_L4_DIR)
	@mkdir -p $(STM32_CUBE_L4_DIR)
	@tar xzvf $(DOWNLOAD_DIR)/$(STM32_CUBE_L4_FILENAME) --strip-components=1 -C $(STM32_CUBE_L4_DIR)
	@mkdir -p $(STM32L4XX_NUCLEO_DIR)
	@tar xzvf $(DOWNLOAD_DIR)/$(STM32L4XX_NUCLEO_FILENAME) --strip-components=1 -C $(STM32L4XX_NUCLEO_DIR)
	@touch $@

.PHONY: flash
flash: $(TARGET).bin
	st-flash --reset write $< 0x08000000
# Clean
clean:
	@rm -rf $(ALL_OBJS) $(TARGET) $(DOWNLOAD_DIR) $(STM32L4XX_HAL_DIR) $(CMSIS_DEVICE_L4_DIR) .stamp* *.bin *.elf $(STM32L4XX_NUCLEO_DIR) $(STM32_CUBE_L4_DIR) *.o

