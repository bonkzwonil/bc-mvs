# make           src/ and h/: the GNU release with the patches, as on the tape
# make bc-host   the same sources compiled on this machine, to try things out
# make clean

V     = bc-1.08.2
CSRC  = bc/main.c bc/bc.c bc/scan.c bc/execute.c bc/global.c bc/load.c \
        bc/storage.c bc/util.c bc/warranty.c lib/number.c lib/getopt.c lib/getopt1.c
HSRC  = bc/bc.h bc/bcdefs.h bc/const.h bc/global.h bc/libmath.h bc/proto.h \
        h/getopt.h h/number.h
PATCH = patches/01-80-columns.patch patches/02-ebcdic.patch \
        patches/03-mvs.patch patches/04-notices.patch
NEW   = mvs/mvs.c mvs/config.h mvs/mvsnames.h

# the patches expect: no form feeds, tabs, #line directives or trailing blanks
PLAIN = tr -d '\f' < $(V)/$$f | expand | sed -e '/^\#line /d' -e 's/ *$$//'

all: .stamp

.stamp: upstream/$(V).tar.gz $(PATCH) $(NEW) Makefile
	rm -rf src h $(V)
	mkdir src h
	tar xzf upstream/$(V).tar.gz
	set -e; for f in $(CSRC); do $(PLAIN) > src/$${f##*/}; done
	set -e; for f in $(HSRC); do $(PLAIN) > h/$${f##*/}; done
	rm -rf $(V)
	set -e; for p in $(PATCH); do patch -p1 < $$p; done
	cp mvs/mvs.c src/
	cp mvs/config.h mvs/mvsnames.h h/
	touch .stamp

bc-host: .stamp
	$(CC) -std=gnu89 -w -I h -o bc-host src/*.c

clean:
	rm -rf src h $(V) bc-host .stamp

.PHONY: all clean
