ifneq ($(KERNELRELEASE),)

obj-m := Hello_my_version.o
ccflags-y += -g

else

KDIR ?= $(HOME)/Desktop/AK_Proc/lab3/repos/linux-stable
PWD  := $(shell pwd)

ARCH ?= arm
CROSS_COMPILE ?= arm-linux-gnueabihf-

default:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules
	cp Hello_my_version.ko Hello_my_version.ko.unstripped
	$(CROSS_COMPILE)strip -g Hello_my_version.ko

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) clean

%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) $@

endif

