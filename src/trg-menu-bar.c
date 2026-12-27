#include "config.h"

#include <gtk/gtk.h>

#include "trg-menu-bar.h"

G_DEFINE_TYPE(TrgMenuBar, trg_menu_bar, GTK_TYPE_BOX)

static void trg_menu_bar_install_button_property(GObjectClass *object_class, guint id,
                                                 const char *name)
{
    g_object_class_install_property(
        object_class, id,
        g_param_spec_object(name, name, name, GTK_TYPE_WIDGET,
                            G_PARAM_READABLE | G_PARAM_STATIC_STRINGS));
}

static void trg_menu_bar_get_property(GObject *object, guint property_id, GValue *value,
                                      GParamSpec *pspec)
{
    switch (property_id) {
    default:
        g_value_set_object(value, NULL);
        break;
    }
    (void)object;
    (void)pspec;
}

static void trg_menu_bar_class_init(TrgMenuBarClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS(klass);
    guint id = 1;

    object_class->get_property = trg_menu_bar_get_property;
    const char *names[] = {
        "connect-button", "disconnect-button", "add-button", "add-url-button",
        "remove-button", "delete-button", "resume-button", "resume-all-button",
        "pause-button", "pause-all-button", "verify-button", "reannounce-button",
        "props-button", "copymagnet-button", "move-button", "remote-prefs-button",
        "local-prefs-button", "about-button", "view-stats-button",
        "view-states-button", "view-notebook-button", "quit-button", "prefs",
        "down-queue", "up-queue", "bottom-queue", "top-queue", "start-now",
        NULL};
    for (const char **name = names; *name; name++)
        trg_menu_bar_install_button_property(object_class, id++, *name);
}

static void trg_menu_bar_init(TrgMenuBar *self)
{
    gtk_orientable_set_orientation(GTK_ORIENTABLE(self), GTK_ORIENTATION_HORIZONTAL);
}

TrgMenuBar *trg_menu_bar_new(TrgMainWindow *win, TrgPrefs *prefs, TrgTorrentTreeView *ttv,
                             gpointer accel_group)
{
    (void)win;
    (void)prefs;
    (void)ttv;
    (void)accel_group;
    return g_object_new(TRG_TYPE_MENU_BAR, NULL);
}

GtkWidget *trg_menu_bar_item_new(gpointer shell, const gchar *text, gboolean sensitive)
{
    GtkWidget *button = gtk_button_new_with_label(text);
    gtk_widget_set_sensitive(button, sensitive);
    if (GTK_IS_BOX(shell))
        gtk_box_append(GTK_BOX(shell), button);
    return button;
}

GtkWidget *trg_menu_bar_file_connect_menu_new(TrgMainWindow *win, TrgPrefs *prefs)
{
    (void)win;
    (void)prefs;
    return gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
}

void trg_menu_bar_torrent_actions_sensitive(TrgMenuBar *mb, gboolean sensitive)
{
    (void)mb;
    (void)sensitive;
}

void trg_menu_bar_connected_change(TrgMenuBar *mb, gboolean connected)
{
    (void)mb;
    (void)connected;
}

void trg_menu_bar_set_supports_queues(TrgMenuBar *mb, gboolean supportsQueues)
{
    (void)mb;
    (void)supportsQueues;
}
