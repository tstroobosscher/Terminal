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

STM32_USB_DEVICE_URL=https://github.com/STMicroelectronics/stm32-mw-usb-device/archive/refs/tags/v2.11.5.tar.gz
STM32_USB_DEVICE_DIR=$(PROJECT_ROOT)/stm32-usb-device
STM32_USB_DEVICE_FILENAME=v2.11.5.tar.gz

# Project specific
TARGET = main
#SRC_DIR = $(CWD)
#INC_DIR = $(CWD)

LD_SCRIPT = $(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/STM32CubeIDE/STM32L432KCUX_FLASH.ld

# stm32l443kcux.ld

# Toolchain
CC = arm-none-eabi-gcc
CXX = arm-none-eabi-g++
AS = arm-none-eabi-as
OBJCOPY = arm-none-eabi-objcopy

# Project sources
# SRC_FILES = $(wildcard $(SRC_DIR)*.c) $(wildcard $(SRC_DIR)*/*.c)

APP_SRC_FILES += $(CWD)/system_stm32l4xx.c $(CWD)/usbd_conf.c $(CWD)/usb_desc.c
APP_SRC_CPP_FILES += $(CWD)/main.cpp

SRC_FILES += $(STM32L4XX_NUCLEO_DIR)/stm32l4xx_nucleo_32.c

HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_cortex.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_rcc.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_gpio.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_pwr.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_pwr_ex.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_uart.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_uart_ex.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_dma.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_tim.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_tim_ex.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_pcd.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_pcd_ex.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_ll_usb.c

USBD_SRC_FILES += $(STM32_USB_DEVICE_DIR)/Core/Src/usbd_core.c
USBD_SRC_FILES += $(STM32_USB_DEVICE_DIR)/Core/Src/usbd_ioreq.c
USBD_SRC_FILES += $(STM32_USB_DEVICE_DIR)/Core/Src/usbd_ctlreq.c

USBD_SRC_FILES += $(STM32_USB_DEVICE_DIR)/Class/HID/Src/usbd_hid.c

# SRC_FILES += $(wildcard $(STM32L4XX_HAL_DIR)/Src/Legacy/*.c)

# ASM_FILES = $(wildcard $(SRC_DIR)*.s) $(wildcard $(SRC_DIR)*/*.s)

ASM_FILES += $(CMSIS_DEVICE_L4_DIR)/Source/Templates/gcc/startup_stm32l432xx.s

# Project includes
# INCLUDES   = -I$(INC_DIR)

# Compiler Flags
CPPFLAGS  = -g -O0 -Wall -Wextra -Warray-bounds -Wno-unused-parameter
CPPFLAGS += -mcpu=cortex-m4
CPPFLAGS += -mthumb
CPPFLAGS += -mfloat-abi=hard -mfpu=fpv4-sp-d16
CPPFLAGS += --specs=nano.specs --specs=nosys.specs
CPPFLAGS += -DSTM32L432xx -DDEBUG
CPPFLAGS += -fno-PIC -Wl,-Map=main.map

CPPFLAGS += -I$(STM32L4XX_HAL_DIR)/Inc
CPPFLAGS += -I$(PROJECT_ROOT)
CPPFLAGS += -I$(CMSIS_DEVICE_L4_DIR)/Include/
CPPFLAGS += -I$(STM32L4XX_NUCLEO_DIR)/
CPPFLAGS += -I$(STM32_CUBE_L4_DIR)/Drivers/CMSIS/Include
CPPFLAGS += -I$(STM32_USB_DEVICE_DIR)/Core/Inc
CPPFLAGS += -I$(STM32_USB_DEVICE_DIR)/Class/HID/Inc

# define Application

# endef

# $(eval $(call Application))

# CPPFLAGS += -I$(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/Inc

# UART_EXAMPLE_SRCS = \
# 	$(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/Src/main.c $(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/Src/stm32l4xx_hal_msp.c $(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/Src/stm32l4xx_it.c $(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/Src/system_stm32l4xx.c

# UART_EXAMPLE_ASMS = $(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling/STM32CubeIDE/Example/Startup/startup_stm32l432kcux.s

# Linker Flags
LFLAGS = -Wl,--gc-sections -Wl,-T$(LD_SCRIPT) --specs=rdimon.specs

#CXX_OBJS = $(UART_EXAMPLE_SRCS:.c=.o) $(SRC_FILES:.c=.o)
# $(ASM_FILES:.s=.o)
# ASM_OBJS = $(UART_EXAMPLE_ASMS:.s=.o)

ASM_OBJS = $(ASM_FILES:.s=.o)

CXX_OBJS = $(APP_SRC_CPP_FILES:.cpp=.o) $(HAL_SRC_FILES:.c=.o) $(APP_SRC_FILES:.c=.o) $(USBD_SRC_FILES:.c=.o)

ALL_OBJS = $(ASM_OBJS) $(CXX_OBJS) $(SRC_FILES:.c=.o)

all: $(STAMP_EXTRACTED) $(TARGET).bin

.PRECIOUS: %.o
.PRECIOUS: %.elf
.PRECIOUS: %.c
.PRECIOUS: %.cpp
.PRECIOUS: %.h

%.o: %.c
	@echo "[CC] $@"
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

%.o: %.cpp
	@echo "[CXX] $@"
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

%.o: %.s
	@echo "[AS] $@"
	$(AS) $(CXXFLAGS) -c $< -o $@

$(TARGET).elf: $(ALL_OBJS)
	@echo "[LD] $@"
	$(CC) $(CPPFLAGS) $(LFLAGS) $(ALL_OBJS) -o $@

%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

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
	$(call Download,$(DOWNLOAD_DIR)/$(STM32_USB_DEVICE_FILENAME),$(STM32_USB_DEVICE_URL))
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
	@mkdir -p $(STM32_USB_DEVICE_DIR)
	@tar xzvf $(DOWNLOAD_DIR)/$(STM32_USB_DEVICE_FILENAME) --strip-components=1 -C $(STM32_USB_DEVICE_DIR)
	@touch $@

.PHONY: flash
flash: $(TARGET).bin
	st-flash --connect-under-reset --reset write $< 0x08000000
	usbreset 0483:374b

.PHONY: clean
clean:
	rm -rf $(ALL_OBJS) $(TARGET) *.bin *.elf *.o

.PHONY: distclean
distclean: clean
	@rm -rf $(DOWNLOAD_DIR) $(STM32L4XX_HAL_DIR) $(CMSIS_DEVICE_L4_DIR) .stamp* $(STM32L4XX_NUCLEO_DIR) $(STM32_CUBE_L4_DIR) .stamp* $(STM32_USB_DEVICE_DIR)
