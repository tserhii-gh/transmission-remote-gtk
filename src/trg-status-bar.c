#include "config.h"

#include <gtk/gtk.h>
#include <glib/gi18n.h>

#include "trg-status-bar.h"

struct _TrgStatusBarPrivate {
    GtkWidget *label;
};

G_DEFINE_TYPE(TrgStatusBar, trg_status_bar, GTK_TYPE_BOX)

static void trg_status_bar_init(TrgStatusBar *self)
{
    gtk_orientable_set_orientation(GTK_ORIENTABLE(self), GTK_ORIENTATION_HORIZONTAL);
    gtk_widget_set_margin_start(GTK_WIDGET(self), 4);
    gtk_widget_set_margin_end(GTK_WIDGET(self), 4);
}

static void trg_status_bar_class_init(TrgStatusBarClass *klass)
{
    (void)klass;
}

TrgStatusBar *trg_status_bar_new(TrgMainWindow *win, TrgClient *client)
{
    (void)win;
    (void)client;
    TrgStatusBar *bar = g_object_new(TRG_TYPE_STATUS_BAR, NULL);
    GtkWidget *label = gtk_label_new(_("Disconnected"));
    gtk_box_append(GTK_BOX(bar), label);
    g_object_set_data(G_OBJECT(bar), "trg-status-label", label);
    return bar;
}

void trg_status_bar_update(TrgStatusBar *sb, trg_torrent_model_update_stats *stats,
                           TrgClient *client)
{
    (void)stats;
    (void)client;
    GtkWidget *label = g_object_get_data(G_OBJECT(sb), "trg-status-label");
    if (label)
        gtk_label_set_text(GTK_LABEL(label), _("Updating torrents..."));
}

void trg_status_bar_session_update(TrgStatusBar *sb, JsonObject *session)
{
    (void)session;
    trg_status_bar_push_connection_msg(sb, _("Connected"));
}

void trg_status_bar_connect(TrgStatusBar *sb, JsonObject *session, TrgClient *client)
{
    (void)session;
    (void)client;
    trg_status_bar_push_connection_msg(sb, _("Connected"));
}

void trg_status_bar_push_connection_msg(TrgStatusBar *sb, const gchar *msg)
{
    GtkWidget *label = g_object_get_data(G_OBJECT(sb), "trg-status-label");
    if (label)
        gtk_label_set_text(GTK_LABEL(label), msg);
}

void trg_status_bar_reset(TrgStatusBar *sb)
{
    trg_status_bar_push_connection_msg(sb, _("Disconnected"));
}

void trg_status_bar_clear_indicators(TrgStatusBar *sb)
{
    (void)sb;
}

const gchar *trg_status_bar_get_speed_text(TrgStatusBar *sb)
{
    (void)sb;
    return "";
}

void trg_status_bar_update_speed(TrgStatusBar *sb, trg_torrent_model_update_stats *stats,
                                 TrgClient *client)
{
    (void)stats;
    (void)client;
    (void)sb;
}
