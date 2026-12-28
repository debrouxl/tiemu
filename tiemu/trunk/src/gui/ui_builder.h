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

#ifndef __UI_BUILDER_H__
#define __UI_BUILDER_H__

#include <gtk/gtk.h>

/*
	Load a window, dialog box or menu from a file of the builder directory.

	filename: name of the file, without path
	root:     id of the window, dialog box or menu to load
	...:      ids of the other top-level objects it refers to (adjustments,
	          text buffers, images of menu items), terminated by NULL

	Returns NULL if loading failed. The caller owns the returned builder and
	should g_object_unref() it once all the widgets have been looked up: this
	does not destroy the window or menu.
*/
GtkBuilder *ui_builder_new(const char *filename, const char *root, ...) G_GNUC_NULL_TERMINATED;

/* Get a widget from its id, or NULL if there is no such widget. */
GtkWidget *ui_builder_get_widget(GtkBuilder *builder, const char *name);

#endif
