/*
 * Timer.cpp
 *
 *  Created on: Jun 12, 2022
 *   Author: Ariel f
	g++ `pkg-config --cflags --libs gtk+-3.0` `pkg-config --cflags --libs gtkmm-3.0` graphicTrix.cpp -o graphicTrix
	g++ -c General.cpp -o General.o
 */
 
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
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <time.h> 
#include <cassert> 
#include <iostream>
#include <chrono>
#include <ctime>
#include "General.h"
#include "Timer.h"

void timer_callback(int signum);
void timer_handler(int signum);
sigset_t block ;

//#define PERIOD 100000 // 100 ms
#define PERIOD 10000 // 10 ms
unsigned int g_dwSystemTick;

/*
// ---------------------------------------------------------------------------
// this function is called by the ISR (Interrupt timer)
gboolean timerHandler ( gpointer data ) 
{
    static int stam = 1;
    stam = generalPorDos(stam);
    printf("On:timerHandler: %d \n",stam);
    system("date"); // for test 
    g_dwSystemTick++; //Increase system tick
    return true;
}
// ---------------------------------------------------------------------------
*/

// ---------------------------------------------------------------------------
void timer_handler(int signum) {
    g_dwSystemTick++; //Increase system tick
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void timerHandler(void) {
    g_dwSystemTick++; //Increase system tick
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
unsigned int GetSystemTick(void) {
    static unsigned int Tick;
    Tick = g_dwSystemTick;
    if ( Tick !=g_dwSystemTick  )
        Tick = g_dwSystemTick;	
    return Tick;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
unsigned int CurrentTickDiff(unsigned int  begin) {
    static unsigned int  end;
    end = GetSystemTick();
    if ( end >= begin ) { 
        return (end - begin);
    }
    else {
        return (~begin + end + 1);
    }
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void timerInit(void) {
    g_dwSystemTick = 0;
    TRACE1("On:%s\n",__FUNCTION__,0);
    
    #ifndef WITH_GRAPHIC_GTK
        sigemptyset(&block);
        sigaddset(&block,SIGVTALRM);
        struct sigaction act={0};
        struct timeval interval;
        struct itimerval period;

        act.sa_handler=timer_handler;
        assert(sigaction(SIGVTALRM,&act,NULL)==0);

        interval.tv_sec=0;
        interval.tv_usec=PERIOD;
        period.it_interval=interval;
        period.it_value=interval;
        setitimer(ITIMER_VIRTUAL,&period,NULL);
    #endif
}
// ---------------------------------------------------------------------------
