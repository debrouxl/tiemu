/* Hey EMACS -*- linux-c -*- */
/* $Id: calc.c 2279 2006-11-22 19:47:12Z kevinkofler $ */

/*  TiEmu - Tiemu Is an EMUlator
 *
 *  Copyright (c) 2006, Romain Liévin
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street - Fifth Floor, Boston, MA 02110-1301, USA.
 */

#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif				/*  */

#include <gtk/gtk.h>
#include <gdk-pixbuf/gdk-pixbuf.h>
#include <string.h>

#include "support.h"
#include "tilibs.h"
#include "ti68k_int.h"
#include "struct.h"
#include "calc.h"
#include "engine.h"
#include "fs_misc.h"
#include "romversion.h"

void dnd_init(void)
{
	static const GtkTargetEntry targets[] = {
		{ (char *)"text/uri-list", 0, 0 }
	};

	gtk_drag_dest_set (main_wnd, GTK_DEST_DEFAULT_MOTION, 
			   targets, G_N_ELEMENTS(targets), GDK_ACTION_COPY);
}

GLADE_CB gboolean
on_calc_wnd_drag_drop              (GtkWidget       *widget,
                                        GdkDragContext  *context,
                                        gint             x,
                                        gint             y,
                                        guint            giventime,
                                        gpointer         user_data)
{
	GdkAtom target = gtk_drag_dest_find_target (widget, context, NULL);

	if (target != GDK_NONE)
    {
      gtk_drag_get_data (widget, context, target, giventime);
      return TRUE;
    }

	return FALSE;
}

extern int import_romversion(const char *filename);

// Load the dropped file(s). This is done after the end of the drop, because
// a new skin destroys the window which has received the files.
static gboolean dnd_load_files(gpointer data)
{
	gchar **filenames = (gchar **)data;
	gchar *fn = filenames[0];
	guint length = g_strv_length(filenames);

	if((length == 1) && !strcmp(tifiles_fext_get(fn), "skn"))
	{
		// Load new skin (fs_misc.c)
		g_free(options.skin_file);
		options.skin_file = g_strdup(fn);

		hid_change_skin(options.skin_file);
	}
	else if(length == 1 && (!strcmp(tifiles_fext_get(fn), "rom") || 
			ti68k_is_a_rom_file(fn) || ti68k_is_a_tib_file(fn)))
	{
		// Add rom to wizard
		if(!engine_is_stopped()) engine_stop();
		import_romversion(fn);
		display_romversion_dbox(FALSE);
		engine_start();
	}
	else if((length == 1) && !strcmp(tifiles_fext_get(fn), "sav"))
	{
		// Load save state
		engine_stop();
		fs_load_state(fn);
		engine_start();
	}
	else if(tifiles_file_is_ti(fn) && 
			(tifiles_calc_is_ti9x(tifiles_file_get_model(fn)) ||
				tifiles_file_is_tigroup(fn))) 
	{
		// Send one or more file (fs_misc.c)
		if(!engine_is_stopped())
		{
			engine_stop();
			fs_send_files(filenames);
			engine_start();
		}
	}

	g_strfreev(filenames);
	return FALSE;
}

GLADE_CB void
on_calc_wnd_drag_data_received     (GtkWidget       *widget,
                                        GdkDragContext  *context,
                                        gint             x,
                                        gint             y,
                                        GtkSelectionData *data,
                                        guint            info,
                                        guint            giventime,
                                        gpointer         user_data)
{
	gchar **uris = gtk_selection_data_get_uris(data);
	gchar **filenames;
	guint i, n = 0;

	// convert URIs to filenames
	filenames = g_new0(gchar *, uris ? g_strv_length(uris) + 1 : 1);
	for(i = 0; uris && uris[i]; i++)
	{
		GError *error = NULL;
		gchar *fn = g_filename_from_uri(uris[i], NULL, &error);

		if(fn == NULL)
		{
			fprintf(stderr, "DnD error: %s\n", error->message);
			g_error_free(error);
			break;
		}

		filenames[n++] = fn;
	}

	// all the files are needed
	if(n > 0 && uris[i] == NULL)
	{
		gtk_drag_finish (context, TRUE, FALSE, giventime);
		g_idle_add(dnd_load_files, filenames);
	}
	else
	{
		gtk_drag_finish (context, FALSE, FALSE, giventime);
		g_strfreev(filenames);
	}

	g_strfreev(uris);
}
