#include <gtk/gtk.h>
#include <libayatana-appindicator/app-indicator.h>
#include <glib.h>
#include <curl/curl.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include "lib/cJSON.h"
#include "lib/hash_table.h"


static GtkWidget *window = NULL;
static gboolean window_hidden = FALSE;
typedef struct
{
    char *ptr;
    size_t len;
} string;

typedef struct
{
    char *name;
    size_t hour;
    size_t minute;
    bool didPray;
} prayer;


static void on_activate(GtkMenuItem *item, gpointer data) {
    if (window) {
        gtk_window_deiconify(GTK_WINDOW(window));
        gtk_widget_show(window);
        gtk_window_present(GTK_WINDOW(window));
        window_hidden = FALSE;
        g_print("Tray icon clicked! Window restored.\n");
    }
}

static gboolean on_delete_event(GtkWidget *widget, GdkEvent *event, gpointer data) {
    gtk_widget_hide(window);
    window_hidden = TRUE;
    g_print("Window minimized to tray on close button.\n");
    return TRUE; // Prevent the default destroy behavior
}

static void on_minimize_button_clicked(GtkButton *button, gpointer data) {
    if (window) {
        gtk_widget_hide(window); // Hide the window completely instead of minimizing to taskbar
        window_hidden = TRUE;
        g_print("Minimize button clicked. Window hidden.\n");
    }
}

static gboolean toggle_window_visibility(gpointer data) {
    if (window) {
        if (window_hidden) {
            gtk_window_deiconify(GTK_WINDOW(window));
            gtk_widget_show(window);
            gtk_window_present(GTK_WINDOW(window));
            window_hidden = FALSE;
            g_print("Auto-toggle: Window restored.\n");
        } else {
            gtk_widget_hide(window);
            window_hidden = TRUE;
            g_print("Auto-toggle: Window hidden.\n");
        }
    }
    return TRUE; // Keep the timer running
}

static size_t write_data(void *ptr, size_t size, size_t nmemb, string *stream)
{
    size_t total_size = size*nmemb;
    stream->ptr = realloc(stream->ptr, stream->len + total_size + 1);
    if (stream->ptr == NULL) {
        fprintf(stderr, "realloc() failed\n");
        exit(EXIT_FAILURE);
    }
    memcpy(stream->ptr+stream->len, ptr, total_size);
    stream->ptr[stream->len + total_size] = '\0';
    stream->len = stream->len + total_size;
    return total_size;
}

char *iota(int num) {
    int len = (int)log10(num)+2;
    char *s = malloc(len);
     if (s == NULL) {
        fprintf(stderr, "malloc() failed\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < len-1; i++)
    {
        s[len-(2+i)] = (num % 10) + 48;
        num = num / 10;
    }
    s[len-1] = '\0';
    return s;
}

void setPrayers(cJSON *prayersJson, hash_table *prayers) {
    for (size_t i = 0; i < cJSON_GetArraySize(prayersJson); i++)
    {
        cJSON *prayerTime = cJSON_GetArrayItem(prayersJson, i);
        if (strcmp(cJSON_GetObjectItem(prayerTime, "prayerTimeName")->valuestring, "Sunrise") == 0) continue;
        char *hour = iota(cJSON_GetObjectItem(cJSON_GetObjectItem(prayerTime, "time"), "hour")->valueint);
        char *minute = iota(cJSON_GetObjectItem(cJSON_GetObjectItem(prayerTime, "time"), "minutes")->valueint);
        // printf("%s %ld %i - %s %ld %i\n", iota(hour), strlen(iota(hour)), hour, iota(minute), strlen(iota(minute)), minute);

        char *time = malloc(strlen(hour)+strlen(minute)+2);
        strcpy(time, hour);
        strcat(time, ":");
        strcat(time, minute);
        
        ht_set(prayers, cJSON_GetObjectItem(prayerTime, "prayerTimeName")->valuestring, time);
        
        // printf("%s: %s\n", cJSON_GetObjectItem(prayerTime, "prayerTimeName")->valuestring, (char *)ht_get(prayers, cJSON_GetObjectItem(prayerTime, "prayerTimeName")->valuestring));
        // prayers[i] = (prayer){
        //     cJSON_GetObjectItem(prayerTime, "prayerTimeName")->valuestring,
        //     (size_t)cJSON_GetObjectItem(cJSON_GetObjectItem(prayerTime, "time"), "hour")->valueint,
        //     (size_t)cJSON_GetObjectItem(cJSON_GetObjectItem(prayerTime, "time"), "minutes")->valueint,
        //     false
        // };
        // printf("%s %ld %ld %d\n", prayers[i].name, prayers[i].hour, prayers[i].minute, prayers[i].didPray);
        // printf("%s \n", cJSON_Print(cJSON_GetArrayItem(prayerTimes, i)));
    }
}

cJSON *getPrayerTime() {
    CURL *curl;
    CURLcode res;
    string s = {
        .ptr = malloc(1),
        .len = 0
    };
    if (s.ptr == NULL) {
        fprintf(stderr, "malloc() failed\n");
        exit(EXIT_FAILURE);
    }

    s.ptr[0] = '\0';
    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, "https://meiaservicesext.islam.gov.qa/ServicesBrokerGatewayAPI/api/PrayerTimes?date=16-10-2024");
        /* example.com is redirected, so we tell libcurl to follow redirection */
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &s);
        /* Perform the request, res gets the return code */

        res = curl_easy_perform(curl);
        /* Check for errors */
        if(res != CURLE_OK)
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));

        /* always cleanup */
        curl_easy_cleanup(curl);
    }
    cJSON *json = cJSON_ParseWithLength(s.ptr, s.len);
    return cJSON_GetObjectItem(json, "times");
}

// Fajr: 4:15
// Dhuhr: 11:19
// Asr: 14:38
// Maghrib: 17:8
// Isha: 18:38
int main(int argc, char **argv) {
    cJSON *prayersJson = getPrayerTime();
    hash_table* prayers = ht_create();
    setPrayers(prayersJson, prayers);
    printf("%s: %s\n", "Fajr", (char *)ht_get(prayers, "Fajr"));
    return 0;
    // Initialize GTK
    gtk_init(&argc, &argv);

    // Create the AppIndicator
    AppIndicator *indicator = app_indicator_new(
        "example-tray-icon",            // ID
        "folder",                       // Icon name (must be a valid icon in your theme)
        APP_INDICATOR_CATEGORY_APPLICATION_STATUS
    );

    // Set the icon status to active
    app_indicator_set_status(indicator, APP_INDICATOR_STATUS_ACTIVE);

    // Create a menu for the tray icon
    GtkWidget *menu = gtk_menu_new();

    // Create an item for the menu
    GtkWidget *menu_item = gtk_menu_item_new_with_label("Activate");
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), menu_item);
    g_signal_connect(menu_item, "activate", G_CALLBACK(on_activate), NULL);

    // Create an exit item for the menu
    GtkWidget *menu_item_exit = gtk_menu_item_new_with_label("Exit");
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), menu_item_exit);
    g_signal_connect_swapped(menu_item_exit, "activate", G_CALLBACK(gtk_main_quit), NULL);

    // Show all menu items
    gtk_widget_show_all(menu);

    // Attach the menu to the AppIndicator
    app_indicator_set_menu(indicator, GTK_MENU(menu));

    // Create a window
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Application Window");
    gtk_window_fullscreen(GTK_WINDOW(window));
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    gtk_window_set_decorated(GTK_WINDOW(window), TRUE);  // Ensure the window is decorated with minimize, maximize, and close buttons
    gtk_window_set_icon_name(GTK_WINDOW(window), "folder");

    // Create a minimize button in the center of the window
    GtkWidget *minimize_button = gtk_button_new_with_label("Minimize");
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_set_homogeneous(GTK_BOX(box), TRUE);
    gtk_box_pack_start(GTK_BOX(box), minimize_button, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(window), box);
    g_signal_connect(minimize_button, "clicked", G_CALLBACK(on_minimize_button_clicked), NULL);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(window, "delete-event", G_CALLBACK(on_delete_event), NULL);

    gtk_widget_show_all(window);

    // Add a timer to toggle window visibility every 5 minutes (300,000 milliseconds)
    g_timeout_add(1000, toggle_window_visibility, NULL);

    // Start the GTK main loop
    gtk_main();

    return 0;
}