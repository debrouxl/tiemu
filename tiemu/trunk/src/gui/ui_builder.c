/* Hey EMACS -*- linux-c -*- */

/*  TiEmu - Tiemu Is an EMUlator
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

/*
	Loading of the user interface files (GtkBuilder).
*/

#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdarg.h>

#include <gtk/gtk.h>

#include "paths.h"
#include "ui_builder.h"

GtkBuilder *ui_builder_new(const char *filename, const char *root, ...)
{
	GtkBuilder *builder;
	GPtrArray *ids;
	GError *error = NULL;
	const char *id;
	GtkWidget *widget;
	va_list ap;

	ids = g_ptr_array_new();
	va_start(ap, root);
	for(id = root; id != NULL; id = va_arg(ap, const char *))
		g_ptr_array_add(ids, (gpointer)id);
	va_end(ap);
	g_ptr_array_add(ids, NULL);

	builder = gtk_builder_new();
	gtk_builder_set_translation_domain(builder, PACKAGE);

	if(!gtk_builder_add_objects_from_file(builder, tilp_paths_build_builder(filename),
	                                      (gchar **)ids->pdata, &error))
	{
		g_warning("%s: %s", filename, error->message);
		g_error_free(error);
		g_object_unref(builder);
		builder = NULL;
	}
	else if((widget = ui_builder_get_widget(builder, root)) == NULL)
	{
		g_warning("%s: no '%s' in this file", filename, root);
		g_object_unref(builder);
		builder = NULL;
	}
	else if(!GTK_IS_WINDOW(widget))
		g_object_ref(widget);	// a menu: GTK+ holds a reference on windows only

	g_ptr_array_free(ids, TRUE);

	return builder;
}

GtkWidget *ui_builder_get_widget(GtkBuilder *builder, const char *name)
{
	return (GtkWidget *)gtk_builder_get_object(builder, name);
}
