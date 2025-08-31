/*
    file.cpp
    Created on: Jun 13, 2022
       Author: Ariel F
    g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.cpp -o graphicTrix
    g++ -c General.cpp -o General.o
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
#include "General.h"
#include "file.h"
#include "Timer.h"
#include "processLcd.h"

// local functions
void fileParseData(char *);
void fileReadPeriodCommand(void);
int fileActiveTrains(char * data);

// global vars
unsigned int fileTimeReadCommand;
char fileTrace;
char fileCommand[127];

// extern vars
//extern trainsStr trains[];


// ---------------------------------------------------------------------------
void fileHandler(void) {
    if ( CurrentTickDiff(fileTimeReadCommand) >= TIME_900_mSEC  ) {
        fileTimeReadCommand = GetSystemTick();
        //fileReadPeriodCommand(); // read commands
    }
}
// ---------------------------------------------------------------------------

/*
// ---------------------------------------------------------------------------
// Format to read : "Tr 1 F 1 22 5 F 1 7 6 F 1 26 "
void fileReadPeriodCommand(void)
{
    FILE *fp;
    char prnt = 0;
	
	TRACE1("\n\nAR35 On:%s\n",__FUNCTION__,0);
	fp = fopen("dinamica/commandTrix.txt", "r");

    if( fp == NULL ) {
        printf("Error opening file\n");
		// to do
		// write stam default
		// charge default data
        return;
    }
    
    fgets(fileCommand,127, fp);
    fclose(fp);
    TRACE1("FILE_A: fileCommand: %s\n",fileCommand,prnt);
    //processShownTrainfeaturesFromStruct((char*)__FUNCTION__);
    fileParseData(fileCommand);
    TRACE1("FILE_B: fileCommand: %s\n",fileCommand,prnt);
    //processShownTrainfeaturesFromStruct((char*)__FUNCTION__);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void fileParseData(char * data)
{
    char prnt = 0;
    int numTrains,i,train;
    char trLocStatus;
	int sensActive;
	int sensLast;
    int locOffset; 
    numTrains = fileActiveTrains(data);
    TRACE1("\n\nOn:%s\n",__FUNCTION__,prnt);
    TRACE2("numTrains:%d  fileParseData:%s\n",numTrains,data,prnt);
    for ( i=0 ;i < numTrains; i++ ) 
    {
        locOffset = (int) generalFindNPosInString (data, ' ' , 1 + i * 4);

        // Tr 0 F 0 3 4 F 0 8 5 F 0 13

        // train       = 5;
        // trLocStatus = 'S';
        // sensActive  = 0;
        // sensLast    = 13;

        sscanf(&data[locOffset],"%d %c %d %d",  &train,  &trLocStatus,&sensActive,&sensLast);

        TRACE4("AR01 train:%d  trLocStatus:%c  sensActive:%d  sensLast:%d\n",train,trLocStatus,sensActive,sensLast,prnt);
        //      AR01 train:5   trLocStatus:F   sensActive:0   sensLast:13
        
        // [3] fileParseData:Tr 1 F 1 22 5 F 1 10 6 F 1 16 
        // train:1  trLocStatus:D  sensActive:0  sensLast:22
        // train:5  trLocStatus:S  sensActive:1  sensLast:10
        
        //       5
        trains[train].TrainActive       = trLocStatus;  // put 'S'
        trains[train].OnSensor          = sensActive;   // put  0
        trains[train].LastSensorPressed = sensLast;     // put 13
	}
    //processPrintRecorridoFromStruct(1, __FUNCTION__);
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
int fileActiveTrains(char * data) {
    char prnt = 0;
    int len,i,sp = 0;
    TRACE1("\nsp:data: %s\n",data,prnt); // data good
    len=strlen(data);
    for(i=0;i<len;i++) // read num of spaces
        if(data[i] == ' ') sp++;
    sp--;
    TRACE1("sp:%d\n",sp,prnt);
    sp = sp/4; // 4 data per train
    TRACE1("Active Trains: sp:%d\n",sp,prnt); // data good
    return sp;
}
// ---------------------------------------------------------------------------
*/
// ---------------------------------------------------------------------------
void fileInit(void) {
    fileTimeReadCommand = GetSystemTick();
}
// ---------------------------------------------------------------------------
