/*
 * graphicLcd.h
 *
 *  Created on: Jun 23, 2022
 *      Author: Ariel F
 */
#ifndef GRAPHIC_MAIN_H_
#define GRAPHIC_MAIN_H_

void graphicExitWhileLoop(void);
//void graphicWifiPic(char acction,int x,int y);
void graphicText(void);
void graphicSetBgColor(char color);
//void graphicSetLegendInLabel(char * ID_obj, char * leyend );
void graphicSetLegendInLabel(char * ID_obj, char * leyend , char EnaMove, char x, char y );
//void graphicSetImageFromResToConainerXY(char * Container,char * ID_obj,char * nameFile, double x, double y)
void graphicSetImageFromResToConainerXY(char * Container,char * ID_obj,char * nameFile, double x, double y);
void graphicSetProgressBar(char * ID_obj, float progreso, char * fileCss);
void graphicProgrBarOnlyValue(char vertOrHoriz, float value);
void graphicReqButtPowerOffNormal(void);


#endif
