sources ?= $(wildcard *.c) ../cJSON/cJSON.c
objects ?= $(sources:.c=.o)
ivc_demo_object ?= ivc_demo.o
rpmsg_demo_object ?= rpmsg_demo.o
hyperamp_backend_object ?= hyperamp_backend_proxy_sim.o
artivm_test_object ?= artivm_driver.o
rtism_test_object ?= rtism_driver.o rtism_lpa.o
hvisor_objects ?= $(filter-out $(ivc_demo_object) $(rpmsg_demo_object) $(hyperamp_backend_object) $(artivm_test_object) $(rtism_test_object), $(objects))
ROOT ?= /

CFLAGS := -Wall -Wextra -DLOG_USE_COLOR -DHLOG=$(LOG) --sysroot=$(ROOT)
include_dirs := -I../include -I./include -I../cJSON -lpthread -static
LIBS := -L$(ROOT)/usr/lib/aarch64-linux-gnu -L$(ROOT)/lib
ifeq ($(VIRTIO_GPU), y)
	sources += $(wildcard ./virtio_gpu/*.c)
	CFLAGS += -DENABLE_VIRTIO_GPU
endif

ifeq ($(SHM), y)
	sources += $(wildcard ./shm/*.c)
	CFLAGS += -DENABLE_SHM
endif

include $(sources:.c=.d)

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

all: hvisor ivc_demo rpmsg_demo hyperamp_linux hyperamp_backend artivm_test rtism_test

%.d: %.c
	@set -e; rm -f $@; \
	$(CC) -MM $(include_dirs) $< > $@.$$$$; \
	sed 's,\($*\)\.o[ :]*,\1.o $@ : ,g' < $@.$$$$ > $@; \
	rm -f $@.$$$$

$(objects): %.o: %.c
	$(CC) $(CFLAGS) $(include_dirs) $(LIBS) -c -o $@ $<

hvisor: $(hvisor_objects)
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS)

ivc_demo: $(ivc_demo_object)
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS)

rpmsg_demo: $(rpmsg_demo_object)
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS)

hyperamp_linux: shm/hyperamp_linux_shm.c
	$(CC) -o $@ $< $(CFLAGS) $(include_dirs) $(LIBS) -DHYPERAMP_TEST_MAIN

hyperamp_backend: hyperamp_backend_proxy_sim.c shm/hyperamp_linux_shm.c
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS)

artivm_test: $(artivm_test_object)
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS) -lm

rtism_test: $(rtism_test_object)
	$(CC) -o $@ $^ $(CFLAGS) $(include_dirs) $(LIBS) -lm

clean:
	rm -f hvisor ivc_demo rpmsg_demo hyperamp_linux hyperamp_backend artivm_test rtism_test *.o *.d *.d.* virtio_gpu/*.o virtio_gpu/*.d virtio_gpu/*.d.* shm/*.o shm/*.d shm/*.d.*
