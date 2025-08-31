// File: graphicLcd.cpp
//
// Unico file
// g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.cpp -o graphicTrix1File.exe

// multiple files
// g++ -c General.cpp -o General.o
// g++ -c `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.cpp -o graphicTrix.o
// g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.o General.o -o graphicTrix2Files.rpi

/*  makefile
 
 graphicTrixMakeFile.rpi : General.o graphicTrix.o Timer.o process.o file.o simulation.o
	g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.o General.o Timer.o process.o file.o simulation.o -o graphicTrixMakeFile.rpi
	
graphicTrix.o : 
	g++ -c `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.cpp
	
General.o : 
	g++ -c General.cpp

Timer.o : 
	g++ -c Timer.cpp
	
process.o:
	g++ -c process.cpp
	
file.o:
	g++ -c file.cpp

simulation.o:
	g++ -c simulation.cpp
	
.PHONY:  clean
clean:
	@rm -f *.o graphicTrixMakeFile.rpi
	@echo Ariel: Todo borrado
 
#!/bin/bash
# FILE: ari.sh
clear
make clean
make
echo "listo el pollo !!!!!!!!!"
ssh pi@10.100.102.222  

ID_LABEL_LATITUDE
ID_LABEL_LONGITUDE
put longitude

Elegir color y obtener el valor hexadecimal:
gimp → Herramientas → Herramientas de selección → Selección por color,


Explicación de los Parámetros
Dirección del Degradado:
linear-gradient(#3498db, #2ecc71): Por defecto, el degradado es vertical (de arriba a abajo).
linear-gradient(to right, AA, BB): De izquierda a derecha.
linear-gradient(45deg, AA, BB): En un ángulo de 45 grados.

Degradados Repetitivos:
repeating-linear-gradient: Crea un patrón repetitivo.

Combinaciones de Colores:
Puedes usar colores HTML (#3498db), nombres de colores (red), o incluso colores RGBA con transparencia:

// detener servicios
sudo systemctl stop lcdTelemProgram.service
sudo systemctl stop ReleController.service

cd /home/pi/workspace/Telem_Raspi/DebugOFinal/DebugGraphicMode
cd /home/pi/workspace/Telem_Raspi/DebugOFinal/FinalGraphicMode

ps aux
sudo pkill -f 'lcdTelemProgram.rpi'
sudo pkill -f 'ReleControllerRPi3'

*/

// Includes
#include "masterCommon.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//#define TEST_DINAMIC
#define ENA_PRINT_ALL_SCREEN	1
#define LEN_AUX_BUFF_GRAPH		512
#define FULL_SCREEN_DISPLAY     0	// poner cero para debugear


#ifdef WITH_GRAPHIC_GTK
    #include <gtk/gtk.h>
    #include <gtkmm.h>
    #include <gdk-pixbuf/gdk-pixbuf.h>
    #include <gdk/gdk.h>
#endif


#include <iostream>
#include <chrono>
#include <time.h>
#include <ctime>
#include "General.h"
#include "Timer.h"
#include "processLcd.h"
#include "file.h"
#include "simulation.h"
#include "graphicLcd.h"
#include "commFunctions.h"
#include "posixShm.h"
#include "buttons.h"

// local functions
#ifdef WITH_GRAPHIC_GTK
    static gboolean timerHandlerLoc ( gpointer data );
    //static void timerHandlerLoc ( gpointer data );
    //static void timerHandlerLoc ( gpointer data );
    static void activate (GtkApplication* app, gpointer user_data);
	GdkPixbuf *create_pixbuf(const gchar * filename);
	GtkWidget *progressbarV;
	GtkWidget *progressbarH;
	GtkWidget *buttonEmail;
	GtkWidget *buttonMess;
	GtkWidget *buttonPoff;
#endif

int main ( int argc, char **argv );
void graphicHandler(void);
void graphicInit(void);
void close_window(void);
void mainInitAllModules(void);
void graphicPrintAllScreen(void);


// button call backs
void buttonClickedPowerOff(GtkButton *button, gpointer user_data);
void buttonClickedMessages(GtkButton *button, gpointer user_data);
void buttonClickedEmails(GtkButton *button, gpointer user_data);
//void apply_css(const char *css_file);
void apply_css(const gchar *css_file, GtkWidget *widget);



// global vars
#ifdef WITH_GRAPHIC_GTK
	GtkWidget *window;
	GtkWidget *layout;
	GtkApplication *app;
	GtkBuilder *builder = NULL;
	GtkWidget *fixed_container;

	#ifdef DEVICE_RASPI_TELEMETRIA

		GtkWidget *gtkWifiPoint;
		
		#ifdef TELEM_GRAPH_DEBUG
		#endif

		#ifdef TELEM_GRAPH_FINAL
		#endif
		
	#endif

#endif

static bool application_running;  // As use_count is private
unsigned int graphicTimer;
char graphicFlScreenRefresh = 0;
char graphicAuxBuff[LEN_AUX_BUFF_GRAPH];
char buttStatePowerOff = 0;
char buttStateMesseges = 1;
char buttStateEmails   = 1;
char reqButtPowerOffNormal = 0;
char timeString[50];

#ifdef TEST_DINAMIC
	char toogle_moving = 0;
#endif


// --------------------------------------------------------------------------
int main ( int argc, char **argv )
{
    //char prnt = 0;
	//int loop = 0; // stam counter lops

	int status = 0;

    #ifdef WITH_GRAPHIC_GTK
	    GMainContext *context;
	    gboolean acquired_context;
    #endif
	
	system("clear");
	printf("\nCompilado: %s %s\n", __DATE__ , __TIME__);
    #ifdef WITH_GRAPHIC_GTK
        app = gtk_application_new ("org.gtk.example", G_APPLICATION_FLAGS_NONE);
		
		// call the function activate() when active the dialog box
        g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);  // put in activate more inits

        #ifdef USING_BASE_TIME_5_Sec
			// timer cada 5 segundos calling to timerHandlerLoc() function
            g_timeout_add_seconds (TIME_BASE, timerHandlerLoc, NULL); 
        #endif

        #ifdef USING_BASE_TIME_100_mSec
			// timer cada 100 milisegundos calling to timerHandlerLoc() function
            g_timeout_add (TIME_BASE, (GSourceFunc) timerHandlerLoc, NULL);
        #endif

		#ifdef USING_BASE_TIME_10_mSec
			// timer cada 10 milisegundos calling to timerHandlerLoc() function
			g_timeout_add (TIME_BASE, (GSourceFunc) timerHandlerLoc, NULL);
		#endif

        context = g_main_context_default(); // get the context
        acquired_context = g_main_context_acquire (context);
        g_return_val_if_fail (acquired_context, 0);

        GError *error = NULL;
        if ( !g_application_register (G_APPLICATION (app), NULL, &error) ) {  // registrar la ventana ?
            g_printerr ("Failed to register: %s\n", error->message);
            g_error_free (error);
            return 1;
        }
	
		//view = gtk_text_view_new ();
		//buffer = gtk_text_view_get_buffer (GTK_TEXT_VIEW (view));
		//gtk_text_buffer_set_text (buffer, "Hello, this is some text", -1);
		
        g_application_activate (G_APPLICATION (app));
    #endif
	
	// init all modules
	mainInitAllModules();

	// Main event
	application_running = true;
	
	while (application_running)
	{
        #ifdef WITH_GRAPHIC_GTK
		    bool may_block = TRUE;
		    // bool may_block = FALSE;
		    // may_block = TRUE: g_main_context_iteration blocks execution if no events are coming
		    // may_block = FALSE: g_main_context_iterations processes pending events and continues
		    g_main_context_iteration (context, may_block);
        #endif

		// main loop test
        if ( CurrentTickDiff(graphicTimer) > TIME_1_SEC  ) 
		{
            graphicTimer = GetSystemTick();
            commonActTimeGet(timeString);
			/*
			loop++;
            TRACE3("\n%s%s Loop %i\n\n",timeString,__FUNCTION__,loop,prnt);
			if( loop > 600 ) {
				printf("\n\n!!! Salida forzada del programa !!!\n\n");
				application_running = false;
			} */
			//graphicPrintAllScreen();
        }// End if ( CurrentTickDiff(graphicTimer) > TIME_1_SEC  )  
		
		
		// Idle loop for all modules
		#ifdef DEVICE_RASPI_TELEMETRIA
			//simulationHandler();
			//fileHandler();
			//processHandler();
			graphicHandler();
			processHandler();
			posixShmHandler();
            buttonsHandler();
		#endif
		
		
	} // End (application_running)

	// Release
    #ifdef WITH_GRAPHIC_GTK
        g_settings_sync();
        g_main_context_release (context);
        // **** end g_application_run alternative ****
        g_object_unref (app);
    #endif
    
	return status;
}
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------


//#define PRINT_PICTURE_FONDO_DE_PANTALLA

//#define BKGROUND_VERDE
#define BKGROUND_NEGRO
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
#ifdef WITH_GRAPHIC_GTK
// ATENCION A EVENTO: "activate" parece que cuando se activa la ventana (Cuadro de dialogo)
static void activate (GtkApplication* app, gpointer user_data) 
{
	//GtkWidget *pointImage1;
	GtkWidget *textoLatitude;
	GtkWidget *textoLongitude;
	GdkPixbuf *icon;

	#if defined(BKGROUND_VERDE) || defined(BKGROUND_NEGRO)
		GtkCssProvider *provider;
		GdkDisplay *display;
		GdkScreen *screen;
	#endif
	
	
	builder = gtk_builder_new();
	
	#ifdef TELEM_GLADE_FINAL
		if( gtk_builder_add_from_file (builder,"AriGtkGladeFixed_480x320.glade" , NULL) == 0 ) // Load the UI from the Glade file
		{
			printf("gtk_builder_add_from_file FAILED\n");
			return;
		}
	#endif
	
	#ifdef TELEM_GLADE_DEBUG
		if( gtk_builder_add_from_file (builder,"AriGtkGladeFixed_800x418.glade" , NULL) == 0 ) // Load the UI from the Glade file
		{
			printf("gtk_builder_add_from_file FAILED\n");
			return;
		}
	#endif

	// Get the main window from the UI
    window  = GTK_WIDGET (gtk_builder_get_object (builder,"myWindow"));

	fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, "ID_GTK_FIXED_MIO"));

	// picture wifi
	// Get image widgets using their IDs from the Glade file 
    //pointImage1 = GTK_WIDGET(gtk_builder_get_object(builder, "ID_WIFI_PIC"));
	// Set the images from files
    //gtk_image_set_from_file(GTK_IMAGE(pointImage1), "res/wifi/wifiVerde30x30.png");  // Replace with your image file path
    //gtk_image_set_from_file(GTK_IMAGE(image2), "pointImage2.png");  // Replace with your image file path
	//pointImage1 = GTK_WIDGET(gtk_builder_get_object(builder, "ID_ARIEL_PIC"));
	//gtk_image_set_from_file(GTK_IMAGE(pointImage1), "res/wifi/Ariel40x40.png"); 


	// leyanda latitude
	textoLatitude = GTK_WIDGET(gtk_builder_get_object(builder, "ID_LABEL_LATITUDE"));
	gtk_label_set_text(GTK_LABEL(textoLatitude), "Latitude desde programa");
	
	// leyanda longitude
	textoLongitude = GTK_WIDGET(gtk_builder_get_object(builder, "ID_LABEL_LONGITUDE"));
	gtk_label_set_text(GTK_LABEL(textoLongitude), "Longitude desde programa");
	
    



	#define X_MAIL_POS 			390
	#define X_BUTT_SEPARATION 	 65
	//#define Y_BUTTONS			250 // original
	#define Y_BUTTONS			218




	// Buttons ---------------------------------------------------------------
	// Button POWER OFF
    buttonPoff = GTK_WIDGET(gtk_builder_get_object(builder, "ID_BUTT_POWER_OFF")); // Get the point to button
	if (gtk_widget_get_parent(buttonPoff) != NULL) { // Verificar si los botones ya tienen padres
		gtk_widget_unparent(buttonPoff); // Eliminar de su padre actual
	}
	apply_css("res/buttPowOffDefault.css",buttonPoff); // Aplicar el CSS externo
	gtk_fixed_put(GTK_FIXED(fixed_container), buttonPoff, X_MAIL_POS - 40 - 2 * X_BUTT_SEPARATION, Y_BUTTONS);
    g_signal_connect(buttonPoff, "clicked", G_CALLBACK(buttonClickedPowerOff), NULL); // connect its signal to the callback


	// Buton Messages (wp,telegram,discord ++)
    buttonMess = GTK_WIDGET(gtk_builder_get_object(builder, "ID_BUTT_MESS")); // Get the point to button
	if (gtk_widget_get_parent(buttonMess) != NULL) { // Verificar si los botones ya tienen padres
		gtk_widget_unparent(buttonMess); // Eliminar de su padre actual
	}
	apply_css("res/buttMessOn.css",buttonMess);// Aplicar el CSS externo
	gtk_fixed_put(GTK_FIXED(fixed_container), buttonMess, X_MAIL_POS - X_BUTT_SEPARATION + 5, Y_BUTTONS);
    g_signal_connect(buttonMess, "clicked", G_CALLBACK(buttonClickedMessages), NULL);


	// Buton EMAIL
    // Get the button and connect its signal to the callback
    buttonEmail = GTK_WIDGET(gtk_builder_get_object(builder, "ID_BUTT_EMAIL"));
	if (gtk_widget_get_parent(buttonEmail) != NULL) { // Verificar si los botones ya tienen padres
		gtk_widget_unparent(buttonEmail); // Eliminar de su padre actual
	}
	apply_css("res/buttMessOn.css", buttonEmail); // Aplicar el CSS externo
	gtk_fixed_put(GTK_FIXED(fixed_container), buttonEmail, X_MAIL_POS, Y_BUTTONS);
    g_signal_connect(buttonEmail, "clicked", G_CALLBACK(buttonClickedEmails), NULL);
	// Buttons End -----------------------------------------------------------
    
    
        
    // Add destroy call-back so we know when window is closed.
	// llamar a la funcion close_window() cuando cerramos la ventana
    g_signal_connect (window, "destroy", G_CALLBACK (close_window), NULL);


	
	// -----------------------------------------------------------------------
	// poner un titulo al Dialog Box
	#ifdef TELEM_GLADE_DEBUG
		gtk_window_set_title (GTK_WINDOW (window), "Remote Teletria using Glade for Debbug");   
	#endif
	
	#ifdef TELEM_GLADE_FINAL
		gtk_window_set_title (GTK_WINDOW (window), "Remote Teletria for Raspberry Pi");   
	#endif
	
	#ifdef TELEM_GRAPH_DEBUG
		gtk_window_set_title (GTK_WINDOW (window), "Remote Teletria Debbugin");
	#endif
	
	#ifdef GRAPHIC_FINAL
		gtk_window_set_title (GTK_WINDOW (window), "Remote Teletria Final");
	#endif
	// -----------------------------------------------------------------------

	// -----------------------------------------------------------------------
    // setear el tama~no de la ventana
    gtk_window_set_default_size (GTK_WINDOW (window), LCD_MAX_X, LCD_MAX_Y);	
	// -----------------------------------------------------------------------
	
	// -----------------------------------------------------------------------
	// setear borde
    // gtk_container_set_border_width (GTK_CONTAINER (window), 1);
	// -----------------------------------------------------------------------
	
	/*
	#ifdef BKGROUND_VERDE
		// Crear un proveedor de CSS y cargar el archivo CSS
		provider = gtk_css_provider_new();
		gtk_css_provider_load_from_path(provider, "res/AriStyleVerde.css", NULL);

		// Obtener la pantalla y aplicar el estilo CSS
		display = gdk_display_get_default();
		screen = gdk_display_get_default_screen(display);
		gtk_style_context_add_provider_for_screen(screen, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

		// Aplicar la clase CSS al GtkWindow
		GtkStyleContext *context = gtk_widget_get_style_context(window);
		gtk_style_context_add_class(context, "window-background");
	#endif */
	
	#ifdef BKGROUND_NEGRO
		// Crear un proveedor de CSS y cargar el archivo CSS
		provider = gtk_css_provider_new();
		gtk_css_provider_load_from_path(provider, "res/AriStyleNegro.css", NULL);

		// Obtener la pantalla y aplicar el estilo CSS
		display = gdk_display_get_default();
		screen = gdk_display_get_default_screen(display);
		gtk_style_context_add_provider_for_screen(screen, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

		// Aplicar la clase CSS al GtkWindow
		GtkStyleContext *context = gtk_widget_get_style_context(window);
		gtk_style_context_add_class(context, "window-background");
	#endif
	
	
	
	// -----------------------------------------------------------------------
	// poner el icono en la aplicacion
    icon = create_pixbuf("res/Ariel.png");			// ptr icono de la app
    gtk_window_set_icon(GTK_WINDOW(window), icon);	// set icono de la app
	// -----------------------------------------------------------------------


	/*
	#ifdef PRINT_PICTURE_FONDO_DE_PANTALLA
		// -----------------------------------------------------------------------
		// NO FUNCIONA 
		// una foto como fondo de pantalla
		
		layout = gtk_layout_new(NULL, NULL);
		gtk_container_add(GTK_CONTAINER (window), layout);
		gtk_widget_show(layout);
		
		
		#ifdef DEVICE_TRIX_LCD
			imageFondoPantalla = gtk_image_new_from_file("res/TrixVias800x418.png");
		#endif
		
		
		#ifdef TELEM_GRAPH_DEBUG
			imageFondoPantalla = gtk_image_new_from_file("res/negro800x418.png");
		#endif

		#ifdef TELEM_GRAPH_FINAL
			imageFondoPantalla = gtk_image_new_from_file("res/negro480x320.png");
		#endif
		
		#if ( defined(TELEM_GRAPH_DEBUG) || defined(TELEM_GRAPH_DEBUG) || defined(TELEM_GLADE_DEBUG) )
			imageFondoPantalla = gtk_image_new_from_file("res/negro800x418.png");
		#endif
		
		
		imageFondoPantalla = gtk_image_new_from_file("res/negro800x418.png");
		
		gtk_layout_put(GTK_LAYOUT(layout), imageFondoPantalla, 0, 0);
		// -----------------------------------------------------------------------
	#endif */



	//fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, "ID_GTK_FIXED_MIO"));
    // Obtener el GtkProgressBar
    //progress_barH = GTK_PROGRESS_BAR(gtk_builder_get_object(builder, (char*)"ID_SPEED_GTK_PROGRESS_BAR"));
	//progress_barV = GTK_PROGRESS_BAR(gtk_builder_get_object(builder, (char*)"ID_ALTITUDE_GTK_PROGRESS_BAR"));
	//gtk_fixed_put(GTK_FIXED(fixed_container), progress_barH, 250, 30); // Posicionar en (50, 30
	//graphicSetProgressBar((char*)"ID_SPEED_GTK_PROGRESS_BAR", 0.25f,(char*)"progressbar.css");
	//graphicSetProgressBar((char*)"ID_ALTITUDE_GTK_PROGRESS_BAR", 0.8f,(char*)"progressbar.css");
	
	//GtkWidget *fixed_container;
	
	
	progressbarV = gtk_progress_bar_new();
	progressbarH = gtk_progress_bar_new();
	//fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, "ID_GTK_FIXED_MIO"));
	
	
	provider = gtk_css_provider_new();	
	gtk_css_provider_load_from_path(provider, "res/progressbar.css", NULL);	
	gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),GTK_STYLE_PROVIDER(provider),GTK_STYLE_PROVIDER_PRIORITY_USER);
	
	
	gtk_orientable_set_orientation(GTK_ORIENTABLE(progressbarV), GTK_ORIENTATION_VERTICAL);
	gtk_progress_bar_set_inverted(GTK_PROGRESS_BAR(progressbarV), TRUE); // Llenado de abajo hacia arriba
	
	// Establecer tamaño del ProgressBar
	gtk_widget_set_size_request(progressbarH, 320, 5); // 250px de ancho, 40px de alto
	//gtk_widget_set_size_request(progressbarV, 5, 120); // Ancho de 30px, alto de 100px  Original
	gtk_widget_set_size_request(progressbarV, 5, 165);


	// Posicionar la barra de progreso
	//gtk_fixed_put(GTK_FIXED(fixed_container), progressbarV,450,136); // Origina
	gtk_fixed_put(GTK_FIXED(fixed_container), progressbarV,450,125);
	gtk_fixed_put(GTK_FIXED(fixed_container), progressbarH, 5, 293); // Posición x=75, y=80


	//gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progressbarTest), TRUE);
	//gtk_progress_bar_set_text(GTK_PROGRESS_BAR(progressbarTest), "manola");
	//gtk_widget_queue_resize(progressbarTest);

	
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbarV), 0.2);
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbarH), 0.55);


	/*
	// mueve el label a la nueva posicion	
    GtkWidget *labelSat;
    labelSat = GTK_WIDGET(gtk_builder_get_object(builder, "ID_LABEL_NUMSAT"));  // O ID do GtkLabel no Glade
	gtk_fixed_move(GTK_FIXED(fixed_container), labelSat, 400, 250);
	// end mueve el label a la nueva posicion  */

	//GtkWidget *label = gtk_label_new("Este é um label posicionado");
	// Adicionar o label ao GtkFixed em coordenadas (50, 50)
    //gtk_fixed_put(GTK_FIXED(fixed), label, 50, 50);
	
	//GtkWidget labelSat = GTK_WIDGET(gtk_builder_get_object(builder, "ID_LABEL_NUMSAT"));
	//gtk_fixed_move(GTK_FIXED(fixed), labelSat, 400, 250);
	
	
    #if FULL_SCREEN_DISPLAY == 1
        // Configurar la ventana en pantalla completa
        gtk_window_fullscreen(GTK_WINDOW(window));
    #endif


	// -----------------------------------------------------------------------
	// Poner todo en la pantalla
	gtk_widget_show_all(window);
	// -----------------------------------------------------------------------
	
}
#endif
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
// Función para aplicar CSS desde un archivo
void apply_css(const gchar *css_file, GtkWidget *widget) {
	GtkCssProvider *css_provider = gtk_css_provider_new();
	GError *error = NULL;
	// Cargar el CSS desde el archivo
	if (!gtk_css_provider_load_from_path(css_provider, css_file, &error)) {
		g_printerr("Error al cargar CSS: %s\n", error->message);
		g_error_free(error);
		g_object_unref(css_provider);
		return;
	}
	GtkStyleContext *context = gtk_widget_get_style_context(widget);
	gtk_style_context_add_provider(context,GTK_STYLE_PROVIDER(css_provider),GTK_STYLE_PROVIDER_PRIORITY_USER);
	g_object_unref(css_provider); // Liberar el proveedor
}

// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void buttonClickedPowerOff( GtkButton *button, gpointer user_data ) {
	GtkCssProvider *css_provider = gtk_css_provider_new();
	buttStatePowerOff++;
	//printf("On: %s    buttStatePowerOff: %d\n\n",__FUNCTION__,buttStatePowerOff);
	buttonsPerformAction('P',buttStatePowerOff);
	if (buttStatePowerOff == 0) {
		gtk_button_set_label(button, "Pw Off");
		apply_css("res/buttPowOffDefault.css",buttonPoff); // Aplicar el CSS externo
		graphicSetBgColor('N');
	}
	else if( buttStatePowerOff == 1 ) {
		gtk_button_set_label(button, "Sure  ?");
		apply_css("res/buttPowOffFirst.css",buttonPoff); // Aplicar el CSS externo
		graphicSetBgColor('R');
	}
	else if (buttStatePowerOff == 2) {
		gtk_button_set_label(button, "OK   !!!");
		apply_css("res/buttPowOffSecond.css",buttonPoff); // Aplicar el CSS externo
		buttStatePowerOff = -1;
	}
	GtkStyleContext *context = gtk_widget_get_style_context(GTK_WIDGET(button));
	gtk_style_context_add_provider(context,GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
	g_object_unref(css_provider);
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void buttonClickedMessages(GtkButton *button, gpointer user_data)
{
	GtkCssProvider *css_provider = gtk_css_provider_new();
	if( buttStateMesseges ) {
		buttStateMesseges = 0;
		apply_css("res/buttMessOff.css",buttonMess); // Aplicar el CSS externo
	}
	else {
		buttStateMesseges = 1;
		apply_css("res/buttMessOn.css",buttonMess); // Aplicar el CSS externo
	}
	buttonsPerformAction('M',buttStateMesseges);
	//printf("On:%s  buttStateMesseges:%d \n\n\n",__FUNCTION__,buttStateMesseges);
	GtkStyleContext *context = gtk_widget_get_style_context(GTK_WIDGET(button));
	gtk_style_context_add_provider(context,GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
	g_object_unref(css_provider);
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void buttonClickedEmails(GtkButton *button, gpointer user_data)
{
	GtkCssProvider *css_provider = gtk_css_provider_new();
	if ( buttStateEmails ) {
		buttStateEmails   = 0;
		apply_css("res/buttMessOff.css",buttonEmail); // Aplicar el CSS externo
	}
	else {
		buttStateEmails   = 1;
		apply_css("res/buttMessOn.css",buttonEmail); // Aplicar el CSS externo
	}
	buttonsPerformAction('E',buttStateEmails);
	//printf("On:%s  buttStateEmails:%d\n\n\n",__FUNCTION__,buttStateEmails);
	GtkStyleContext *context = gtk_widget_get_style_context(GTK_WIDGET(button));
	gtk_style_context_add_provider(context,GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
	g_object_unref(css_provider);
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void graphicPrintAllScreen(void)
{
	#ifdef TEST_DINAMIC
	
		lkhjklhhkhkkhuihuiuihi
	
		if( graphicFlScreenRefresh == 0 ) return;
	
		TRACE1("\nON: %s\n\n",__FUNCTION__,ENA_PRINT_ALL_SCREEN);
		
		//GtkWidget *fixed_container;
		//GtkWidget *image;
		
		
		if( toogle_moving )
		{
			toogle_moving = 0;
			
			/*
			// Get the GtkFixed container
			fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, "ID_GTK_FIXED_MIO"));
			
			// Get the GtkImage widget
			image = GTK_WIDGET(gtk_builder_get_object(builder, "ID_WIFI_PIC"));
			
			 // Set the image file for the GtkImage widget
			gtk_image_set_from_file(GTK_IMAGE(image), "res/wi-fi_wireless40x40.png");
			
			// Reposition the image using gtk_fixed_move()
			gtk_fixed_move(GTK_FIXED(fixed_container), image, 302, 30);
			*/
			
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *) "wi-fi_wireless40x40.png", 302, 30);
			graphicSetLegendInLabel( (char *)"ID_LABEL_LATITUDE", (char *)"Latitude cero 000" ,0,0,0);
			graphicSetBgColor('Z');
		}
		else
		{
			toogle_moving = 1;
			
			/*
			// Get the GtkFixed container
			fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, "ID_GTK_FIXED_MIO"));
			
			// Get the GtkImage widget
			image = GTK_WIDGET(gtk_builder_get_object(builder, "ID_WIFI_PIC"));
			
			 // Set the image file for the GtkImage widget
			gtk_image_set_from_file(GTK_IMAGE(image), "res/wi-fi_wireless40x40.png");
			
			// Reposition the image using gtk_fixed_move()
			gtk_fixed_move(GTK_FIXED(fixed_container), image, 250, 20);
			*/
			
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *) "wi-fi_wireless40x40.png", 250, 20);
			graphicSetLegendInLabel( (char *)"ID_LABEL_LATITUDE", (char *)"Latitude uno 111" ,0,0,0);
			graphicSetBgColor('V');
		}
	#endif
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void graphicSetImageFromResToConainerXY(char * Container,char * ID_obj,char * nameFile, double x, double y)
{
	//char auxCh[64];
	GtkWidget *fixed_container;
	GtkWidget *image;
	
	// On: graphicSetImageFromResToConainerXY   Container: ID_GTK_FIXED_MIO     ID_obj: ID_WIFI_PIC   nameFile: wi-fi_wireless40x40.png     x: 302    y: 30
	//TRACE6("\nOn: %s   Container: %s     ID_obj: %s   nameFile: %s     x: %d    y: %d\n\n",__FUNCTION__,Container,ID_obj,nameFile,(int)x,(int)y,1);
	
	// Get the GtkFixed container
	fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, Container));
	
	// Get the GtkImage widget
	image = GTK_WIDGET(gtk_builder_get_object(builder, ID_obj));
	
	//sprintf(auxCh,"res/%s",nameFile);
	memset(graphicAuxBuff, 0, LEN_AUX_BUFF_GRAPH); // clear buffer
	sprintf(graphicAuxBuff,"res/%s",nameFile);
	
	 // Set the image file for the GtkImage widget
	//gtk_image_set_from_file(GTK_IMAGE(image), auxCh);
	gtk_image_set_from_file(GTK_IMAGE(image), graphicAuxBuff);
	
	// Reposition the image using gtk_fixed_move()
	gtk_fixed_move(GTK_FIXED(fixed_container), image, x, y);

	/*
	// Get the GtkFixed container
	fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, "ID_GTK_FIXED_MIO"));
	
	// Get the GtkImage widget
	image = GTK_WIDGET(gtk_builder_get_object(builder, "ID_WIFI_PIC"));
	
	 // Set the image file for the GtkImage widget
	gtk_image_set_from_file(GTK_IMAGE(image), "res/wi-fi_wireless40x40.png");
	
	// Reposition the image using gtk_fixed_move()
	gtk_fixed_move(GTK_FIXED(fixed_container), image, 250, 20); */
	
}
// --------------------------------------------------------------------------



// --------------------------------------------------------------------------
//   graphicSetLegendInLabel((char *)"ID_LABEL_LATITUDE", (char *)processAuxBuffer );


void graphicSetLegendInLabel(char * ID_obj, char * leyend , char EnaMove, char x, char y ) 
//void graphicSetLegendInLabel(char * ID_obj, char * leyend ) 
{
	GtkWidget *ptextGtW;
	// GObject* gtk_builder_get_object ( GtkBuilder* builder, const char* name ) format
	//TRACE3("\nOn: %s    ID_obj: %s   leyend: %s\n\n",__FUNCTION__,ID_obj,leyend,1);
	ptextGtW = GTK_WIDGET(gtk_builder_get_object(builder, ID_obj ));
	
	memset(graphicAuxBuff, 0, LEN_AUX_BUFF_GRAPH); // clear buffer
	sprintf(graphicAuxBuff,"<span foreground='red' weight='ultrabold' font_size='20480'> %s</span>",leyend); 
	gtk_label_set_markup(GTK_LABEL(ptextGtW),graphicAuxBuff);

	if ( EnaMove ) 	{
		// mueve el label a la nueva posicion	
		GtkWidget *labelGtkW;
		//labelSat = GTK_WIDGET(gtk_builder_get_object(builder, "ID_LABEL_NUMSAT"));
		labelGtkW = GTK_WIDGET(gtk_builder_get_object(builder, ID_obj));  // O ID do GtkLabel no Glade
		gtk_fixed_move(GTK_FIXED(fixed_container), labelGtkW, (gint)x, (gint)y);
		// end mueve el label a la nueva posicion		
	}

	//gtk_label_set_markup(GTK_LABEL(ptextGtW), "<span foreground='red'>¡Hola, Mundo!</span>");
	//gtk_label_set_text(GTK_LABEL(ptextGtW), leyend );
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
//gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbarV), 0.2);
//gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbarH), 0.55);
void graphicProgrBarOnlyValue(char vertOrHoriz, float value) {
	if      ( vertOrHoriz == 'V' ) gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbarV),value);
	else if	( vertOrHoriz == 'H' ) gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbarH),value);
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
/*
//   graphicSetProgressBar((char*)"ID_SPEED_GTK_PROGRESS_BAR", 0.25f,(char*)"progressbar.css");
void graphicSetProgressBar(char * ID_obj, float progreso, char * fileCss) {
	GtkProgressBar *progress_bar;
	GtkCssProvider *provider = gtk_css_provider_new();
	//GtkWidget *fixed_container;
	memset(graphicAuxBuff, 0, LEN_AUX_BUFF_GRAPH); // clear buffer
	sprintf(graphicAuxBuff,"res/%s",fileCss);
	gtk_css_provider_load_from_path(provider, graphicAuxBuff, NULL);
	
	gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),GTK_STYLE_PROVIDER(provider),GTK_STYLE_PROVIDER_PRIORITY_USER);
	progress_bar = GTK_PROGRESS_BAR(gtk_builder_get_object(builder, ID_obj));
	//fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, (char*)"ID_GTK_FIXED_MIO"));
	//fixed_container = GTK_WIDGET(gtk_builder_get_object(builder, (char*)"ID_GTK_FIXED_MIO"));
	//gtk_fixed_put(GTK_FIXED(fixed_container), ID_obj, 5, 280);
	//gtk_fixed_put(GTK_FIXED(fixed_container), progress_bar, 5, 280);  // Posición x=75, y=80
	gtk_progress_bar_set_fraction(progress_bar, progreso);
}
*/
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void graphicSetBgColor(char color) {
	GtkCssProvider *provider;
	GdkDisplay *display;
	GdkScreen *screen;
	
	if( color == 'Z' ) {
		// Crear un proveedor de CSS y cargar el archivo CSS
		provider = gtk_css_provider_new();
		gtk_css_provider_load_from_path(provider, "res/AriStyleAzul.css", NULL);
		
	}
	else if( color == 'V' ) {
		// Crear un proveedor de CSS y cargar el archivo CSS
		provider = gtk_css_provider_new();
		gtk_css_provider_load_from_path(provider, "res/AriStyleVerde.css", NULL);		
	}
	else if( color == 'N' ) {
		// Crear un proveedor de CSS y cargar el archivo CSS
		provider = gtk_css_provider_new();
		gtk_css_provider_load_from_path(provider, "res/AriStyleNegro.css", NULL);		
	}
	else if( color == 'R' ) {
		provider = gtk_css_provider_new();
		gtk_css_provider_load_from_path(provider, "res/AriStyleRed.css", NULL);
	}
	else {
		return;
	}
	
	// Obtener la pantalla y aplicar el estilo CSS
	display = gdk_display_get_default();
	screen = gdk_display_get_default_screen(display);
	gtk_style_context_add_provider_for_screen(screen, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

	// Aplicar la clase CSS al GtkWindow
	GtkStyleContext *context = gtk_widget_get_style_context(window);
	gtk_style_context_add_class(context, "window-background");
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void graphicHandler(void) {
	/*
	#ifdef DEVICE_TRIX_LCD
		if ( reqPutSenInScreen ) {
			reqPutSenInScreen = 0;
			#ifdef WITH_GRAPHIC_GTK
				graphicPutTheSensorInScreen();
			#endif
		}
		else if ( reqDelSenInScreen ) {
			reqDelSenInScreen = 0;
			#ifdef WITH_GRAPHIC_GTK
				graphicDelTheSensorInScreen();
			#endif
		}
		else if ( reqPutTrainsInScreen ) {
			reqPutTrainsInScreen = 0;
			graphicPutTrainsInScreen();
		}
	#endif */

	if(reqButtPowerOffNormal) {
		reqButtPowerOffNormal = 0;
		buttStatePowerOff = -1;
		buttonClickedPowerOff(GTK_BUTTON(buttonPoff), NULL);
	}
}
// --------------------------------------------------------------------------



#ifdef DEVICE_RASPI_TELEMETRIA
#ifdef WITH_GRAPHIC_GTK
/*
// --------------------------------------------------------------------------
void graphicWifiPic( char acction, int x, int y ) {
	if (acction == 1) {
		gtkWifiPoint = gtk_image_new_from_file("res/wi-fi_wireless40x40.png");
		gtk_layout_put(GTK_LAYOUT(layout), gtkWifiPoint, x, y);
	}
	else {
		gtk_widget_destroy (gtkWifiPoint);	
	}
	gtk_widget_show_all(window);
}
// --------------------------------------------------------------------------
*/
// --------------------------------------------------------------------------
void graphicText(void) {
	//textoGtW = gtk_label_new("Moshe Youtube");
	//gtk_container_add(GTK_CONTAINER(window),textoGtW);
}
// --------------------------------------------------------------------------
#endif
#endif

/*
// requests
// --------------------------------------------------------------------------
void graphicDeleteTheSensorInScrRequest(void) {
    reqDelSenInScreen = 1;
}
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
void graphicPutTheSensorInScrRequest(void) {
    reqPutSenInScreen = 1;
}
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
void graphicActivesTrainsInScrRequest(void) {
    reqPutTrainsInScreen = 1;
}
// --------------------------------------------------------------------------
*/

// --------------------------------------------------------------------------
void graphicReqButtPowerOffNormal(void) {
	reqButtPowerOffNormal = 1;
}
// --------------------------------------------------------------------------



// Graphic
// --------------------------------------------------------------------------
// ATENCION A EVENTO: "destroy" (evento que ocurre cuando cerramos la ventana con la X (Equis)
// Add close_window event watcher to tell our application loop we should stop
void close_window (void) {
	printf("On: %s Ari - window is closed\n\n\n",__FUNCTION__);
	application_running = FALSE;
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
void graphicExitWhileLoop(void) {
    application_running = false;
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
#ifdef WITH_GRAPHIC_GTK
GdkPixbuf *create_pixbuf(const gchar * filename) {
   GdkPixbuf *pixbuf;
   GError *error = NULL;
   pixbuf = gdk_pixbuf_new_from_file(filename, &error);
   if (!pixbuf) {
		fprintf(stderr, "%s\n", error->message);
      g_error_free(error);
   }
   return pixbuf;
}
#endif
// --------------------------------------------------------------------------


/*
// --------------------------------------------------------------------------
// ATENCION A EVENTO: g_timeout_add_seconds (cada 5 segundos entra aqui)
// Add timeout to make sure the application loop is unblocked once per second
static gboolean timeout (gpointer data) {
    static int stam = 1;
    stam = generalPorDos(stam);
    printf("timeout: %d \n",stam);
    system("date");
    return true;
}
// -------------------------------------------------------------------------- */


// ---------------------------------------------------------------------------
// Timer - Gtk
#ifdef WITH_GRAPHIC_GTK
// this function is called by the ISR (Interrupt timer) all TIME_BASE time.
static gboolean timerHandlerLoc ( gpointer data ) {
//static void timerHandlerLoc ( gpointer data ) {
//static void timerHandlerLoc ( gpointer data ) {

	/*
	static char locTimerTest = 0,count = 0;
	if(locTimerTest++ >= 15 ) 	{
		locTimerTest = 0;
		printf("On: timerHandlerLoc: %d\n",count++);
	} */

	timerHandler(); // for no graphics process
	return true;
}
#endif
// ---------------------------------------------------------------------------

// --------------------------------------------------------------------------
// Graphic Init
void graphicInit(void) 
{
    //reqPutSenInScreen = 0;
    //reqDelSenInScreen = 0;
    //reqPutTrainsInScreen = 0;
	graphicTimer = GetSystemTick();
}
// --------------------------------------------------------------------------

// --------------------------------------------------------------------------
// Init All Modules
void mainInitAllModules(void) {
    #ifdef WITH_GRAPHIC_GTK
        graphicInit();
    #endif
    timerInit();
    processInit();
    fileInit();
    simulationInit();
	posixShmInit();
    buttonsInit();
}
// --------------------------------------------------------------------------

