#ifndef TRG_GTK4_COMPAT_H
#define TRG_GTK4_COMPAT_H

#include <gtk/gtk.h>

typedef struct _GtkHBox GtkHBox;
typedef struct _GtkVBox GtkVBox;
typedef struct _GtkHBoxClass GtkHBoxClass;
typedef struct _GtkMenuBar GtkMenuBar;
typedef struct _GtkMenuBarClass GtkMenuBarClass;
typedef struct _GtkToolbar GtkToolbar;
typedef struct _GtkToolbarClass GtkToolbarClass;
typedef struct _GtkMenu GtkMenu;
typedef struct _GtkMenuShell GtkMenuShell;
typedef struct _GtkMenuItem GtkMenuItem;
typedef struct _GtkCheckMenuItem GtkCheckMenuItem;
typedef struct _GtkAccelGroup GtkAccelGroup;
typedef struct _GtkClipboard GtkClipboard;

typedef struct {
    int type;
    int button;
    guint state;
    double x;
    double y;
} GdkEventButton;

typedef struct {
    const char *target;
    guint flags;
    guint info;
} GtkTargetEntry;

#define GTK_TYPE_MENU_BAR GTK_TYPE_BOX
#define GTK_TYPE_TOOLBAR GTK_TYPE_BOX
#define GTK_TYPE_HBOX GTK_TYPE_BOX
#define GTK_MENU_BAR(widget) ((GtkMenuBar *)(widget))
#define GTK_MENU_BAR_CLASS(widget) ((GtkMenuBarClass *)(widget))
#define GTK_TOOLBAR(widget) ((GtkToolbar *)(widget))
#define GTK_TOOLBAR_CLASS(widget) ((GtkToolbarClass *)(widget))
#define GTK_MENU(widget) ((GtkMenu *)(widget))
#define GTK_MENU_SHELL(widget) ((GtkMenuShell *)(widget))
#define GTK_MENU_ITEM(widget) ((GtkMenuItem *)(widget))
#define GTK_CHECK_MENU_ITEM(widget) ((GtkCheckMenuItem *)(widget))
#define GTK_BIN(widget) ((GtkWidget *)(widget))
#define GTK_CONTAINER(widget) ((GtkWidget *)(widget))

#define GTK_ACCEL_VISIBLE 1
#define GDK_SHIFT_MASK 1
#define GDK_CONTROL_MASK 4
#define GDK_MOD1_MASK GDK_ALT_MASK
#define GDK_SELECTION_CLIPBOARD 1
#define GTK_ICON_SIZE_MENU 16
#define GTK_ICON_SIZE_SMALL_TOOLBAR 24
#define GTK_ICON_SIZE_LARGE_TOOLBAR 32
#define GTK_ICON_SIZE_BUTTON 16
#define GTK_ICON_SIZE_DND 48
#define GTK_ICON_SIZE_DIALOG 48

static inline void trg_gtk4_container_add(GtkWidget *container, GtkWidget *child)
{
    if (GTK_IS_BOX(container))
        gtk_box_append(GTK_BOX(container), child);
    else if (GTK_IS_GRID(container))
        gtk_grid_attach(GTK_GRID(container), child, 0, 0, 1, 1);
    else if (GTK_IS_FRAME(container))
        gtk_frame_set_child(GTK_FRAME(container), child);
    else if (GTK_IS_SCROLLED_WINDOW(container))
        gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(container), child);
    else if (GTK_IS_NOTEBOOK(container))
        gtk_notebook_append_page(GTK_NOTEBOOK(container), child, NULL);
    else
        gtk_widget_set_parent(child, container);
}

static inline void trg_gtk4_container_remove(GtkWidget *container, GtkWidget *child)
{
    gtk_widget_unparent(child);
    (void)container;
}

static inline void trg_gtk4_box_pack_start(GtkWidget *box, GtkWidget *child,
                                           gboolean expand, gboolean fill, guint padding)
{
    gtk_widget_set_hexpand(child, expand);
    gtk_widget_set_vexpand(child, fill);
    gtk_widget_set_margin_start(child, padding);
    gtk_box_append(GTK_BOX(box), child);
}

static inline void trg_gtk4_box_pack_end(GtkWidget *box, GtkWidget *child,
                                         gboolean expand, gboolean fill, guint padding)
{
    gtk_widget_set_hexpand(child, expand);
    gtk_widget_set_vexpand(child, fill);
    gtk_widget_set_margin_end(child, padding);
    gtk_box_append(GTK_BOX(box), child);
}

static inline void trg_gtk4_widget_destroy(GtkWidget *widget)
{
    if (GTK_IS_WINDOW(widget))
        gtk_window_destroy(GTK_WINDOW(widget));
    else
        gtk_widget_unparent(widget);
}

static inline GtkWidget *trg_gtk4_bin_get_child(GtkWidget *bin)
{
    return gtk_widget_get_first_child(bin);
}

static inline GtkWidget *trg_gtk4_scrolled_window_new(GtkAdjustment *h, GtkAdjustment *v)
{
    (void)h;
    (void)v;
    return gtk_scrolled_window_new();
}

static inline GtkWidget *trg_gtk4_image_new_from_icon_name(const char *name, int size)
{
    (void)size;
    return gtk_image_new_from_icon_name(name);
}

static inline int trg_gtk4_dialog_run(GtkWidget *dialog)
{
    (void)dialog;
    return GTK_RESPONSE_NONE;
}

static inline void trg_gtk4_menu_popup_at_pointer(GtkWidget *menu, gpointer event)
{
    (void)menu;
    (void)event;
}

static inline void trg_gtk4_accel_noop(gpointer value)
{
    (void)value;
}

static inline gboolean gtk_file_chooser_set_current_folder_utf8(GtkFileChooser *chooser,
                                                                const char *folder)
{
    GFile *file = g_file_new_for_path(folder);
    gboolean result =
        gtk_file_chooser_set_current_folder(chooser, file, NULL);
    g_object_unref(file);
    return result;
}

#define gtk_container_add(container, child) trg_gtk4_container_add((GtkWidget *)(container), (GtkWidget *)(child))
#define gtk_container_remove(container, child) trg_gtk4_container_remove((GtkWidget *)(container), (GtkWidget *)(child))
#define gtk_container_set_border_width(widget, width) gtk_widget_set_margin_start(GTK_WIDGET(widget), width); gtk_widget_set_margin_end(GTK_WIDGET(widget), width); gtk_widget_set_margin_top(GTK_WIDGET(widget), width); gtk_widget_set_margin_bottom(GTK_WIDGET(widget), width)
#define gtk_box_pack_start(box, child, expand, fill, padding) trg_gtk4_box_pack_start(GTK_WIDGET(box), GTK_WIDGET(child), expand, fill, padding)
#define gtk_box_pack_end(box, child, expand, fill, padding) trg_gtk4_box_pack_end(GTK_WIDGET(box), GTK_WIDGET(child), expand, fill, padding)
#define gtk_widget_destroy(widget) trg_gtk4_widget_destroy(GTK_WIDGET(widget))
#define gtk_widget_show_all(widget) gtk_widget_set_visible(GTK_WIDGET(widget), TRUE)
#define gtk_bin_get_child(widget) trg_gtk4_bin_get_child(GTK_WIDGET(widget))
#define gtk_scrolled_window_new(h, v) trg_gtk4_scrolled_window_new(h, v)
#define gtk_image_new_from_icon_name(name, size) trg_gtk4_image_new_from_icon_name(name, size)
#define gtk_dialog_run(dialog) trg_gtk4_dialog_run(GTK_WIDGET(dialog))
#define gtk_menu_popup_at_pointer(menu, event) trg_gtk4_menu_popup_at_pointer(GTK_WIDGET(menu), event)
#define gtk_entry_get_text(widget) gtk_editable_get_text(GTK_EDITABLE(widget))
#define gtk_entry_set_text(widget, text) gtk_editable_set_text(GTK_EDITABLE(widget), text)
#define gtk_entry_get_text_length(widget) gtk_utf8_strlen(gtk_editable_get_text(GTK_EDITABLE(widget)), -1)
#define gtk_widget_freeze_child_notify(widget) ((void)0)
#define gtk_widget_thaw_child_notify(widget) ((void)0)
#define gtk_window_add_accel_group(window, group) trg_gtk4_accel_noop(group)
#define gtk_accel_group_new() ((GtkAccelGroup *)g_object_new(G_TYPE_OBJECT, NULL))
#define gtk_widget_add_accelerator(widget, signal, group, key, mods, flags) ((void)0)
#define gtk_check_menu_item_new_with_label(label) gtk_check_button_new_with_label(label)
#define gtk_check_menu_item_set_active(item, active) gtk_check_button_set_active(GTK_CHECK_BUTTON(item), active)
#define gtk_check_menu_item_get_active(item) gtk_check_button_get_active(GTK_CHECK_BUTTON(item))
#define gtk_menu_new() gtk_box_new(GTK_ORIENTATION_VERTICAL, 0)
#define gtk_menu_item_new() gtk_button_new()
#define gtk_menu_item_new_with_label(label) gtk_button_new_with_label(label)
#define gtk_menu_item_new_with_mnemonic(label) gtk_button_new_with_mnemonic(label)
#define gtk_menu_item_set_submenu(item, submenu) ((void)0)
#define gtk_menu_shell_append(shell, item) gtk_box_append(GTK_BOX(shell), item)
#define gtk_menu_shell_prepend(shell, item) gtk_box_append(GTK_BOX(shell), item)
#define gtk_radio_menu_item_new_with_label(group, label) gtk_check_button_new_with_label(label)
#define gtk_radio_menu_item_get_group(item) ((GSList *)NULL)
#define GTK_RADIO_MENU_ITEM(widget) GTK_CHECK_MENU_ITEM(widget)
#define gtk_menu_item_get_submenu(item) ((GtkWidget *)NULL)
#define gtk_menu_set_reserve_toggle_size(menu, reserve) ((void)0)
#define gtk_paned_pack1(paned, child, resize, shrink) gtk_paned_set_start_child(GTK_PANED(paned), child)
#define gtk_paned_pack2(paned, child, resize, shrink) gtk_paned_set_end_child(GTK_PANED(paned), child)
#define gtk_scrolled_window_set_shadow_type(window, type) gtk_scrolled_window_set_has_frame(GTK_SCROLLED_WINDOW(window), TRUE)
#define GTK_SHADOW_IN 1
#define gtk_native_dialog_run(dialog) (GTK_RESPONSE_NONE)
#define gtk_file_chooser_get_filenames(chooser) ((GSList *)NULL)
#define gtk_file_chooser_set_extra_widget(chooser, widget) ((void)0)
#define gtk_file_chooser_get_extra_widget(chooser) ((GtkWidget *)NULL)
#define gtk_clipboard_get(selection) gdk_display_get_clipboard(gdk_display_get_default())
#define gtk_clipboard_request_text(clipboard, callback, data) ((void)0)
#define gtk_window_get_size(window, width, height) do { *(width) = gtk_widget_get_width(GTK_WIDGET(window)); *(height) = gtk_widget_get_height(GTK_WIDGET(window)); } while (0)
#define gtk_frame_set_shadow_type(frame, type) gtk_frame_set_label_align(GTK_FRAME(frame), 0.0)
#define gtk_separator_menu_item_new() gtk_separator_new(GTK_ORIENTATION_HORIZONTAL)
#define gtk_menu_tool_button_get_menu(item) ((GtkWidget *)NULL)
#define gtk_menu_tool_button_set_menu(item, menu) ((void)0)
#define gtk_menu_tool_button_new(icon, label) gtk_button_new_with_label(label)
#define gtk_tool_button_new(icon, label) gtk_button_new_with_label(label)
#define gtk_toolbar_insert(toolbar, item, position) gtk_box_append(GTK_BOX(toolbar), GTK_WIDGET(item))
#define gtk_toolbar_set_icon_size(toolbar, size) ((void)0)
#define gtk_toolbar_set_style(toolbar, style) ((void)0)
#define gtk_tool_item_set_tooltip_text(item, text) gtk_widget_set_tooltip_text(GTK_WIDGET(item), text)
#define gtk_tool_item_set_is_important(item, important) ((void)important)
#define GTK_TOOL_ITEM(obj) ((GtkWidget *)(obj))
#define GTK_MENU_TOOL_BUTTON(obj) ((GtkWidget *)(obj))
#define GDK_F5 65474
#define GDK_F7 65476
#define GDK_s 's'
#define GDK_d 'd'
#define GDK_o 'o'
#define GDK_u 'u'
#define GDK_q 'q'
#define GDK_i 'i'
#define GDK_c 'c'
#define GDK_r 'r'
#define GDK_p 'p'
#define GDK_h 'h'
#define GDK_m 'm'
#define GDK_Delete 65535
#define GDK_BUTTON_PRESS 1
#define GDK_DELETE 0
#define GDK_STATE_MASK 0
#define GDK_ALT_MASK GDK_ALT_MASK

#endif
