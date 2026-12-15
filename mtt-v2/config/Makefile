################################################################################################################
##
##  Makefile for Configuration.so
##
##  Copyrights by Hans-Juergen Lange <hjl@simulated-universe.de>. All rights reserved.
##
################################################################################################################
PROJ=Configuration

SRC+=\
    MttXmlNode.cpp\
    MttXmlDoc.cpp\
    Configuration.cpp

OBJ=$(SRC:.cpp=.o)

CXXFLAGS+=-std=c++20 -fPIC -g $(INCLUDEPATH) 


STATICLIBS+=

DYNLIBS+=\
     -lxml2\
     -lutils

LIBPATH+=\
     -L../utils/

INCLUDEPATH+=\
     -I/usr/include/libxml2

VERSION:=$(shell if [ ! -e VERSION ] ; then echo "1" > VERSION; fi; cat VERSION;)
OLDREVISION:=$(shell if [ ! -e REVISION ] ; then echo "1" > REVISION; fi; cat REVISION;)
##
## No repository so we handle revisions by hand.
REVISIONNR:=$(OLDREVISION)
ifneq ($(OLDREVISION), $(REVISIONNR))
    BUILDNR:=$(shell echo "1" > BUILD;echo $(REVISIONNR) > REVISION;if [ -e lib$(PROJ).so ] ; then touch lib$(PROJ).so; fi;cat BUILD)
else
    BUILDNR:=$(shell if [ ! -e BUILD ] ; then echo "1" > BUILD; fi; cat BUILD;)
endif

NEWBUILDNR:=$(shell echo $$(( $(BUILDNR) +1 )))

all : lib$(PROJ).so lib$(PROJ).a BUILD

lib$(PROJ).so : $(OBJ)
	g++ -shared $(CXXFLAGS) $(LDFLAGS) $(LIBPATH) $(OBJ) -Wl,-Bstatic -Wl,--start-group $(STATICLIBS) -Wl,--end-group -Wl,-Bdynamic -Wl,--start-group $(DYNLIBS) -Wl,--end-group -o $@

lib$(PROJ).a : $(OBJ)
	ar cr $@ $(OBJ)

BUILD : lib$(PROJ).so
	cp lib$(PROJ).so lib$(PROJ).so.$(VERSION).$(REVISIONNR).$(NEWBUILDNR)
	$(shell echo $(NEWBUILDNR) > BUILD)

	BUILDNR=$(shell cat BUILD)

depend : $(SRC)
	g++ $(CXXFLAGS) -M $(SRC) > depend

clean:
	rm -f lib$(PROJ).a
	rm -f lib$(PROJ).so*
	rm -f depend
	rm -f $(OBJ)

install:
	rm -f $(LIBINSTALLDIR)/lib$(PROJ).*
	cp lib$(PROJ).a $(LIBINSTALLDIR)
	cp lib$(PROJ).so.$(VERSION).$(REVISIONNR).$(BUILDNR) $(LIBINSTALLDIR)
	ln -s $(LIBINSTALLDIR)/lib$(PROJ).so.$(VERSION).$(REVISIONNR).$(BUILDNR) $(LIBINSTALLDIR)/lib$(PROJ).so

-include depend

