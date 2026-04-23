#
# Makefile for UNIX - unmar

# Linux using GCC
# 2024.08.19: -march=native isn't recognized on some platforms such as RISCV64.
# Thus we removed it. Clang ARM users can add -march=armv8-a+crypto to enable
# ARM NEON crypto.
CXX=c++
CXXFLAGS=-O2 -std=c++11 -Wno-logical-op-parentheses -Wno-switch -Wno-dangling-else
LIBFLAGS=-fPIC
DEFINES=-D_FILE_OFFSET_BITS=64 -D_LARGEFILE_SOURCE -DMAR_SMP
STRIP=strip
AR=ar
LDFLAGS=-pthread
DESTDIR=/usr

##########################

COMPILE=$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEFINES)
LINK=$(CXX)

WHAT=UNMAR

UNMAR_OBJ=filestr.o recvol.o rs.o scantree.o qopen.o
LIB_OBJ=filestr.o scantree.o dll.o qopen.o

OBJECTS=mar.o strlist.o strfn.o pathfn.o smallfn.o global.o file.o filefn.o filcreat.o \
	archive.o arcread.o unicode.o system.o crypt.o crc.o rawread.o encname.o \
	resource.o match.o timefn.o rdwrfn.o consio.o options.o errhnd.o marvm.o secpassword.o \
	rijndael.o getbits.o sha1.o sha256.o blake2s.o hash.o extinfo.o extract.o volume.o \
	list.o find.o unpack.o headers.o threadpool.o rs16.o cmddata.o ui.o largepage.o

.cpp.o:
	$(COMPILE) -D$(WHAT) -c $<

all:	unmar

install:	install-unmar

uninstall:	uninstall-unmar

clean:
	@rm -f *.bak *~
	@rm -f $(OBJECTS) $(UNMAR_OBJ) $(LIB_OBJ)
	@rm -f unmar libunmar.*

# We removed 'clean' from dependencies, because it prevented parallel
# 'make -Jn' builds.

unmar:	$(OBJECTS) $(UNMAR_OBJ)
	@rm -f unmar
	$(LINK) -o unmar $(LDFLAGS) $(OBJECTS) $(UNMAR_OBJ) $(LIBS)	
	$(STRIP) unmar

sfx:	WHAT=SFX_MODULE
sfx:	$(OBJECTS)
	@rm -f default.sfx
	$(LINK) -o default.sfx $(LDFLAGS) $(OBJECTS)
	$(STRIP) default.sfx

lib:	WHAT=MARDLL
lib:	CXXFLAGS+=$(LIBFLAGS)
lib:	$(OBJECTS) $(LIB_OBJ)
	@rm -f libunmar.*
	$(LINK) -shared -o libunmar.so $(LDFLAGS) $(OBJECTS) $(LIB_OBJ)
	$(AR) rcs libunmar.a $(OBJECTS) $(LIB_OBJ)

install-unmar:
			install -D unmar $(DESTDIR)/bin/unmar

uninstall-unmar:
			rm -f $(DESTDIR)/bin/unmar

install-lib:
		install libunmar.so $(DESTDIR)/lib
		install libunmar.a $(DESTDIR)/lib

uninstall-lib:
		rm -f $(DESTDIR)/lib/libunmar.so
