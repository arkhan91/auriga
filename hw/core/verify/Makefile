.PHONY: all uvm compliance clean

all: uvm

uvm:
	$(MAKE) -C uvm test

compliance:
	$(MAKE) -C compliance generate
	$(MAKE) -C uvm build
	$(MAKE) -C compliance run

clean:
	$(MAKE) -C uvm clean
