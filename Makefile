PROJECT_ROOT = $(shell pwd)

DOWNLOAD_DIR=$(PROJECT_ROOT)/dl

LIBEVENT_BASE_URL=https://github.com/libevent/libevent/releases/download
LIBEVENT_VERSION=2.1.12
LIBEVENT_RELEASE=release-$(LIBEVENT_VERSION)-stable
LIBEVENT_FILENAME=libevent-$(LIBEVENT_VERSION)-stable.tar.gz
LIBEVENT_URL=$(LIBEVENT_BASE_URL)/$(LIBEVENT_RELEASE)/$(LIBEVENT_FILENAME)
LIBEVENT_DIR=$(PROJECT_ROOT)/libevent
LIBEVENT_ARCHIVE=$(LIBEVENT_DIR)/libevent.a

STAMP_DOWNLOADED = $(PROJECT_ROOT)/.stamp_downloaded
STAMP_EXTRACTED = $(PROJECT_ROOT)/.stamp_extracted

SRCS=main.cpp

.PHONY: all
all: $(LIBEVENT_ARCHIVE)
	@echo 'Hello World'
	$(CXX) -std=c++20 -I$(PROJECT_ROOT)/libs/include -L$(PROJECT_ROOT)/libs/lib -levent $(SRCS) $(PROJECT_ROOT)/libs/lib/libevent.a -o app

define Download
	@curl -vL -o $(1) $(2)
endef

$(DOWNLOAD_DIR):
	@mkdir -p $(DOWNLOAD_DIR)
	@touch $@

$(STAMP_DOWNLOADED): $(DOWNLOAD_DIR)
	$(call Download,$(DOWNLOAD_DIR)/$(LIBEVENT_FILENAME),$(LIBEVENT_URL))
	@touch $@

$(STAMP_EXTRACTED): $(STAMP_DOWNLOADED)
	@mkdir -p $(LIBEVENT_DIR)
	@tar xzvf $(DOWNLOAD_DIR)/$(LIBEVENT_FILENAME) --strip-components=1 -C $(LIBEVENT_DIR)
	@touch $@

$(LIBEVENT_ARCHIVE): $(STAMP_EXTRACTED)
	@mkdir -p $(PROJECT_ROOT)/libs
	@cd $(LIBEVENT_DIR) && ./configure --prefix=$(PROJECT_ROOT)/libs --disable-samples --disable-openssl --disable-libevent-regress --disable-thread-support && make && make install
	@touch $@

clean:
	@rm -rf $(DOWNLOAD_DIR) $(STAMP_DOWNLOADED) $(PROJECT_ROOT)/libevent $(PROJECT_ROOT)/libs
