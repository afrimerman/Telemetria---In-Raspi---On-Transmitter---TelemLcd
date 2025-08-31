/*
 * processLcd.cpp
 *
 *
 *  Created on: Jun 13, 2022
 *      Author: userkubuntu
 *	g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.cpp -o graphicTrix
 *	g++ -c processLcd.cpp -o processLcd.o  */

#include "masterCommon.h"
#include "common.h"
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <glob.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <string>
#include <unistd.h>
#include "General.h"
#include "processLcd.h"
#include "graphicLcd.h"
#include "Timer.h"
#include "simulation.h"
#include "commFunctions.h"
#include "posixShm.h"


//#define ALTITUD_SIMULATION
//#define SPEED_SIMULATION

#define LOC_LIM_2 				256
#define LEN_AUX_BUFF_PROC		128
#define ENA_PROCESS_PRINT_A 	0
#define ENA_PROCESS_PRINT_B 	0
#define ENA_PROCESS_PRINT_H 	1


// local functions
void processStatesHandler(void);
void processSetState(char newSt);
void processSetStateDelayAndGoAfter( unsigned int TimeDelay, char stFuture);
//void processHandlWifiIcon(int minLimit,int steep);
void processHandlAllIcons(int minLimit,int steep);
void processHandlLatitud(void);
void processHandlLongitud(void);
void processHandlHMS(void);
void processHandlVoltage(void);
void processHandlAltitude(void);
void processHandlSpeed(void);
void processHandlArielPic(void);
void processHandNumSat(int x,int y);
void processHandlLinkQuality(void);
void processHandlDronIcon(void);
void processHandlUpdateFw(void);




// global vars
unsigned int processTimeTask,processTimerFunctional,processTopDelay;
char needUpdateGraphic;
char processLcdState,processLcdStPrev,processLcdStPrev2,processLcdStFut;
char processLcdGralToogle = 0;
char processAuxBuffer[LEN_AUX_BUFF_PROC];
//char timeDemoWifi = 0;


// ---------------------------------------------------------------------------
void processHandler(void) { // all 100 millisecond here  
    if ( CurrentTickDiff(processTimeTask) < TIME_100_mSEC  ) {
        return;
    }
    processTimeTask = GetSystemTick();	// set new actual global time
    processStatesHandler(); 			// here all 100 mS
}
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
void processStatesHandler(void) // here all 100 mS
{
    switch( processLcdState )
    {
        /////////////////////////////////////////////////////////////////////
        case ST_LCD_POWER_UP:
        {
			if( processLcdState != processLcdStPrev ) {
				processSetState(processLcdState);
				TRACE1("On Function: %s  ON STATE: ST_LCD_POWER_UP\n",__FUNCTION__,ENA_PROCESS_PRINT_A);
			}

			#ifdef DEVICE_RASPI_TELEMETRIA
				//#ifdef TELEM_GRAPH_DEBUG 
					//graphicWifiPic(1,LCD_MAX_X-50,10);
					//processSetState(ST_LCD_TEST_MODE);
					processSetState(ST_LCD_IN_NORMAL_RUNNING_MODE);
				//#endif
			#endif
        }
        break;
        /////////////////////////////////////////////////////////////////////
        
        /////////////////////////////////////////////////////////////////////
        case ST_LCD_TEST_MODE:
        {
			if( processLcdState != processLcdStPrev ) {
				processSetState(processLcdState);
				TRACE2("On Function: %s  ON STATE: ST_LCD_TEST_MODE  processLcdGralToogle: %d\n",__FUNCTION__,processLcdGralToogle,ENA_PROCESS_PRINT_A);
			}
			
			if( processLcdGralToogle )
			{
				processLcdGralToogle = 0;
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *) "wifiVerde30x30.png", 302, 30);
				graphicSetLegendInLabel( (char *)"ID_LABEL_LATITUDE", (char *)"Lat dinamicamente cero 000" ,0,0,0);
				graphicSetLegendInLabel( (char *)"ID_LABEL_LONGITUDE",(char *)"Lon dinamicamente cero 000" ,0,0,0);
				graphicSetBgColor('Z');
			}
			else
			{
				processLcdGralToogle = 1;
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *) "wifiVerde30x30.png", 250, 20);
				graphicSetLegendInLabel( (char *)"ID_LABEL_LATITUDE", (char *)"Lat dinamicamente uno 111" ,0,0,0);
				graphicSetLegendInLabel( (char *)"ID_LABEL_LONGITUDE",(char *)"Lon dinamicamente uno 111" ,0,0,0);
				graphicSetBgColor('V');
			}
		
			processSetStateDelayAndGoAfter( TIME_400_mSEC, ST_LCD_TEST_MODE);
        }
        break;
        /////////////////////////////////////////////////////////////////////
		
        /////////////////////////////////////////////////////////////////////
        case ST_LCD_IN_SIMULATION_MODE:
        {
			if( processLcdState != processLcdStPrev ) {
				processSetState(processLcdState);
				TRACE1("On Function: %s  ON STATE: ST_LCD_IN_SIMULATION_MODE\n",__FUNCTION__,ENA_PROCESS_PRINT_A);
			}
			
			#ifdef DEVICE_RASPI_TELEMETRIA
				//processHandlAllIcons(10,5);
				//processHandlAllIcons(LCD_MAX_X-55,1);
				//graphicText();
				//processSetState(ST_LCD_IN_NORMAL_RUNNING_MODE);
			#endif
        }
        break;
        /////////////////////////////////////////////////////////////////////
		
		
        /////////////////////////////////////////////////////////////////////
        case ST_LCD_IN_NORMAL_RUNNING_MODE: // here all 100 mS
        {
			if( processLcdState != processLcdStPrev ) {
				processSetState(processLcdState);
				TRACE1("On Function: %s  ON STATE: ST_LCD_IN_NORMAL_RUNNING_MODE\n",__FUNCTION__,ENA_PROCESS_PRINT_A);
			}
			processHandlHMS();
			processHandlAllIcons(LCD_MAX_X-52,1);
			processHandlLatitud();
			processHandlLongitud();
			processHandlVoltage();
			processHandlAltitude();
			processHandlSpeed();
			processHandlArielPic();
			processHandlLinkQuality();
			processHandlDronIcon();
			processHandlUpdateFw();
        }
        break;
        /////////////////////////////////////////////////////////////////////

        /////////////////////////////////////////////////////////////////////
        case ST_LCD_REFRESHING_DINAMICS_ELEMENTS:
        {
			if( !needUpdateGraphic )
			{
				if( simulationStatusGet() ) {
					processSetState(ST_LCD_IN_SIMULATION_MODE);
				}
				else {
					processSetState(ST_LCD_IN_NORMAL_RUNNING_MODE);
				}   
			}
        }
        break;
        /////////////////////////////////////////////////////////////////////
        
        /////////////////////////////////////////////////////////////////////
        case ST_LCD_DELAY_AND_GO_AFTER: {
			if( processLcdState != processLcdStPrev ) {
				processSetState(processLcdState);
				//TRACE1("On Function: %s  ON STATE: ST_LCD_DELAY_AND_GO_AFTER\n",__FUNCTION__,ENA_PROCESS_PRINT_A);
			}
			if ( CurrentTickDiff(processTimerFunctional) >= processTopDelay  ) {
				processSetState(processLcdStFut);
			}
        }
        break;
        /////////////////////////////////////////////////////////////////////

        /////////////////////////////////////////////////////////////////////
        default:
        break;
        /////////////////////////////////////////////////////////////////////
    }
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processSetStateDelayAndGoAfter( unsigned int TimeDelay, char stFuture) {
	processLcdStFut = stFuture;
	processTopDelay = TimeDelay;
	processLcdState = ST_LCD_DELAY_AND_GO_AFTER;
	processTimerFunctional = GetSystemTick(); }
// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
void processHandlHMS(void) {
	char hms[3];
	char hr[3];
	char mi[3];
	char se[3];
	
	static char hmsPrev[3] = {6,6,6};
	// ID_LABEL_HMS
	posixGetHMS(hms);
	if( hms[0] == hmsPrev[0] && hms[1] == hmsPrev[1] && hms[2] == hmsPrev[2] ) return;
	hmsPrev[0] = hms[0];
	hmsPrev[1] = hms[1];
	hmsPrev[2] = hms[2];
	
	if( hms[0] < 10 ) {
		hr[0] = '0';
		hr[1] = hms[0] + '0';
	}
	else {
		sprintf(hr,"%d",hms[0]);
	}
	hr[2] = 0;


	if( hms[1] < 10 ) {
		mi[0] = '0';
		mi[1] = hms[1] + '0';
	}
	else {
		sprintf(mi,"%d",hms[1]);
	}
	mi[2] = 0;


	if( hms[2] < 10 ) {
		se[0] = '0';
		se[1] = hms[2] + '0';
	}
	else {
		sprintf(se,"%d",hms[2]);
	}
	se[2] = 0;

	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	sprintf(processAuxBuffer,"%s:%s:%s",hr,mi,se);
	processAuxBuffer[8] = 0;
	//TRACE2("On:%s  HMS: %s\n",__FUNCTION__,processAuxBuffer,ENA_PROCESS_PRINT_H);
	graphicSetLegendInLabel( (char *)"ID_LABEL_HMS", (char *)processAuxBuffer ,0,0,0);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processHandlLatitud(void) {
	static long prevAuxLong = 123456l;
	long auxLong;
	double auxDouble;
	auxLong = posixGetLat();
	if( auxLong == prevAuxLong ) return; // si son iguales no hay necesidad de imprimir
	prevAuxLong = auxLong;
	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	TRACE2("On:%s  Latitud_integer: %ld\n",__FUNCTION__,auxLong,ENA_PROCESS_PRINT_B);
	auxDouble = auxLong / 10000000.0;
	//TRACE2("On:%s  Latitud_f: %lf\n",__FUNCTION__,auxDouble,ENA_PROCESS_PRINT_B);
	TRACE2("On:%s  Latitud_double: %.7f\n",__FUNCTION__,auxDouble,ENA_PROCESS_PRINT_B);
	sprintf(processAuxBuffer,"Latitud:    %.7f",auxDouble);
	graphicSetLegendInLabel( (char *)"ID_LABEL_LATITUDE", (char *)processAuxBuffer ,0,0,0);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processHandlLongitud(void) {
	static long prevAuxLong = 123456l;
	long auxLong;
	double auxDouble;
	auxLong = posixGetLon();
	if( auxLong == prevAuxLong ) return;
	prevAuxLong = auxLong;
	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	TRACE2("On:%s  Longitud_d: %ld\n",__FUNCTION__,auxLong,ENA_PROCESS_PRINT_B);
	auxDouble = auxLong / 10000000.0;
	TRACE2("On:%s  Longitud_f: %.7f\n",__FUNCTION__,auxDouble,ENA_PROCESS_PRINT_B);
	sprintf(processAuxBuffer,"Longitud: %.7f",auxDouble);
	graphicSetLegendInLabel( (char *)"ID_LABEL_LONGITUDE",(char *)processAuxBuffer ,0,0,0);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processHandlVoltage(void) {
	static float prevFVoltage = 99.98;
	float auxFVoltage;
	auxFVoltage = posixGetBatteryFloat();
	//auxFVoltage = 12.272;
	if ( auxFVoltage == prevFVoltage ) return;
	prevFVoltage = auxFVoltage;
	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	sprintf(processAuxBuffer,"Votage Dron: %.1f Volts",auxFVoltage);
	graphicSetLegendInLabel( (char *)"ID_LABEL_VOLTAGE",(char *)processAuxBuffer ,0,0,0);
}
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
void processHandlLinkQuality(void) {
	static int prevLinkQ = 22;
	int actLinkQ;
	actLinkQ = posixGetLinkQuality();
	//actLinkQ = 77;
	if ( actLinkQ == prevLinkQ ) return;
	prevLinkQ = actLinkQ;
	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	sprintf(processAuxBuffer,"Link Q: %3d",(int)actLinkQ);
	graphicSetLegendInLabel( (char *)"ID_LABEL_LINK_Q",(char *)processAuxBuffer ,0,0,0);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processHandlAltitude(void) {
	static int prevAltitude     = 1099;
	static int prevMaxAltitude  = 1111;
	int auxAlt,auxMaxAlt;
	float toProgress = 0.5;

	auxAlt    = posixGetAltitude();
	auxMaxAlt = posixGetMaxAltitude();

	if ( (auxAlt == prevAltitude ) && (auxMaxAlt == prevMaxAltitude ) ) return;

	prevAltitude    = auxAlt;
	prevMaxAltitude = auxMaxAlt;

	// progress  bar
	toProgress = auxAlt / 10.0;
	if( toProgress > 1.0 )       toProgress = 1.0;
	else if ( toProgress < 0.0 ) toProgress = 0.0;

	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	sprintf(processAuxBuffer,"Alt: %d  Max: %d  Mtr",auxAlt,auxMaxAlt);
	graphicSetLegendInLabel( (char *)"ID_LABEL_ALTITUDE",(char *)processAuxBuffer ,0,0,0);
	graphicProgrBarOnlyValue('V', toProgress);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
/*
void processHandlAltitude(void) {
	static int prevAltitude = 1099;
	static int maxAltitude  = 0;
	float toProgress = 0.5;
	
	#ifdef ALTITUD_SIMULATION
		static char timeAltCount = 0;
		static char altToogleDir = 0;
		static int auxAlt = 0;
		if( timeAltCount++ > 9 )
		{
			timeAltCount = 0;
			
			if( altToogleDir == 0 )
			{
				auxAlt = auxAlt + 1;
				if( auxAlt >= 15) {
					altToogleDir = 1;
				}
			}
			else
			{
				auxAlt = auxAlt - 1;
				if( auxAlt <= 1) {
					altToogleDir = 0;
				}
			}
			toProgress = auxAlt / 15.0;
		}
	#else
		int auxAlt;
		auxAlt = posixGetAltitude() - posixGetMinAltitude();
		toProgress = auxAlt / 10.0;
	#endif


	if( toProgress > 1.0 )       toProgress = 1.0;
	else if ( toProgress < 0.0 ) toProgress = 0.0;
	
	if ( auxAlt == prevAltitude ) return;
	prevAltitude = auxAlt;
	if( prevAltitude > maxAltitude ) maxAltitude = prevAltitude;
	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	//sprintf(processAuxBuffer,"Altitude: %d Meters",auxAlt);
	sprintf(processAuxBuffer,"Alt: %d  Max: %d  Mtr",auxAlt,maxAltitude);
	graphicSetLegendInLabel( (char *)"ID_LABEL_ALTITUDE",(char *)processAuxBuffer ,0,0,0);
	//graphicSetProgressBar((char*)"ID_ALTITUDE_GTK_PROGRESS_BAR", toProgress,(char*)"progressbar.css");
	graphicProgrBarOnlyValue('V', toProgress);
}
*/
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------

#define SPEED_DELTA_SIM  3
void processHandlSpeed(void) {
	static char prevSpeedG = 120;
	float toProgress = 0.5;
	
	#ifdef SPEED_SIMULATION
		static char timeSpeedCount = 0;
		static char speedToogleDir = 0;
		static char auxSpeedG = 0;

		if( timeSpeedCount++ > 5 )
		{
			timeSpeedCount = 0;
			if( speedToogleDir == 0 )
			{
				auxSpeedG = auxSpeedG + SPEED_DELTA_SIM;
				if( auxSpeedG >= 30) {
					speedToogleDir = 1;
				}
			}
			else
			{
				auxSpeedG = auxSpeedG - SPEED_DELTA_SIM;
				if( auxSpeedG < SPEED_DELTA_SIM) {
					speedToogleDir = 0;
				}
			}
			toProgress = auxSpeedG / 30.0;
		}
	#else
		char auxSpeedG;
		auxSpeedG = posixGetGroundSpeed();
		toProgress = auxSpeedG / 30.0;
	#endif	
	
	if ( auxSpeedG == prevSpeedG ) return;
	prevSpeedG = auxSpeedG;

	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	sprintf(processAuxBuffer,"Gnd Sp: %d  Max Sp: %d Km/h",auxSpeedG,posixGetMaxGroundSpeed());
	graphicSetLegendInLabel( (char *)"ID_LABEL_SPEED",(char *)processAuxBuffer ,0,0,0);
	//graphicSetProgressBar((char*)"ID_SPEED_GTK_PROGRESS_BAR", toProgress,(char*)"progressbar.css");
	graphicProgrBarOnlyValue('H', toProgress);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// here all 100 mS
void processHandlAllIcons(int minLimit,int steep) {
	static char direction = 0;
	static int xdin = LCD_MAX_X-32;
	static char timeDemoWifi = 0;
	static char timeColorONegro = 0;
	static char toogleColorOnegro = 0;
	
	//TRACE1("On:%s\n",__FUNCTION__,ENA_PROCESS_PRINT_A);
	
	////////////////////////////////////////////////////////////////
	// para lograr la blinkada segun la variable "toogleColorOnegro"
	// Color o Negro
	if( timeColorONegro++ > 7 ) {
		timeColorONegro = 0;
		if( toogleColorOnegro ) {
			toogleColorOnegro = 0;
		}
		else {
			toogleColorOnegro = 1;
		}
	}
	////////////////////////////////////////////////////////////////
	
	////////////////////////////////////////////////////////////////
	// calcula el desplazamiento horizontal, el va y vuelve
	if( timeDemoWifi++ >= 1 )
	{
		timeDemoWifi = 0;
		
		if( direction ) {
			xdin = xdin + steep;
			if( xdin >= (LCD_MAX_X-32) ) {
				direction = 0;
			}
		}
		else {
			xdin = xdin - steep;
			if(xdin < minLimit) {
				direction = 1;
			}
		}
		
		
		//graphicSetImageFromResToConainerXY(char * Container,char * ID_obj,char * nameFile, double x, double y)
	  
		// ------------------------
		// Gps icon behaviour
		if( posixGetGpsValidDron() )
			graphicSetImageFromResToConainerXY((char *)"ID_GTK_FIXED_MIO",(char *)"ID_GPS_PIC",(char *)"satelite30x30.png", xdin,2);
		else
			graphicSetImageFromResToConainerXY((char *)"ID_GTK_FIXED_MIO",(char *)"ID_GPS_PIC",(char *)"satelite30x30GrayScale.png",xdin,2);
		// ------------------------

		// ------------------------
		// wifi icon behaviour
		if ( FlGetwifiConnectedDron() || posixFlwifiConnectedRaspiGet() ) {
			// icono verde
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *)"wifiVerde30x30.png", xdin-32,2);
		}
		else if ( FlGetTrySendEmailDron() || FlGetTrySendTelegramAppDron() || FlGetTrySendWhatsAppDron() || posixFlTrySendEmailRaspiGet() || posixFlTrySendWhatsAppRaspiGet() )
		{	// icono verde titilando
			if( toogleColorOnegro ) {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *)"wifiVerde30x30.png", xdin-32,2);
			}
			else {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *)"negro30x30.png", xdin-32,2);
			}
		}
		else {
			// icono gris 
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WIFI_PIC",(char *)"wifiVerde30x30GrayScale.png", xdin-32,2);
		}
		// ------------------------


		// ------------------------
		// whatsapp icon behaviour
		if ( FlGetSendedWhatsAppDron() || posixFlSendedWhatsAppRaspiGet() ) {
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WHATSAPP_PIC",(char *)  "whp30x30.png", xdin-64,2);
		}
		else if ( FlGetTrySendWhatsAppDron() || posixFlTrySendWhatsAppRaspiGet() ) {
			// titilando
			if( toogleColorOnegro ) {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WHATSAPP_PIC",(char *)  "whp30x30.png", xdin-64,2);
			}
			else {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WHATSAPP_PIC",(char *)  "negro30x30.png", xdin-64,2);
			}
		}
		else {
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_WHATSAPP_PIC",(char *)  "whp30x30GrayScale.png", xdin-64,2);	
		}
		// ------------------------




		// ------------------------
		// email icon behaviour
		if ( FlGetSendedEmailDron() || posixFlSendedEmailRaspiGet() ) {
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_EMAIL_PIC",(char *)"arrobaNaranja30x30.jpg", xdin-96,2);
		}
		else if ( FlGetTrySendEmailDron() || posixFlTrySendEmailRaspiGet() ) {
			if( toogleColorOnegro ) {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_EMAIL_PIC",(char *)"arrobaNaranja30x30.jpg", xdin-96,2);
			}
			else {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_EMAIL_PIC",(char *)"negro30x30.png", xdin-96,2);
			}
		}
		else {
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_EMAIL_PIC",(char *)"arrobaNaranja30x30GrayScale.jpg", xdin-96,2);
		}
		// ------------------------


		// ------------------------
		// Telegram icon behaviour
		if ( FlGetSendedTelegramAppDron() ) {
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_TELEGRAM_PIC",(char *)  "Telegram-featured30x30.png", xdin-128,2);
		}
		else if ( FlGetTrySendTelegramAppDron() ) {
			// titilando
			if( toogleColorOnegro ) {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_TELEGRAM_PIC",(char *)  "Telegram-featured30x30.png", xdin-128,2);
			}
			else {
				graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_TELEGRAM_PIC",(char *)  "negro30x30.png", xdin-128,2);
			}
		}
		else {
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_TELEGRAM_PIC",(char *)  "Telegram-featured30x30GrayScale.png", xdin-128,2);	
		}
		// ------------------------

		// ------------------------
		processHandNumSat(xdin-290,5);
		// ------------------------
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processHandNumSat(int x,int y) {
	memset(processAuxBuffer, 0, LEN_AUX_BUFF_PROC); // clear buffer
	sprintf(processAuxBuffer,"Num Sat:%d",(int)posixGetNumSat());
	graphicSetLegendInLabel( (char *)"ID_LABEL_NUMSAT",(char *)processAuxBuffer ,1,x,y);	
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// desplazamiento X --> [153,183]
#define xCuad_Interval 	1
//#define yCuad_pos		253	// original
#define yCuad_pos		240
void processHandlDronIcon(void) {
	static unsigned char kivun = 0, xCuad = 153;

	if( kivun == 0 ) // foword
	{
		xCuad = xCuad + xCuad_Interval;
		if( xCuad >= 183 )
		{
			xCuad = 183;
			kivun = 1;
		}
	}
	else
	{
		xCuad = xCuad - xCuad_Interval;
		if( xCuad <= 153 )
		{
			xCuad = 153;
			kivun = 0;
		}
	}

	if(posixDronLinkedReq()) {
      if( posixFlightDeviceGet() ==  FLIGHT_DEVICE_TRICOPTER)
      {
         graphicSetImageFromResToConainerXY((char *)"ID_GTK_FIXED_MIO",(char *)"ID_DRON_PIC",(char *)"tricVerdeRec30x30.jpeg",xCuad,yCuad_pos);
      }
      else
      {
         graphicSetImageFromResToConainerXY((char *)"ID_GTK_FIXED_MIO",(char *)"ID_DRON_PIC",(char *)"cuadNaranja30x30.jpg",xCuad,yCuad_pos);
      }
	}
	else {
		graphicSetImageFromResToConainerXY((char *)"ID_GTK_FIXED_MIO",(char *)"ID_DRON_PIC",(char *)"negro30x30.png",xCuad,yCuad_pos);
	}

}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// All 100 mS here
void processHandlUpdateFw(void) {
	static char timeTitile = 0;
	static char toogle     = 1;

	if( posixFlFirmwareInProgressGet() || toogle == 0 ) {
		if(timeTitile++ > 1) {
			timeTitile = 0;
			if( toogle ) {
				toogle = 0;
				graphicSetLegendInLabel( (char *)"ID_LABEL_FW",(char *)"FW" ,0,0,0);
				graphicSetLegendInLabel( (char *)"ID_LABEL_UPD",(char *)"UPD" ,0,0,0);
			}
			else {
				toogle = 1;
				graphicSetLegendInLabel( (char *)"ID_LABEL_FW",(char *)"  " ,0,0,0);
				graphicSetLegendInLabel( (char *)"ID_LABEL_UPD",(char *)"   " ,0,0,0);
			}
		}
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processHandlArielPic(void) {
	static char timeArielPic = 0;
	static char toogleAriPic = 0;
	if( timeArielPic++ >= 10 ) {
		timeArielPic = 0;
		if( toogleAriPic ) {
			toogleAriPic = 0;
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_ARIEL_PIC",(char *)"negro70x70.png", 390,47);
		}	
		else {
			toogleAriPic = 1;
			graphicSetImageFromResToConainerXY((char *) "ID_GTK_FIXED_MIO",(char *) "ID_ARIEL_PIC",(char *)"Ariel70x70.png", 390,47);
		}			
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processSetState(char newSt) {
    processLcdStPrev2 = processLcdStPrev;
    processLcdStPrev  = processLcdState;
    processLcdState   = newSt;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void processInit(void) {
	processSetState(ST_LCD_NOTHING);
	processSetState(ST_LCD_POWER_UP);
	//processSetState(ST_LCD_NOTHING);
	processLcdStFut = ST_LCD_POWER_UP;
    processTimeTask = GetSystemTick() - TIME_3_SEC;
}
// ---------------------------------------------------------------------------
