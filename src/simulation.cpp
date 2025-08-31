/*
	* simulation.cpp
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
#include <glob.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <chrono>
#include <ctime>
#include "simulation.h"
#include "General.h"
#include "file.h"
#include "Timer.h"
#include "processLcd.h"
#include "graphicLcd.h"

#define LEN_SIMULATION_BUFFER 256

// local functions
void simulationCreateTheNewFile(void);

// global vars
char simulationEnaDis;
char simulationCommand[LEN_SIMULATION_BUFFER] = "Hola\n";
char simulationState;
//char simulationTrainOnSensor[MAX_NUM_OF_TRAINS];
//short simulationOnSensorInx[MAX_NUM_OF_TRAINS];
char  simulationTrace;
unsigned int simulationTimePeriodical;
char simulationWrittingFile;

// extern data
//extern sensorData hardSensorData[];
//extern trainsStr  trains[];
//extern strRecorrido recorrido[];

// ---------------------------------------------------------------------------
void simulationHandler(void) 
{
    if ( simulationEnaDis == OFF ) {
        return;
    }
    
    if ( CurrentTickDiff(simulationTimePeriodical ) >= TIME_1_SEC  ) {
        char prnt = 0;
        simulationTimePeriodical = GetSystemTick();
        //processShownTrainfeaturesFromStruct((char*)__FUNCTION__);
        //simulationCreateTheNewFile();
        //processShownTrainfeaturesFromStruct((char*)__FUNCTION__);
        TRACE2("On:%s  %s\n",__FUNCTION__, simulationCommand,prnt);
    }
}
// ---------------------------------------------------------------------------

/*
// ---------------------------------------------------------------------------
void simulationCreateTheNewFile(void) {
    FILE *fp;
    int inx;
    short i,recoInx,lenOfReco,shAuxi;
    char prnt = 0;
    
    generalClearBuffer(simulationCommand,LEN_SIMULATION_BUFFER); // clear out buffer
    strcpy(simulationCommand,"Tr ");  // Copy "Tr " in the init of the buffer
   
	for( i = 0; i < MAX_NUM_OF_TRAINS; i++ )  // scan all places of thrains
    {
        
        // TRACE2("\nAR62  trains[%d].TrainActive:%c\n",i,trains[i].TrainActive,prnt);
		if ( trains[i].TrainActive != 'D' ) // this train is active
        {
            // TRACE3("\nAR63 %s trains[%d].TrainActive:%c\n",trains[i].pTrainName,i,trains[i].TrainActive,prnt);
            // put mun of train
            
            inx = strlen(simulationCommand);
            simulationCommand[inx] = i + '0'; // Tr 3
            
            inx = strlen(simulationCommand);

            if( simulationOnSensorInx[i] < 0 )
            {
                strcpy(&simulationCommand[inx]," S ");  // Tr S (Stopped)
            }
            // Direcction ?
            
            else if ( trains[i].TrainDirection == 1 ) {
                strcpy(&simulationCommand[inx]," F ");  // Tr F (Forward)
            }
            else {
                strcpy(&simulationCommand[inx]," R ");  // Tr R
            }
        
            
            inx = strlen(simulationCommand);
        
            if( simulationTrainOnSensor[i] == 0 ) {
                simulationTrainOnSensor[i] = 1;      
                strcpy(&simulationCommand[inx],"1 ");   // Tr F 1 (Over In sensor)
            }
            else {
                simulationTrainOnSensor[i] = 0;
                strcpy(&simulationCommand[inx],"0 ");   // Tr F 0
            }
            
            inx = strlen(simulationCommand);
            recoInx = trains[i].TrainTrajectNumber;
            lenOfReco = recorrido[recoInx].numOfSectorHandler;

            TRACE3("\nAR64 lenOfReco=%d  simulationOnSensorInx[%d]=%d\n",lenOfReco,i,simulationOnSensorInx[i],prnt);
            
            if( simulationTrainOnSensor[i] == 1 )  // si no estoy arriba del sensor cambiar al siguente recorrido
            {
                simulationOnSensorInx[i]++; // increment to the next index
                
                shAuxi = simulationOnSensorInx[i];
                
                if( shAuxi >= lenOfReco ) 
                {
                    simulationOnSensorInx[i] = -7;
                }
            }
            
            if( simulationOnSensorInx[i] < 0 )
            {
                //sprintf ( &simulationCommand[inx],"%d ",(int)recorrido[recoInx].devicesInTraject[simulationOnSensorInx[0]]);
                sprintf ( &simulationCommand[inx],"%d ",(int)recorrido[recoInx].devicesInTraject[0]);
            }
            else
            {
                sprintf ( &simulationCommand[inx],"%d ",(int)recorrido[recoInx].devicesInTraject[simulationOnSensorInx[i]]);
            }
        }
    }
    simulationWrittingFile = 0;
    fp = fopen("dinamica/commandTrix.txt", "w+");
    fprintf(fp,"%s\n",simulationCommand);
    fclose(fp);
    simulationWrittingFile = 1;
}
// ---------------------------------------------------------------------------
*/


// ---------------------------------------------------------------------------
char simulationFileReadyRequest(void) {
    return simulationWrittingFile;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
char simulationStatusGet(void) {
    return simulationEnaDis;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void simulationDisable(void) 
{
	/*
	simulationEnaDis = OFF;
    simulationTrace   = 0; */
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void simulationEnable(void) 
{
	/*
    simulationEnaDis = ON;
    TRACE1("\n\nOn:%s\n",__FUNCTION__,simulationTrace);
    system("rm dinamica/commandTrix.txt");
    processShownTrainfeaturesFromStruct((char*)__FUNCTION__);
    processPrintRecorridoFromStruct(1,__FUNCTION__);
    //processShownTrainfeaturesFromStruct(); */
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void simulationInit(void) 
{
	/*
    int i;
    simulationTrace   = 0;
    simulationWrittingFile = 0;
	//simulationEnable();
    simulationDisable();

	for(i=0;i<MAX_NUM_OF_TRAINS;i++) {
	    simulationTrainOnSensor[i] = 0;
	    simulationOnSensorInx[i] = -1;
    }
	*/
    simulationTimePeriodical = GetSystemTick();
}
// ---------------------------------------------------------------------------
