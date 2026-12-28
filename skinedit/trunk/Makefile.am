## Process this file with automake to produce Makefile.in

ACLOCAL_AMFLAGS=-I m4

# subdirectories to scan
SUBDIRS = build man pixmaps po src

if USE_GROFF
SUBDIRS += man
endif

EXTRA_DIST = \
	glade/*.glade	\
	glade/*.gladep	\
	glade/*.str	\
	desktop		\
	docs

# icon of the entry in the applications menu
icondir = $(datadir)/icons/hicolor/48x48/apps

# entry in the applications menu
install-data-local:
	$(mkinstalldirs) $(DESTDIR)$(datadir)/applications $(DESTDIR)$(icondir)
	$(INSTALL_DATA) $(srcdir)/desktop/tiemu-skinedit.desktop $(DESTDIR)$(datadir)/applications/tiemu-skinedit.desktop
	$(INSTALL_DATA) $(srcdir)/pixmaps/icon.xpm $(DESTDIR)$(icondir)/tiemu-skinedit.xpm

uninstall-local:
	rm -f $(DESTDIR)$(datadir)/applications/tiemu-skinedit.desktop $(DESTDIR)$(icondir)/tiemu-skinedit.xpm
