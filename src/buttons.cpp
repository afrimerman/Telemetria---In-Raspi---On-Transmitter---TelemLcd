/*
	* buttons.cpp
    * 
	*
	*  Created on: Jun 22, 2022
	*  Author: Ariel F
	g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` simulation.cpp -o simulation.o
	g++ -c simulation.cpp -o simulation.o

	// Command Word
	Bit 0: Email    - Enable / Disable
	Bit 1: Messages - Enable / Disable
	Bit 2: PowButtST  0 Normal  1 Sure ?  2 Perform
	Bit 3: PowButtST      "        "           "


*/

#define MASK_BIT_FIELD_EMAIL 	1
#define MASK_BIT_FIELD_MESSEGES 2
#define MASK_BIT_FIELD_POW_BUT  0xC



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
#include "commFunctions.h"


#define ENA_BUTT_PRN_INIT 		0
#define ENA_BUTT_PRN_HANDLER 	0
#define ENA_BUTT_PRN_ACTION		0


// local functions
void buttonsState(void);

//extern char timeString[];
//char timeStringAca[50];
unsigned short buttonsLoops = 0;
unsigned int buttonsTimePeriodical;
char buttonsTimeCount = 0;
char buttonsPowerDownCountDown = 0;


// ---------------------------------------------------------------------------
void buttonsHandler(void) 
{
	if ( CurrentTickDiff(buttonsTimePeriodical ) >= TIME_1_SEC  ) {
		buttonsTimePeriodical = GetSystemTick();
		//commonActTimeGet(timeString);
		//commonActTimeGet(timeStringAca);
		buttonsLoops++;
		//TRACE3("\n%s%s Loop %i\n\n",timeStringAca,__FUNCTION__,buttonsLoops,ENA_BUTT_PRN_HANDLER);
		TRACE2("\n%s Loop %i\n\n",__FUNCTION__,buttonsLoops,ENA_BUTT_PRN_HANDLER);
		buttonsState();
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void buttonsState(void) {
	if( buttonsPowerDownCountDown == 1 ) {
		if( buttonsTimeCount++ > 2 ) {
			graphicReqButtPowerOffNormal();
			buttonsPowerDownCountDown = 0;
			buttonsTimeCount = 0;
		}
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void buttonsPerformAction(char witch,char bState)
{
	if( witch == 'P' )
	{
		unsigned int auxUI;
		unsigned int auxUI2;
		auxUI = posixShmCommBFGet();

		if(bState == 0) {
			TRACE3("On:%s  ButPress:%c  State:%d   Normal Workin Now !!!!\n",__FUNCTION__,witch,bState,ENA_BUTT_PRN_ACTION);
			buttonsPowerDownCountDown = 0;
			buttonsTimeCount = 0;
		}
		else if(bState == 1) {
			buttonsTimeCount = 0;
			buttonsPowerDownCountDown = 1;
			TRACE3("On:%s  ButPress:%c  State:%d   Start Count Down !!!!\n",__FUNCTION__,witch,bState,ENA_BUTT_PRN_ACTION);
		}
		else if(bState == 2) {
			TRACE3("On:%s  ButPress:%c  State:%d   Perform Shut Down Now !!!!\n",__FUNCTION__,witch,bState,ENA_BUTT_PRN_ACTION);
			buttonsPowerDownCountDown = 0;
			buttonsTimeCount = 0;
            system((char*)"sudo poweroff");
		}
		auxUI2 = (unsigned int) bState;
		auxUI2 = auxUI2 << 2;
		auxUI = auxUI & ~MASK_BIT_FIELD_POW_BUT; // borro los bits de command word
		auxUI = auxUI | auxUI2;
		posixShmCommBFSet(auxUI);
	}
	else if( witch == 'M' )
	{
		unsigned int auxUI;
		auxUI = posixShmCommBFGet();
		TRACE4("Before On:%s  ButPress:%c  State:%d  auxUI:%X\n",__FUNCTION__,witch,bState,auxUI,ENA_BUTT_PRN_ACTION);
		//TRACE3("On:%s  ButPress:%c  State:%d\n",__FUNCTION__,witch,bState,ENA_BUTT_PRN_ACTION);
		//#define MASK_BIT_FIELD_EMAIL 	1
		//#define MASK_BIT_FIELD_MESSEGES 2
		//posixShmCommBFFunc(unsigned int * commanBF);

		if( bState ) {
			auxUI = auxUI | MASK_BIT_FIELD_MESSEGES;
		}
		else {
			auxUI = auxUI & ~MASK_BIT_FIELD_MESSEGES;
		}

		TRACE4("After On:%s  ButPress:%c  State:%d  auxUI:%X\n",__FUNCTION__,witch,bState,auxUI,ENA_BUTT_PRN_ACTION);
		posixShmCommBFSet(auxUI);

	}
	else if( witch == 'E' ) {
		unsigned int auxUI;
		auxUI = posixShmCommBFGet();
		TRACE4("Before On:%s  ButPress:%c  State:%d  auxUI:%X\n",__FUNCTION__,witch,bState,auxUI,ENA_BUTT_PRN_ACTION);
		if( bState ) {
			auxUI = auxUI | MASK_BIT_FIELD_EMAIL;
		}
		else {
			auxUI = auxUI & ~MASK_BIT_FIELD_EMAIL;
		}
		TRACE4("After On:%s  ButPress:%c  State:%d  auxUI:%X\n",__FUNCTION__,witch,bState,auxUI,ENA_BUTT_PRN_ACTION);
		posixShmCommBFSet(auxUI);
	}
	else
	{
		TRACE3("On:%s  ButPress:%c  State:%d\n",__FUNCTION__,witch,bState,ENA_BUTT_PRN_ACTION);
	}
}
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
void buttonsInit(void) {
	TRACE1("On: %s\n",__FUNCTION__,ENA_BUTT_PRN_INIT);
    /*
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
	strcpy((char*)posIxReadData,"./ariShmPosix W telemetriaShare 000041D5C9051304000042EE04C414040000430461000C000000000000000000000044170F250405");
	system((char*)posIxReadData); */

	buttonsTimePeriodical = GetSystemTick();
}
// ---------------------------------------------------------------------------

