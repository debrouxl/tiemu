man_MANS = tiemu.1
# displayed by the program
pkgdata_DATA = Manpage.txt

EXTRA_DIST = $(man_MANS) cleaner.c Manpage.txt

all: dist_win

view: $(man_MANS)
	groff -Tascii -man $(man_MANS) | less

dist_win: $(man_MANS)
	groff -Tascii -P-cbou -man $(man_MANS) > Manpage
	C_INCLUDE_PATH="" LIBRARY_PATH="" $(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) cleaner.c -o cleaner
	./cleaner Manpage
	rm Manpage cleaner
