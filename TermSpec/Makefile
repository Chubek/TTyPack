CXX = c++
CXXFLAGS = -O1 -g0 -Wall -Wextra -std=c++20
CPPFLAGS = -I../include
TOOLS = tsc tsdump tsinfo tsimport tsexport tsprobe tsput tstrace tslint tsdiff tsvm
PREFIX = /usr/local
all: termspec standard.tdb $(TOOLS)
runtime.o main.o: runtime.hpp profile.hpp termspec.h
test.o: termspec.h
libtermspec.a: runtime.o
	ar rcs $@ runtime.o
termspec: main.o libtermspec.a
	$(CXX) $(LDFLAGS) -o $@ main.o libtermspec.a
standard.tdb: standard.tdl termspec
	./termspec compile standard.tdl $@
$(TOOLS): termspec
	ln -sf termspec $@
check: all test.o
	$(CXX) $(LDFLAGS) -o test-api test.o libtermspec.a
	./test-api
	python3 test.py
install: all
	mkdir -p $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(PREFIX)/include $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/share/termspec
	cp termspec $(DESTDIR)$(PREFIX)/bin/
	cp termspec.h $(DESTDIR)$(PREFIX)/include/
	cp libtermspec.a $(DESTDIR)$(PREFIX)/lib/
	cp standard.tdb $(DESTDIR)$(PREFIX)/share/termspec/
clean:
	rm -f *.o *.a termspec test-api standard.tdb $(TOOLS)
.PHONY: all clean check install
