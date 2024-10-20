GBDK_HOME = /usr/local/gbdk

CC = $(GBDK_HOME)/bin/lcc -Wa-l -Wl-m -Wl-j
CFLAGS = -DUSE_SFR_FOR_REG

TARGET = BallBall
SOURCES = src/main.c assets/Player.c assets/Enemy.c

all:
	$(CC) $(CFLAGS) -o $(TARGET).gb $(SOURCES)

clean:
	rm -f *.o *.lst *.map *.noi *~ *.rel *.cdb *.ihx *.lk *.sym *.asm
