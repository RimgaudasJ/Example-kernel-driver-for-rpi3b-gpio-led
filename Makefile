KERNELDIR ?= /home/studentas/Downloads/buildroot-rpi3/output/build/linux-v7.1

# Define the object file
obj-m += main.o

all:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) clean