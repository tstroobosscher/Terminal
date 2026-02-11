CWD = $(shell pwd)

PROJECT_ROOT=$(CWD)
DOWNLOAD_DIR=$(PROJECT_ROOT)/dl

STAMP_DOWNLOADED = $(PROJECT_ROOT)/.stamp_downloaded
STAMP_EXTRACTED = $(PROJECT_ROOT)/.stamp_extracted

CC = arm-none-eabi-gcc
CXX = arm-none-eabi-g++
AS = arm-none-eabi-as
LD = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy

define Download
  curl -L -o $(1) $(2)
endef

define Application/Default
  ASM_SRCS:=
  C_SRCS:=
  CPP_SRCS:=
  LD_SCRIPT:=

  LDFLAGS:= -Wl,--gc-sections

  CPPFLAGS:= \
    -g \
    -O0 \
    -Wall \
    -Wextra \
    -Warray-bounds \
    -Wno-unused-parameter \
    -mcpu=cortex-m4 \
    -mthumb \
    -mfloat-abi=hard \
    -mfpu=fpv4-sp-d16 \
    --specs=nano.specs \
    --specs=nosys.specs \
    -DSTM32L432xx \
    -DDEBUG \
    -fno-PIC \
    -Wl,-Map=main.map \
    -I$(STM32L4XX_HAL_DIR)/Inc \
    -I$(CMSIS_DEVICE_L4_DIR)/Include/ \
    -I$(STM32L4XX_NUCLEO_DIR)/ \
    -I$(STM32_CUBE_L4_DIR)/Drivers/CMSIS/Include
endef

# 1: application name
define BuildApplication
  $(eval $(Application/Default))
  $(eval $(Application/$(1)))

  $(1)/C_OBJS:=$$(C_SRCS:.c=.o)
  $(1)/CPP_OBJS:=$$(CPP_SRCS:.cpp=.o)
  $(1)/ASM_OBJS:=$$(ASM_SRCS:.s=.o)

  $(1).elf: CPPFLAGS:=$(CPPFLAGS)
  $(1).elf: CFLAGS:=$(CFLAGS)
  $(1).elf: LDFLAGS:=$(LDFLAGS)

  $(1).elf: $$($(1)/C_OBJS) $$($(1)/CPP_OBJS) $$($(1)/ASM_OBJS)
	@echo -e '\033[0;32m[LD]: $$<\033[0m'
	$$(CC) $$(CPPFLAGS) $$(LDFLAGS) -Wl,-T$$(LD_SCRIPT) $$(LDFLAGS) $$^ -o $$@

  .PHONY: $(1)/compile
  $(1)/compile: $(1).elf

  .PHONY: $(1)/flash
  $(1)/flash: $(1).bin
	st-flash --connect-under-reset --reset write $$< 0x08000000
	usbreset 0483:374b
endef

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

STM32L4XX_NUCLEO_SRC_FILES = $(STM32L4XX_NUCLEO_DIR)/stm32l4xx_nucleo_32.c

HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_cortex.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_rcc.c
HAL_SRC_FILES += $(STM32L4XX_HAL_DIR)/Src/stm32l4xx_hal_rcc_ex.c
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

all: $(STAMP_EXTRACTED)

%.o: %.c
	@echo -e '\033[0;32m[CC]: $<\033[0m'
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

%.o: %.cpp
	@echo -e '\033[0;32m[CXX]: $<\033[0m'
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

%.o: %.s
	@echo -e '\033[0;32m[AS]: $<\033[0m'
	$(CC) $(CPPFLAGS) -c $< -o $@

%.bin: %.elf
	@echo -e '\033[0;32m[OBJCOPY]: $<\033[0m'
	$(OBJCOPY) -O binary $< $@

.PRECIOUS: %.o
.PRECIOUS: %.elf
.PRECIOUS: %.c
.PRECIOUS: %.cpp
.PRECIOUS: %.h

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

define Application/uart
  APP_DIR=$(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Examples/UART/UART_TwoBoards_ComPolling
  SRC_DIR=$$(APP_DIR)/Src
  INC_DIR=$$(APP_DIR)/Inc

  C_SRCS=$(addprefix $$(SRC_DIR)/,\
    main.c \
    stm32l4xx_hal_msp.c \
    system_stm32l4xx.c \
    stm32l4xx_it.c \
  )

  C_SRCS+=$(HAL_SRC_FILES)
  C_SRCS+=$(STM32L4XX_NUCLEO_SRC_FILES)

  ASM_SRCS=$$(APP_DIR)/STM32CubeIDE/Example/Startup/startup_stm32l432kcux.s

  LD_SCRIPT=$$(APP_DIR)/STM32CubeIDE/STM32L432KCUX_FLASH.ld

  CPPFLAGS+=-I$$(INC_DIR)
endef

define Application/usb-hid
  APP_DIR=$(STM32_CUBE_L4_DIR)/Projects/NUCLEO-L432KC/Applications/USB_Device/HID_Standalone
  SRC_DIR=$$(APP_DIR)/Src
  INC_DIR=$$(APP_DIR)/Inc

  C_SRCS=$(addprefix $$(SRC_DIR)/,\
    main.c \
    usbd_conf.c \
    usbd_desc.c \
    system_stm32l4xx.c \
    stm32l4xx_it.c \
  )

  C_SRCS+=$(STM32L4XX_NUCLEO_SRC_FILES)
  C_SRCS+=$(USBD_SRC_FILES)
  C_SRCS+=$(HAL_SRC_FILES)

  ASM_SRCS=$$(APP_DIR)/STM32CubeIDE/Application/Startup/startup_stm32l432kcux.s

  C_SRCS+=$(addprefix $$(APP_DIR)/STM32CubeIDE/Application/User/,\
    sysmem.c \
    syscalls.c \
  )

  LD_SCRIPT=$$(APP_DIR)/STM32CubeIDE/STM32L432KCUX_FLASH.ld

  CPPFLAGS+=-I$$(INC_DIR)
  CPPFLAGS+=-I$(STM32_USB_DEVICE_DIR)/Core/Inc
  CPPFLAGS+=-I$(STM32_USB_DEVICE_DIR)/Class/HID/Inc
endef

$(eval $(call BuildApplication,uart))
$(eval $(call BuildApplication,usb-hid))

.PHONY: clean
clean:
	rm -rf $(ALL_OBJS) $(TARGET) *.bin *.elf *.o
	find . -name '*.o' -type f -delete

.PHONY: distclean
distclean: clean
	@rm -rf $(DOWNLOAD_DIR) $(STM32L4XX_HAL_DIR) $(CMSIS_DEVICE_L4_DIR) .stamp* $(STM32L4XX_NUCLEO_DIR) $(STM32_CUBE_L4_DIR) .stamp* $(STM32_USB_DEVICE_DIR)
