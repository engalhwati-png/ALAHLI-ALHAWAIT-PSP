TARGET = ALAHWAIAT
OBJS = src/main.o

CFLAGS = -O2 -G0 -Wall
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lm

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = AL AHLI ALHAWAIT
PSP_EBOOT_TITLE_ID = AHAW00001

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
