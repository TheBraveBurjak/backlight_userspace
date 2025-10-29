#include <gtk/gtk.h>

#define SYS_BRIGHTNESS_PATH "/sys/class/backlight/5a000000.dsi.0/brightness"
#define SYS_MAX_BRIGHTNESS_PATH "/sys/class/backlight/5a000000.dsi.0/max_brightness"

static void value_changed(GtkRange *range, gpointer user_data)
{
    int value = gtk_range_get_value(range);
    g_print("Slider value: %d\n", value);

    // Open to write
    FILE *f = fopen(SYS_BRIGHTNESS_PATH, "w");
    if (!f) {
        perror("fopen brightness");
        return;
    }
    fprintf(f, "%d\n", (int)value);
    fclose(f);

    // Check written value
    f = fopen(SYS_BRIGHTNESS_PATH, "r");
    fscanf (f, "%d", &value);
    fclose(f);
    g_print("File value: %d\n", value);
}

static void
activate (GtkApplication *app,
          gpointer        user_data)
{
  GtkWidget *window;
  GtkWidget *slider;
  int current_brightness_value = 0;
  int max_brightness_value = 0;

  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Brightness Controller");
  gtk_window_set_default_size (GTK_WINDOW (window), 400, 200);

  // Reading current brightness value from system file
  FILE *file = fopen (SYS_BRIGHTNESS_PATH, "r");
  fscanf (file, "%d", &current_brightness_value);
  // Reading max brightness value from system file
  FILE *max_file = fopen (SYS_MAX_BRIGHTNESS_PATH, "r");
  fscanf (max_file, "%d", &max_brightness_value);
  fclose (file);
  fclose (max_file);
  
  slider = gtk_scale_new_with_range (GTK_ORIENTATION_HORIZONTAL, 5, max_brightness_value, 10);
  g_signal_connect(slider, "value-changed", G_CALLBACK(value_changed), NULL);
  gtk_scale_set_draw_value (GTK_SCALE (slider), TRUE);
  gtk_range_set_value (GTK_RANGE (slider), current_brightness_value);
  gtk_range_get_show_fill_level (GTK_RANGE (slider));

  gtk_container_add (GTK_CONTAINER (window), slider);

  gtk_widget_show_all (window);
}

int
main (int    argc,
      char **argv)
{
  GtkApplication *app;
  int status;

  app = gtk_application_new ("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
  status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);

  return status;
}
