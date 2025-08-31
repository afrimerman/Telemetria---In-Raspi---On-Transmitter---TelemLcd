/*
	* posixShm.cpp
	*
	*  Created on: Jun 22, 2022
	*  Author: Ariel F
	g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` simulation.cpp -o simulation.o
	g++ -c simulation.cpp -o simulation.o
*/

#include "masterCommon.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h> 
#include <glob.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <chrono>
#include <ctime>
#include <errno.h>

#include "simulation.h"
#include "General.h"
#include "file.h"
#include "Timer.h"
#include "processLcd.h"
#include "graphicLcd.h"
#include "posixShm.h"


#define LEN_DATA_SH_FROM_LCD_TO_BLAIN	16
#define LEN_SHM_FULL_COMMANDF			256
#define LEN_DATA_TO_SHM					256
#define ENA_POSIX_PRN_A 				0
#define ENA_POSIX_PRN_B 				0
#define ENA_POSIX_PRN_C 				0
#define ENA_POSIX_PRN_D 				0

//#define MESS_DATA_RECEIVED_PRN


//#define MESS_DATA_RECEIVED_PRN_A // ok
//#define MESS_DATA_RECEIVED_PRN_B // ok
//#define MESS_DATA_RECEIVED_PRN_C // ok
//#define MESS_DATA_RECEIVED_PRN_D // ok
//#define MESS_DATA_RECEIVED_PRN_G // ok
//#define MESS_DATA_RECEIVED_PRN_Q // ok
//#define MESS_DATA_RECEIVED_PRN_ADC


#if 0

#define MESS_DATA_RECEIVED_PRN_A // ok
#define MESS_DATA_RECEIVED_PRN_B // ok
#define MESS_DATA_RECEIVED_PRN_C // ok
#define MESS_DATA_RECEIVED_PRN_D // ok
#define MESS_DATA_RECEIVED_PRN_G // ok
#define MESS_DATA_RECEIVED_PRN_Q // ok
#define MESS_DATA_RECEIVED_PRN_ADC

#endif





#define SMOBJ_NAME_TELEMETRIA  "/telemetriaShare"

#define myAlpha 0.3

// local functions
void posixReadFromShm(void);
void posixParseData(void);
void uartHandlerMess(void);

// global vars
unsigned int posixShmCommanBF;
unsigned int posixShmTimePeriodical;
unsigned char posIxReadData[256];
unsigned char RxBuff[10];
unsigned char ADC[3];
float AuxFloat;
int Vbat,VbatAlpha,VRec,LinkQual,VbatAct,VbatPrev;
float vBatFloat;



long TmplActLat,TmplActLon;
long lActLat,lActLon;
unsigned char LatByte[4];
unsigned char LonByte[4];
long lPrevLat,lPrevLon;
int Altitude,MinAltitude = 999999;
int MaxAltitude = 0;
int maxAltitude  = 0;
unsigned char ValidGpsPoint;

char serialHouer;
char serialMinutes;
char serialSeconds;
char NumSats = 0;
char Ground_Speed = 0;
char flightDevice = 0x22;
char Ground_MaxSpeed = 0;




// vars Dron  in mess D
char FlTrySendWhatsAppDron = 0;      // FlGetTrySendWhatsAppDron();
char FlSendedWhatsAppDron  = 0;      // FlGetSendedWhatsAppDron();
char FlEmailStatusActivedDron    = 0;// posixFlEmailStatusActivedDronGet();
char FlMessagesStatusActivedDron = 0;// posixFlMessagesStatusActivedDronGet();
char FlFirmwareInProgress        = 0;// posixFlFirmwareInProgressGet();

// vars Dron  in mess C
char FlSendLowBettery;
char FlRthActive;
char gpsValid = 0;				// posixGetGpsValidDron();
char FlwifiConnected = 0;		// FlGetwifiConnectedDron();
char FlTrySendEmailDron = 0;	// FlGetTrySendEmailDron();
char FlTrySendTelegram = 0;		// FlGetTrySendTelegramAppDron();
char FlSendedEmailDron  = 0;	// FlGetSendedEmailDron();
char FlSendedTelegram = 0;		// FlGetSendedTelegramAppDron();

//char FlMailWasSent = 0;	// no se si se usa
//char FlTelegramWasSent = 0;

// vars Raspi  in mess G
char FlSendedEmailRaspi     = 0; // char posixFlSendedEmailRaspiGet();
char FlTrySendEmailRaspi    = 0; // char posixFlTrySendEmailRaspiGet();
char FlSendedWhatsAppRaspi  = 0; // char posixFlSendedWhatsAppRaspiGet();
char FlTrySendWhatsAppRaspi = 0; //	char posixFlTrySendWhatsAppRaspiGet();
char FlSendedTelegramRaspi  = 0; // char posixFlSendedTelegramRaspiGet();
char FlTrySendTelegramRaspi = 0; // char posixFlTrySendTelegramRaspiGet();
char FlwifiConnectedRaspi   = 0; // char posixFlwifiConnectedRaspiGet();
char FlDronLinked           = 0; //	char posixDronLinkedReq();




union long_union {
   long lword;
   unsigned char  byte[4];
   float fdata;
}longUnion1,longUnion2;


// ---------------------------------------------------------------------------
void posixShmHandler(void) 
{
	if ( CurrentTickDiff(posixShmTimePeriodical ) >= TIME_1_SEC  ) {
		posixShmTimePeriodical = GetSystemTick();
		
		TRACE1("On: %s\n",__FUNCTION__,ENA_POSIX_PRN_A);
		posixReadFromShm();  // leer mensaje de la share memory
		posixParseData();
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Recibo un tren de caracteres como este:
// 04134154E0081304041342710EC014040413430495010000619654AC00000000
// Trensformarlo en Mensajes para enviarlos a la funcion uartHandlerMess(), alli hacer el parse (sin enviar por uart)
// En la funcion posixParseData()

void posixParseData(void)
{
	static int countData = 0;
	unsigned char * pDataShm;
	short i;
	char aux[3];
	int auxInt;
	
	#if ENA_POSIX_PRN_C == 1
		system("clear");
	#endif
	
	//On: posixParseData   Data: 04134154E0081304041342710EC014040413430495010000619654AC00000000
	//On: posixParseData   Data: 04134154E0081304041342710EC014040413430495010000619654AC00000000
	//On: posixParseData   Data: 
	// 0413 41 54E0081304  anteponer 0xFD 
	// 0413 42 710EC01404      "
	// 0413 43 0495010000      "
	// 6196 54 AC00000000  anteponer 0xFE  
	
	TRACE3("%3d) On: %s   Data: %s\n",countData++,__FUNCTION__,posIxReadData,ENA_POSIX_PRN_C);
	
	// poiter to shm data
	pDataShm = posIxReadData;
	
	// ------------------------------------------
	
	// Buiding mess A 
	RxBuff[0] = 0xFD;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	
	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();
	
	// ------------------------------------------
	
	// Buiding mess B
	RxBuff[0] = 0xFD;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	
	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();

	// ------------------------------------------

	// Buiding mess C
	RxBuff[0] = 0xFD;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	
	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();
	
	// ------------------------------------------

	// Buiding mess ADC
	RxBuff[0] = 0xFE;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	
	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();

	// ------------------------------------------	

	// Buiding mess D
	RxBuff[0] = 0xFD;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	
	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();
	// ------------------------------------------

	// Buiding mess G
	RxBuff[0] = 0xFD;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);

	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();

	// ------------------------------------------

	// Buiding mess Q
	RxBuff[0] = 0xFD;
	for( i=0; i < 8 ;i++ )
	{
		aux[0] = *pDataShm++;
		aux[1] = *pDataShm++;
		aux[2] = 0;
		sscanf(aux,"%x",&auxInt); // int sscanf(const char *str, const char *format, ...)
		auxInt = auxInt & 0xFF;
		RxBuff[i+1] = auxInt;
	}
	TRACE0("\n",ENA_POSIX_PRN_C);

	for( i=0; i < 9 ;i++ ) {
		TRACE1("%X ", RxBuff[i],ENA_POSIX_PRN_C);
	}
	TRACE0("\n",ENA_POSIX_PRN_C);
	uartHandlerMess();

	// ------------------------------------------



}
// ---------------------------------------------------------------------------

// -------------------------------------------------------------------------
void uartHandlerMess(void) 
{
	/*

	int i;
	printf("\n\nRxBuff[10]\n");
	for( i=0;i<10;i++ ) {
		if(RxBuff[i] > 0xF)
			printf("[%d]=0x%X  %c\n",i,RxBuff[i],RxBuff[i]);
		else
			printf("[%d]=0x0%X  %c\n",i,RxBuff[i],RxBuff[i]);
	}
	printf("\n\n");

	*/
	
	if( RxBuff[0] == 0xFE ) // analog message
	{
		ADC[0] = RxBuff[1];
		ADC[1] = RxBuff[2];
		ADC[2] = RxBuff[3];
		AuxFloat = ADC[0] * 3300.0 / 255.0;
		VRec = (int)AuxFloat;

		//AuxFloat = ADC[1] * 11060.0 / 152.0;
		AuxFloat = ADC[1] * 10331.8 / 124.0;
		vBatFloat = AuxFloat / 1000.0;
		Vbat = (int)AuxFloat;

		LinkQual = (int)ADC[2];

		//   Y(n) = X(n) . Alfa  + (1-Alfa)    . Y(n-1)
		AuxFloat  = Vbat * myAlpha + (1 - myAlpha) * VbatAlpha;
		VbatAlpha = (int)AuxFloat;
		//NewFeMessageArraive = 1;

		#ifdef MESS_DATA_RECEIVED_PRN_ADC
			printf("\nADC) LinkQ: %d   Vbat: %d   VbatAlpha: %d   vBatFloat: %f  ADC[0]: %d  ADC[1]: %d\n",LinkQual,Vbat,VbatAlpha,vBatFloat,(int)ADC[0],(int)ADC[1]);
			fflush(stdout);
		#endif
	}
	//                               0  1  2  3  4  5  6  7  8  9
	else if( RxBuff[0] == 0xFD ) // FD 04 13 53 74 61 6D 00 00 7E
	{
		// for custom messages (use RX(inverted) in the receiver)
		// Ejemplo Data type 'C'
		// 43   03     01 94  4E 0A  // len 6
		// 'C'  Flags  404    Availb // len 6
		// FD 04 13 43 04 94 91 00 00 7E
		// 'C' - MESSAGE
		if( RxBuff[3] == 0x43 )       // 'C' = 0x43
		{
			if(RxBuff[4] & 1)    FlSendLowBettery = 1;		// bit 0
			else                 FlSendLowBettery = 0;      // bit 0
			if(RxBuff[4] & 2)    FlRthActive = 1;           // bit 1
			else                 FlRthActive = 0;           // bit 1
			if(RxBuff[4] & 4)    gpsValid = 1;              // bit 2
			else                 gpsValid = 0;              // bit 2
			if(RxBuff[4] & 8)    FlwifiConnected = 1;       // bit 3
			else                 FlwifiConnected = 0;       // bit 3
			if(RxBuff[4] & 0x10) FlTrySendEmailDron = 1;    // bit 4
			else                 FlTrySendEmailDron = 0;    // bit 4
			if(RxBuff[4] & 0x20) FlTrySendTelegram = 1;     // bit 5
			else                 FlTrySendTelegram = 0;     // bit 5
			if(RxBuff[4] & 0x40) FlSendedEmailDron = 1;     // bit 6
			else                 FlSendedEmailDron = 0;     // bit 6
			if(RxBuff[4] & 0x80) FlSendedTelegram = 1;      // bit 7
			else                 FlSendedTelegram = 0;      // bit 7

			if( gpsValid ) {
				Altitude     = RxBuff[5];
				MaxAltitude  = RxBuff[6];
				NumSats      = (char)RxBuff[7];
				//Ground_Speed = (char)RxBuff[8];
			}


			#ifdef MESS_DATA_RECEIVED_PRN_C
			{
				system("clear");
				static short stamCountC = 0;
				stamCountC++;
				printf("C)  Mess Count:           %d\n",stamCountC);
				printf("   [0]FlSendLowBettery:   %d\n",FlSendLowBettery);
				printf("   [1]FlRthActive:        %d\n",FlRthActive);
				printf("   [2]gpsValid:           %d\n",gpsValid);
				printf("   [3]FlwifiConnected:    %d\n",FlwifiConnected);
				printf("   [4]FlTrySendEmailDron: %d\n",FlTrySendEmailDron);
				printf("   [5]FlTrySendTelegram:  %d\n",FlTrySendTelegram);
				printf("   [6]FlSendedEmailDron:  %d\n",FlSendedEmailDron);
				printf("   [7]FlSendedTelegram:   %d\n",FlSendedTelegram);
				printf("      Altitude:           %d\n",Altitude);
				printf("      MaxAltitude:        %d\n",MaxAltitude);
				printf("      MinAltitude:        %d\n",MinAltitude);
				printf("      NumSats:            %d\n",NumSats);
				printf("   Verify Byte: RxBuff[8]:0x%X\n",(int)RxBuff[8]);
				fflush(stdout);
			}
			#endif

		}
		else if(RxBuff[3] == 'A') // Receiving Latitude
		{                         // 'A' = 0X41
			if( RxBuff[8] != 0xAA )
				return;

			if( gpsValid )
			{
				unsigned char ii,tmpu8;
				for(ii=0;ii<4;ii++) {
					tmpu8 = RxBuff[ii+4];
					LatByte[ii] = tmpu8;
					//longUnion1.byte[3-ii] = tmpu8;
					longUnion1.byte[ii] = tmpu8;
				}
				if( longUnion1.lword > 0 ) {
					TmplActLat = longUnion1.lword; // 319289415 = 0x1307F847

					//printf("\nTmplActLat: %ld  0x%X\n",TmplActLat,TmplActLat);

					if((TmplActLat >= 293373910) && (TmplActLat <= 333189620) ) {
						lActLat = TmplActLat;
						ValidGpsPoint = ValidGpsPoint | 1;
					}

					#ifdef MESS_DATA_RECEIVED_PRN_A
						printf("\nA) Latitud: %ld\n",lActLat);
						fflush(stdout);
					#endif
				}
			}
			#ifdef MESS_DATA_RECEIVED_PRN_A
				else {
					printf("\nA) Latitud: Gps Not Valid\n");
					fflush(stdout);
				}
			#endif
		}
		else if(RxBuff[3] == 'B') // Receiving Longitude
		{                         // 'B' = 0x42
			if( RxBuff[8] != 0xBB )
				return;

			if(gpsValid)
			{
				unsigned char ii,tmpu8;
				for(ii=0;ii<4;ii++)
				{
					tmpu8 = RxBuff[ii+4];
					LonByte[ii] = tmpu8;
					//longUnion1.byte[3-ii] = tmpu8;
					longUnion1.byte[ii] = tmpu8;
				}
				if( longUnion1.lword > 0 ) {
					//lActLon = longUnion1.lword; // 348130928 = 0x14C00E70
					TmplActLon = longUnion1.lword; // 348130928 = 0x14 C0 0E 70
					if((TmplActLon >= 342150000) && (TmplActLon <= 359100001) ) {
						lActLon = TmplActLon;
						ValidGpsPoint = ValidGpsPoint | 2;

						#ifdef MESS_DATA_RECEIVED_PRN_B
							printf("\nB) Longitud: %ld\n\n",lActLon);
							fflush(stdout);
						#endif
					}
				}
			}
			#ifdef MESS_DATA_RECEIVED_PRN_B
				else {
					printf("\nB) Longitud: Gps Not Valid\n\n");
					fflush(stdout);
				}
			#endif
		}
		
		else if(RxBuff[3] == 'D') // Receiving Actual Time
		{
			if( RxBuff[8] != 0xA5 )
				return;

			serialHouer   = RxBuff[4];
			serialMinutes = RxBuff[5];
			serialSeconds = RxBuff[6];


			if(RxBuff[7] & 0x01) FlTrySendWhatsAppDron = 1;       // Bit 0  Try WP
			else                 FlTrySendWhatsAppDron = 0;       // Bit 0  Try WP

			if(RxBuff[7] & 0x02) FlSendedWhatsAppDron = 1;        // Bit 1  Sended WP
			else                 FlSendedWhatsAppDron = 0;        // Bit 1  Sended WP

			if(RxBuff[7] & 0x04) FlEmailStatusActivedDron = 1;    // Bit 2  Email Dron Status
			else                 FlEmailStatusActivedDron = 0;    // Bit 2

			if(RxBuff[7] & 0x08) FlMessagesStatusActivedDron = 1; // Bit 3  Messages Dron Status (WP o Telegram)
			else                 FlMessagesStatusActivedDron = 0; // Bit 3

			if(RxBuff[7] & 0x10) FlFirmwareInProgress = 1;        // Bit 4  Firm in progress ?
			else                 FlFirmwareInProgress = 0;        // Bit 4

			// Bits 5 6 and  7                                    // Avaiables 3 bits


			#ifdef MESS_DATA_RECEIVED_PRN
			/*
				printf("\nReceive Mess D:  [ ");
				int i;

				for( i=0;i<10;i++ ) {
					if( RxBuff[i] < 0x10 ) {
						printf("0%X ",RxBuff[i]);
					}
					else {
						printf("%X ",RxBuff[i]);
					}
				}
				printf(" ]  %d:%d:%d\n\n",serialHouer,serialMinutes,serialSeconds);
				fflush(stdout); */
			#endif
			
			#ifdef MESS_DATA_RECEIVED_PRN_D
			{
				static short stamCountD = 0;
				stamCountD++;
				printf("\nD) Mess Count:                  %d\n",stamCountD);
				printf("   Houer:Minutes:Seconds           %d:%d:%d\n",serialHouer,serialMinutes,serialSeconds);
				printf("   [0]FlTrySendWhatsAppDron:       %d\n",FlTrySendWhatsAppDron);       // bit 0
				printf("   [1]FlSendedWhatsAppDron:        %d\n",FlSendedWhatsAppDron);        // bit 1
				printf("   [2]FlEmailStatusActivedDron:    %d\n",FlEmailStatusActivedDron);    // bit 2
				printf("   [3]FlMessagesStatusActivedDron: %d\n",FlMessagesStatusActivedDron); // bit 3
				printf("   [4]FlFirmwareInProgress:        %d\n",(int)FlFirmwareInProgress);   // bit 4
				printf("   Verify Byte: RxBuff[8]:         0x%X\n",(int)RxBuff[8]);
				fflush(stdout);
			}
			#endif
		}

		else if(RxBuff[3] == 'G') // Receiving Data From Brain Only
		{
			if( RxBuff[8] != 0x19 )
				return;

			if(RxBuff[1] & 0x01) FlSendedEmailRaspi = 1;     // Bit 0
			else                 FlSendedEmailRaspi = 0;     // Bit 0

			if(RxBuff[1] & 0x02) FlTrySendEmailRaspi = 1;    // Bit 1
			else                 FlTrySendEmailRaspi = 0;    // Bit 1

			if(RxBuff[1] & 0x04) FlSendedWhatsAppRaspi = 1;  // Bit 2
			else                 FlSendedWhatsAppRaspi = 0;  // Bit 2

			if(RxBuff[1] & 0x08) FlTrySendWhatsAppRaspi = 1; // Bit 3
			else                 FlTrySendWhatsAppRaspi = 0; // Bit 3

			if(RxBuff[1] & 0x10) FlSendedTelegramRaspi = 1;  // Bit 4
			else                 FlSendedTelegramRaspi = 0;  // Bit 4

			if(RxBuff[1] & 0x20) FlTrySendTelegramRaspi = 1; // Bit 5
			else                 FlTrySendTelegramRaspi = 0; // Bit 5

			if(RxBuff[1] & 0x40) FlwifiConnectedRaspi = 1;   // Bit 6
			else                 FlwifiConnectedRaspi = 0;   // Bit 6

			if(RxBuff[1] & 0x80) FlDronLinked = 1;			 // Bit 7	Dron Linked
			else                 FlDronLinked = 0;           // Bit 7


			#ifdef MESS_DATA_RECEIVED_PRN_G
			{
				static short stamCountG = 0;
				stamCountG++;
				printf("\nG) Mess Count:                     %d\n",stamCountG);
				printf("   [0]FlSendedEmailRaspi:          %d\n",FlSendedEmailRaspi);    // bit 0
				printf("   [1]FlTrySendEmailRaspi:         %d\n",FlTrySendEmailRaspi);   // bit 1
				printf("   [2]FlSendedWhatsAppRaspi:       %d\n",FlSendedWhatsAppRaspi); // bit 2
				printf("   [3]FlTrySendWhatsAppRaspi:      %d\n",FlTrySendWhatsAppRaspi);// bit 3
				printf("   [4]FlSendedTelegramRaspi:       %d\n",FlSendedTelegramRaspi); // bit 4
				printf("   [5]FlTrySendTelegramRaspi:      %d\n",FlTrySendTelegramRaspi);// bit 5
				printf("   [6]FlwifiConnectedRaspi:        %d\n",FlwifiConnectedRaspi);  // bit 6
				printf("   [7]FlDronLinked:                %d\n",FlDronLinked);          // bit 7
				printf("   RxBuff[2]: stam count           %d\n",RxBuff[2]);
				printf("   RxBuff[3]:                      %c\n",RxBuff[3]);
				printf("   RxBuff[4]:                      %d\n",RxBuff[4]);
				printf("   RxBuff[5]:                      %d\n",RxBuff[5]);
				printf("   RxBuff[6]:                      %d\n",RxBuff[6]);
				printf("   RxBuff[7]: stam count           %d\n",RxBuff[7]);
				printf("   RxBuff[8]: Verify Byte:         0x%X\n",(int)RxBuff[8]);
				fflush(stdout);
			}
			#endif
		}
		else if(RxBuff[3] == 'Q') // 'Q' == 0x51   Receiving Data From Brain Only
		{
			if( RxBuff[8] != 0x5A )
				return;

			#ifdef MESS_DATA_RECEIVED_PRN_Q_NONONO
			{
				int i;
				printf("\nReceive *Mess Q:  [ ");
				for( i=0;i<10;i++ ) {
					if( RxBuff[i] < 0x10 ) {
						printf("0%X",RxBuff[i]);
					}
					else {
						printf("%X",RxBuff[i]);
					}
				}
				printf(" ]\n\n");
				fflush(stdout);
			}
			#endif

			Ground_Speed = (char)RxBuff[4];
            flightDevice = (char)RxBuff[5];

			if(Ground_Speed > Ground_MaxSpeed) Ground_MaxSpeed = Ground_Speed;

			#ifdef MESS_DATA_RECEIVED_PRN_Q
				static short stamCountQ = 0;
				stamCountQ++;
				printf("\n\nQ) Mess Count:         %d\n",stamCountQ);
				printf("   Ground_Speed:       %d\n",Ground_Speed);
				printf("   Ground_MaxSpeed:    %d\n",Ground_MaxSpeed);
				printf("   RxB[8]: Verify Byte:0x%X\n",(int)RxBuff[8]);
				fflush(stdout);
			#endif
		}
	}

	/*
	else
	{
		// error commm
	}
	if((Vbat < VBAT_LIMIT) || (FlSendLowBettery) )
		LowBattery = 1;
	else
		LowBattery = 0;

	LowBattery = 0; // anulo el ruido por baja bateria
	*/
	 
}
// ----------------------------------------------------------------------------


// ----------------------------------------------------------------------------
char posixFlSendedEmailRaspiGet(void){
	return FlSendedEmailRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlTrySendEmailRaspiGet(void){
	return FlTrySendEmailRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlSendedWhatsAppRaspiGet(void){
	return FlSendedWhatsAppRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlTrySendWhatsAppRaspiGet(void){
	return FlTrySendWhatsAppRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlSendedTelegramRaspiGet(void){
	return FlSendedTelegramRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlTrySendTelegramRaspiGet(void){
	return FlTrySendTelegramRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlwifiConnectedRaspiGet(void){
	return FlwifiConnectedRaspi;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixDronLinkedReq(void){
	return FlDronLinked;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlightDeviceGet(void){
	return flightDevice;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetTrySendWhatsAppDron(void){
	return FlTrySendWhatsAppDron;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetTrySendTelegramAppDron(void){
	return FlTrySendTelegram;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetSendedTelegramAppDron(void){
	return FlSendedTelegram;
}
// ----------------------------------------------------------------------------


// ----------------------------------------------------------------------------
char FlGetSendedWhatsAppDron(void){
	return FlSendedWhatsAppDron;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetTrySendTelegram(void){
	return FlTrySendTelegram;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetSendedTelegram(void){
	return FlSendedTelegram;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetSendedEmailDron(void){
	return FlSendedEmailDron;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetTrySendEmailDron(void){
	return FlTrySendEmailDron;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char FlGetwifiConnectedDron(void){
	return FlwifiConnected;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixGetGpsValidDron(void) {
	return gpsValid;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixGetNumSat(void) {
	return NumSats;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
float posixGetBatteryFloat(void) {
	return vBatFloat;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int posixGetMinAltitude(void) {
	return MinAltitude;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int posixGetLinkQuality(void) {
	return LinkQual;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int posixGetAltitude(void) {
	return Altitude;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int posixGetMaxAltitude(void) {
	return MaxAltitude;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixGetGroundSpeed(void) {
   return Ground_Speed; 
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixGetMaxGroundSpeed(void) {
	return Ground_MaxSpeed;
}
// ----------------------------------------------------------------------------


// ----------------------------------------------------------------------------
char posixFlEmailStatusActivedDronGet(void) {
	return FlEmailStatusActivedDron;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlMessagesStatusActivedDronGet(void) {
	return FlMessagesStatusActivedDron;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char posixFlFirmwareInProgressGet(void) {
	return FlFirmwareInProgress;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void posixGetHMS(char * data) {
	data[0]	= serialHouer;
	data[1]	= serialMinutes;
	data[2]	= serialSeconds;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
long posixGetLat( void ) {
	return lActLat;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
long posixGetLon( void ) {
	return lActLon;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void posixShmCommBFSet(unsigned int toSet) {
	//unsigned char posIxReadData[256];
	posixShmCommanBF = toSet;
	TRACE2("On: %s   posixShmCommanBF Number: 0x%X\n",__FUNCTION__,posixShmCommanBF,ENA_POSIX_PRN_D);

	memset(posIxReadData, 0, LEN_DATA_TO_SHM);

	//sprintf((char*)posIxReadData,"%08X",posixShmCommanBF);
	//TRACE2("On: %s   posixShmCommanBF String: %s\n",__FUNCTION__,posIxReadData,ENA_POSIX_PRN_D);

	sprintf((char*)posIxReadData,"./ariShmPosix W commBitFLcdToBrain %08X",posixShmCommanBF);
	//TRACE2("On: %s   Command Out: %s\n",__FUNCTION__,posIxReadData,ENA_POSIX_PRN_D);
	TRACE1("%s\n",posIxReadData,ENA_POSIX_PRN_D);
	system((char*)posIxReadData);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
unsigned int posixShmCommBFGet(void) {
	return posixShmCommanBF;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void posixReadFromShm(void) {
	int fd;
	char *ptr;
	struct stat shmobj_st;
	TRACE1("On: %s\n",__FUNCTION__,ENA_POSIX_PRN_B);
   
	fd = shm_open (SMOBJ_NAME_TELEMETRIA,  O_RDONLY  , 00400); // open s.m object
	if( fd == -1 ) {
	   printf("Error file descriptor %s\n", strerror(errno));
	   exit(1);
	}

	if( fstat(fd, &shmobj_st) == -1 ) {
	   printf(" error fstat \n");
	   exit(1);
	}
	ptr = (char *)mmap(NULL, shmobj_st.st_size, PROT_READ, MAP_SHARED, fd, 0);
	if( ptr == MAP_FAILED ) {
	  printf("Map failed in read process: %s\n", strerror(errno));
	  exit(1);
	}

	//TRACE1("%s \n", ptr,ENA_POSIX_PRN_B);
	strcpy((char *)posIxReadData,ptr);  // char* strcpy(char* destination, const char* source);
	TRACE1("%s\n", posIxReadData,ENA_POSIX_PRN_B);
	close(fd);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void posixShmInit(void) {
	TRACE1("On: %s\n",__FUNCTION__,ENA_POSIX_PRN_A);
	// clear buffer posIxReadData
	memset(posIxReadData, 0, LEN_DATA_TO_SHM);
	// prepare string for create share memory                                               Salida
	sprintf((char*)posIxReadData,"./ariShmPosix C telemetriaShare %d",LEN_DATA_TO_SHM);  // -rwx------ 1 pi pi 64 Sep  2 10:42 telemetriaShare
	// create share memory
	system((char*)posIxReadData);

	// clear buffer posIxReadData
	memset(posIxReadData, 0, LEN_DATA_TO_SHM);
	// put data in share memory
  //strcpy((char*)posIxReadData,"./ariShmPosix W telemetriaShare 04134155E0081304041342710EC0140404134304950100005F9553AC00000000");
	//strcpy((char*)posIxReadData,"./ariShmPosix W telemetriaShare 000041D5C9051304000042EE04C414040000430461000C000000000000000000000044170F250405");
	strcpy((char*)posIxReadData,"./ariShmPosix W telemetriaShare 000041D5C9051304000042EE04C414040000430461000C000000000000000000000044170F2504051122334455667788");

	system((char*)posIxReadData);


	// Command Bit Field
	sprintf((char*)posIxReadData,"./ariShmPosix C commBitFLcdToBrain %d",LEN_DATA_SH_FROM_LCD_TO_BLAIN);
	system((char*)posIxReadData);
	strcpy((char*)posIxReadData,"./ariShmPosix W commBitFLcdToBrain 00000003"); // put defaul data
	system((char*)posIxReadData);
	posixShmCommBFSet(3);
	posixShmTimePeriodical = GetSystemTick();
}
// ---------------------------------------------------------------------------
