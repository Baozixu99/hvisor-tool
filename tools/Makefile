# The management tool never links either benchmark or the optional demos.
hvisor_objects := event_monitor.o hvisor.o log.o safe_cjson.o virtio.o \
                  virtio_blk.o virtio_console.o virtio_net.o cJSON.o
programs := hvisor
ifeq ($(ARCH),arm64)
programs += artivm_test rtism_test
endif
ifeq ($(IVC),y)
programs += ivc_demo
endif
ifeq ($(RPMSG),y)
programs += rpmsg_demo
endif
ROOT ?= /

CFLAGS := -Wall -Wextra -DLOG_USE_COLOR -DHLOG=$(LOG) --sysroot=$(ROOT)
include_dirs := -I../include -I./include -I../cJSON -lpthread -static
LIBS := -L$(ROOT)/usr/lib/aarch64-linux-gnu -L$(ROOT)/lib
ifeq ($(VIRTIO_GPU), y)
	hvisor_objects += $(patsubst %.c,%.o,$(wildcard virtio_gpu/*.c))
	CFLAGS += -DENABLE_VIRTIO_GPU
endif

ifeq ($(DEBUG), y)
	CFLAGS += -g -O0
else 
	CFLAGS += -O2
endif

ifeq ($(ARCH), arm64)
	CC := aarch64-linux-gnu-gcc
	READELF := aarch64-linux-gnu-readelf
	OBJDUMP := aarch64-linux-gnu-objdump
	ifeq ($(VIRTIO_GPU), y)
		include_dirs += -I/usr/aarch64-linux-gnu/include -I/usr/aarch64-linux-gnu/include/libdrm -L/usr/aarch64-linux-gnu/lib -ldrm 
	endif
else ifeq ($(ARCH), riscv)
	CC := riscv64-linux-gnu-gcc
	READELF := riscv64-linux-gnu-readelf
	OBJDUMP := riscv64-linux-gnu-objdump
else ifeq ($(ARCH), loongarch)
	CC := loongarch64-unknown-linux-gnu-gcc
	READELF := loongarch64-unknown-linux-gnu-readelf
	OBJDUMP := loongarch64-unknown-linux-gnu-objdump
	CFLAGS += -DLOONGARCH64 -static
	ifeq ($(VIRTIO_GPU), y)
		include_dirs += -I/opt/libdrm-install/include -L/opt/libdrm-install/lib -I/opt/libdrm-install/include/libdrm -ldrm
	endif
else
	CC := gcc
endif

.PHONY: all clean

all: $(programs)

# Keep cJSON build products outside the submodule. Generate dependencies
# together with the object so a header rename cannot break make clean.
cJSON.o: ../cJSON/cJSON.c Makefile
	$(CC) $(CFLAGS) $(include_dirs) $(LIBS) -MMD -MP -MF $@.d -c -o $@ $<

%.o: %.c Makefile
	$(CC) $(CFLAGS) $(include_dirs) $(LIBS) -MMD -MP -MF $@.d -c -o $@ $<

-include $(wildcard *.o.d virtio_gpu/*.o.d)

hvisor: $(hvisor_objects)
ivc_demo: ivc_demo.o
rpmsg_demo: rpmsg_demo.o
artivm_test: artivm_driver.o
rtism_test: rtism_driver.o rtism_lpa.o

hvisor ivc_demo rpmsg_demo artivm_test rtism_test:
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS) $(if $(filter %_test,$@),-lm)

clean:
	rm -f hvisor ivc_demo rpmsg_demo artivm_test rtism_test *.o *.d *.d.* virtio_gpu/*.o virtio_gpu/*.d virtio_gpu/*.d.*
