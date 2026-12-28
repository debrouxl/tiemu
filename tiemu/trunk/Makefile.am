## Process this file with automake to produce Makefile.in

ACLOCAL_AMFLAGS=-I m4

# subdirectories to scan
SUBDIRS = build builder help misc pedrom pixmaps po skins src

if USE_GROFF
SUBDIRS += man
endif

dist_doc_DATA = COPYING AUTHORS LICENSES

# displayed by the program
dist_pkgdata_DATA = COPYING RELEASE

EXTRA_DIST = BUGS README.* TODO docs desktop sdk po/copy.bat po/TRANSLATORS install.bat

# icon of the entry in the applications menu
icondir = $(datadir)/icons/hicolor/48x48/apps

# install hook to install prebuilt Manpage.txt if groff is not available, and the menu entry
install-data-local:
if !USE_GROFF
	$(mkinstalldirs) $(DESTDIR)$(pkgdatadir) 
	$(INSTALL_DATA) $(srcdir)/man/Manpage.txt $(DESTDIR)$(pkgdatadir)/Manpage.txt
endif
	$(mkinstalldirs) $(DESTDIR)$(datadir)/applications $(DESTDIR)$(icondir)
	$(INSTALL_DATA) $(srcdir)/desktop/tiemu.desktop $(DESTDIR)$(datadir)/applications/tiemu.desktop
	$(INSTALL_DATA) $(srcdir)/pixmaps/icon.xpm $(DESTDIR)$(icondir)/tiemu.xpm

uninstall-local:
	rm -f $(DESTDIR)$(datadir)/applications/tiemu.desktop $(DESTDIR)$(icondir)/tiemu.xpm

# custom targets
install-without-tcl-tk:
if NO_GDB
	$(MAKE) install DESTDIR="$(DESTDIR)"
else
if USE_GROFF
	$(MAKE) install SUBDIRS="build builder help misc pedrom pixmaps skins man" DESTDIR="$(DESTDIR)"
else
	$(MAKE) install SUBDIRS="build builder help misc pedrom pixmaps skins" DESTDIR="$(DESTDIR)"
endif
	cd src && $(MAKE) install-without-tcl-tk DESTDIR="$(DESTDIR)"
endif

install-without-tcl-tk-itcl:
if NO_GDB
	$(MAKE) install DESTDIR="$(DESTDIR)"
else
if USE_GROFF
	$(MAKE) install SUBDIRS="build builder help misc pedrom pixmaps skins man" DESTDIR="$(DESTDIR)"
else
	$(MAKE) install SUBDIRS="build builder help misc pedrom pixmaps skins" DESTDIR="$(DESTDIR)"
endif
	cd src && $(MAKE) install-without-tcl-tk-itcl DESTDIR="$(DESTDIR)"
endif

regsvr:
	cd src && $(MAKE) regsvr DESTDIR="$(DESTDIR)"
