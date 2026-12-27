#include "config.h"

#include <gtk/gtk.h>

#include "trg-toolbar.h"

G_DEFINE_TYPE(TrgToolbar, trg_toolbar, GTK_TYPE_BOX)

static void trg_toolbar_get_property(GObject *object, guint property_id, GValue *value,
                                     GParamSpec *pspec)
{
    (void)object;
    (void)pspec;
    g_value_set_object(value, NULL);
    (void)property_id;
}

static void trg_toolbar_class_init(TrgToolbarClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS(klass);
    object_class->get_property = trg_toolbar_get_property;
    const char *names[] = {
        "connect-button", "disconnect-button", "add-button", "add-url-button",
        "remove-button", "delete-button", "resume-button", "pause-button",
        "verify-button", "reannounce-button", "move-button", "props-button",
        "copy-magnet-button", "prefs", NULL};
    guint id = 1;
    for (const char **name = names; *name; name++) {
        g_object_class_install_property(
            object_class, id++,
            g_param_spec_object(*name, *name, *name, GTK_TYPE_WIDGET,
                                G_PARAM_READABLE | G_PARAM_STATIC_STRINGS));
    }
}

static void trg_toolbar_init(TrgToolbar *self)
{
    gtk_orientable_set_orientation(GTK_ORIENTABLE(self), GTK_ORIENTATION_HORIZONTAL);
}

TrgToolbar *trg_toolbar_new(TrgMainWindow *win, TrgPrefs *prefs)
{
    (void)win;
    (void)prefs;
    return g_object_new(TRG_TYPE_TOOLBAR, NULL);
}

void trg_toolbar_torrent_actions_sensitive(TrgToolbar *toolbar, gboolean sensitive)
{
    (void)toolbar;
    (void)sensitive;
}

void trg_toolbar_connected_change(TrgToolbar *toolbar, gboolean connected)
{
    (void)toolbar;
    (void)connected;
}
