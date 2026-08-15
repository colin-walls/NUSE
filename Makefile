.PHONY: atmega328p qemu-atmega328p clean-atmega328p

atmega328p:
	$(MAKE) -C examples/atmega328p-qemu

qemu-atmega328p:
	$(MAKE) -C examples/atmega328p-qemu run

clean-atmega328p:
	$(MAKE) -C examples/atmega328p-qemu clean
