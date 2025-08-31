/*
 * posixShm.h
 *
 *  Created on: Jun 22, 2022
 *  Author: Ariel F
 */
#ifndef POSIX_MSH_H_
#define POSIX_MSH_H_

//using namespace std;
void posixShmHandler(void);
void posixShmInit(void);
void posixGetHMS(char * data);
long posixGetLat( void );
long posixGetLon( void );
char posixGetGroundSpeed(void);
char posixGetMaxGroundSpeed(void);
int posixGetAltitude(void);
int posixGetMaxAltitude(void);
int posixGetMinAltitude(void);
float posixGetBatteryFloat(void);
char posixGetNumSat(void);
char posixGetGpsValidDron(void);
void posixShmCommBFSet(unsigned int toSet);
unsigned int posixShmCommBFGet(void);
int posixGetLinkQuality(void);
char posixDronLinkedReq(void);
char posixFlightDeviceGet(void);



char posixFlSendedEmailRaspiGet(void);
char posixFlTrySendEmailRaspiGet(void);
char posixFlSendedWhatsAppRaspiGet(void);
char posixFlTrySendWhatsAppRaspiGet(void);
char posixFlSendedTelegramRaspiGet(void);
char posixFlTrySendTelegramRaspiGet(void);
char posixFlwifiConnectedRaspiGet(void);
char posixDronLinkedReq(void);

// for WiFi
char FlGetwifiConnectedDron(void);


// for Email
//char FlGetTrySendEmail(void);
char FlGetSendedEmailDron(void);
char FlGetTrySendEmailDron(void);
char posixFlEmailStatusActivedDronGet(void);

// for Messages
char posixFlMessagesStatusActivedDronGet(void);

// for WhatsApp
char FlGetTrySendWhatsAppDron(void);
char FlGetSendedWhatsAppDron(void);


// for Telegram
char FlGetSendedTelegram(void);
char FlGetTrySendTelegram(void);
char FlGetSendedTelegramAppDron(void);
char FlGetTrySendTelegramAppDron(void);

// Firmware
char posixFlFirmwareInProgressGet(void);


#endif
