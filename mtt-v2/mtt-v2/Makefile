################################################################################################################
##
##  Makefile for mtt-cpp
##
##  Copyrights by Hans-Juergen Lange <hjl@simulated-universe.de>. All rights reserved.
##
################################################################################################################
PROJ=mtt-cpp

SRC+=\
    mtt_main.cpp

OBJ=$(SRC:.cpp=.o)

CXXFLAGS+=-std=c++20 -fPIC -g $(INCLUDEPATH) 

STATICLIBS+=

DYNLIBS+=\
     -lConfiguration\
     -llibxml2\
     -lUtils

LIBPATH+=\
     -L../config/\
     -L../utils/

INCLUDEPATH+=\
     -I/usr/include/libxml2

all : $(PROJ)

$(PROJ) : $(OBJ) depend
	g++ $(CXXFLAGS) $(LDFLAGS) $(LIBPATH) $(OBJ) -Wl,-Bstatic -Wl,--start-group $(STATICLIBS) -Wl,--end-group -Wl,-Bdynamic -Wl,--start-group $(DYNLIBS) -Wl,--end-group -o $@

depend : $(SRC)
	g++ $(CXXFLAGS) -M $(SRC) > depend

clean:
	rm -f $(PROJ)
	rm -f depend
	rm -f $(OBJ)

install:
	rm -f $(BININSTALLDIR)/$(PROJ)
	cp $(PROJ) $(BININSTALLDIR)

-include depend

