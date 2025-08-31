/*
 * Timer.h
 *
 *  Created on: Jun 12, 2022
 *      Author: Ariel F
 */

#ifndef TIMER_H_
#define TIMER_H_

using namespace std;

void timerHandler(void) ;
void timerInit(void);
unsigned int GetSystemTick(void);
unsigned int CurrentTickDiff(unsigned int begin);


#endif



