/*
 * General.cpp

 *
 *  Created on: Feb 27, 2013
 *      Author: userkubuntu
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
#include <string.h>
#include <fcntl.h>
#include <string>
#include <unistd.h>
#include "General.h"

//using namespace std;

//struct timeval generalTime;
char generalState;

// ---------------------------------------------------------------------------
// !!!!!! len must be PAIR !!!!!
// pone los 12 caracteres del string en las 6 primeras variables short
//   generalPutStringInShortArr("$recordBuf1:",recordBuf1);
void generalPutStringInShortArr(char * str, short * shArr) {
   int len,i,j;
   short AuxSh;
   len = strlen(str); // here 12
   len = len >> 1;    // division by 2  => 6
   j = 0;
   //         6
   for(i=0;i<len;i++) {
	//DataMatrix[block][0] = toput << 8;
	//DataMatrix[block][0] = DataMatrix[block][0] | SRS_IND;
	//toput++
	   shArr[i] = (short)str[j];
	   j++;
	   AuxSh = str[j] << 8;
	   j++;
	   shArr[i] = shArr[i] | AuxSh;
   }
}
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
int generalPorDos(int num)
{
    printf("\nIn:generalPorDos \n");
    return (num*num);
}
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Y(n) = X(n) . Alpha + (1-Alpha) . Y(n-1)
float generalAlphaFilter(float Xn ,float Alpha) {
	static float Ynprev = 0; // Y(n-1)
	float Yn;
	Yn = Xn * Alpha + (1-Alpha) * Ynprev;
	Ynprev = Yn;
	return Yn;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Example:
// generalTestTime( GENERAL_TIME_PRINT_DIFERENCE, GENERAL_TIME_START, "On:$Start\n" );
// generalTestTime( GENERAL_TIME_PRINT_DIFERENCE, GENERAL_TIME_END,  "End Transmit package\n" );
// generalTestTime( GENERAL_TIME_PRINT_DIFERENCE, GENERAL_TIME_END, NULL );
void generalTestTime(char TypePrint,char when,char * ToPrint) {
	/*
	int len;

	if ( when == GENERAL_TIME_START )
	{

	}

	else if( when == GENERAL_TIME_END )
	{

	}

	// handler type print
	if( TypePrint == GENERAL_TIME_PRINT_DIFERENCE ) {
	gettimeofday( &generalTime, NULL );
	}
	else if( TypePrint == GENERAL_TIME_PRINT_TIME_STAMP ) {
	// To implement
	}
	else printf("TypePrint: Not Valid !!!!\n\n");

	// handler print message
	len = strlen(ToPrint);
	if(len) printf("%s",ToPrint);

	//printf("\nOn:StartReceive:%d\nSec:%ld uSec:%ld\n",NumSamp,timeAct.tv_sec,timeAct.tv_usec);
	*/
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void generalClearBuffer( char * buff , int lenBuff ) 
{
    int i;
    for( i=0; i < lenBuff; i++ ) 
    {
        buff[i] = 0;
    }
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
int generalIntConsTrain(int val,int inf,int sup) {
	int retval;
	retval = val;
	if(val < inf) retval = inf;
	if(val > sup) retval = sup;
	return retval;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
short  generalSearchForString (char * Original,int OriginalLen,char * search,int searchLen) {
	short n;
	//printf("\n\r1] generalSearchForString--> %s in %s",search,Original); // Prints the command that was received
	for (n=0;n<OriginalLen-searchLen;n++){
	if(!strncmp(Original,search,searchLen)) {
	//printf("\n\rIndex %d",n);
	return n;
	}
	Original++;
	}
	return -1;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
float generalfloatConsTrain(float val,float inf,float sup) {
	float retval;
	retval = val;
	if(val < inf) retval = inf;
	if(val > sup) retval = sup;
	return retval;
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
short generalFindEndCommand(char * buff, int len,short n) {
	short retval = -1,i;
	short count = 0;
	for(i=0;i<len;i++) {
	if((buff[i] == '\n')||(buff[i] == '\r')) {
	count++;
	if(count >= n)
	return i;
	}
	}
	return retval;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int generalCopyCharStrToString(char * sourceCh, string * pStr) {
	*pStr = sourceCh;
	return 1;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void generalPutCharInArray(char * source,char toput,int len) {
	int i;
	for(i=0;i<len;i++) 	{
	source[i] = toput;
	}
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int generalCopyStringToCharStr(string source, char * pCh) {
	strcpy(pCh, source.c_str());;
	return 1;
}
// ----------------------------------------------------------------------------


/*
// ----------------------------------------------------------------------------
//
// 192.168.1.16  -- good IP
//
short generalIsValidIp(short ipt,char * ipStr) {
	short lenDotCount,i;
	int lenStr;

	lenStr = strlen(ipStr);
	lenDotCount = 0;

	for(i=0;i<lenStr;i++) {
	if(ipStr[i] == '.') lenDotCount++;
	else if (!isdigit(ipStr[i])) {
	return 0; // this not number
	}
	}
	if(ipt == IP4) 	{
	if(lenDotCount != 3) return 0;
	}
	else {
	if(lenDotCount != 5) return 0;
	}
	if(ipStr[lenStr-1] == '.') return 0; // if the last char is '.' no good
	return 1;
}
// ----------------------------------------------------------------------------
*/

// ----------------------------------------------------------------------------
//
// 28:D2:44:54:06:5B  -- good Mac - len 17
//
short generalIsValidMacAdd(char * macToTest) {

	short lenDotsCount,i;
	int lenStr;

	lenStr = strlen(macToTest);
	lenDotsCount = 0;

	printf("\nmacToTest[%d]: %s\n",lenStr,macToTest);

	if(lenStr != 17 ) {
	return 0;
	}

	for(i=0;i<lenStr;i++) {
	if(macToTest[i] == ':')
	lenDotsCount++;
	else if (!IsNumHex(macToTest[i])) {
	return 0; // this not number
	}
	}
	if(lenDotsCount != 5) return 0;
	return 1;
}
// ----------------------------------------------------------------------------

/*
// ----------------------------------------------------------------------------
// reeplace this:
// 	192.168.1.220
// for this:
// 	192.168.1.*
//
short generalIpGetBaseAddress( char * dest,char * srs ) {
	if(generalIsValidIp(IP4,srs)) 	{
	int len,count,i;
	len = strlen(srs);
	count = 0;
	for(i=0;i<len;i++) {
	dest[i] = srs[i];
	if(srs[i] == '.')
	count++;
	if(count == 3) {
	dest[i+1] = '*';
	dest[i+2] = 0;
	return 1;
	}
	}
	return 0;
	}
	else {
	return 0;
	}
}
// ----------------------------------------------------------------------------
*/

// ----------------------------------------------------------------------------
// base : 10.100.102.*
// fourthNumIp
// base : 10.100.102.230
void generalBuidIPFromBaseNet(char * base,int LenBase,  char * ipNew,int LenIpNew,short fourthNumIp)
{
	short posAsterisc;
	char auxStr[20];
	posAsterisc = generalFindNPosInString(base, '*', 1);
	//printf("\n\nposAsterisc:%d\n\n",posAsterisc);
	strcpy(ipNew,base);
	sprintf(auxStr,"%d",fourthNumIp);
	strcpy(&ipNew[posAsterisc],auxStr);
	//printf("\n\nNewIp:%s\n",ipNew);
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// function only to see the contains of the short buffer pSH
//                                    recordBuf1 ,       6
void generalPrintShortsToHexaAndAscii(short *pSH , int lenSh) {
   int i;
   char auxCh1,auxCh2;
   short auxSh;
   for(i=0;i<lenSh;i++) {
	   auxSh = pSH[i];
	   auxSh = auxSh & 0xFF;
	   auxCh1 = (char)auxSh;
	   auxSh = pSH[i] >> 8;
	   auxSh = auxSh & 0xFF;
	   auxCh2 = (char)auxSh;
	   printf("%c  %c\n",auxCh1,auxCh2);
   }
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void generalPrintHexaAndAscii(char * toPrint , int len) {
	int i;
	printf("\n");
	for(i=0;i<len;i++) {
	printf("toPrint[%d] = 0x%X %c\r\n",i,toPrint[i],toPrint[i]);
	}
	printf("\n");
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void clearConsole(void) {
	printf("\e[1;1H\e[2J"); // ANSI escape code - clean screen
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// Return 1 if DigHex [A to F]
// Return 2 if DigHex [a to f]
// Return 3 if DigHex [0 to 9]
// Return 0 if is not hexa number
char IsNumHex (char DigHex) {
	char Val;
	Val = ishex(DigHex);
	if(!Val) 	{
	Val = isdigit(DigHex);
	if(Val) {
	Val = 3;
	}
	}
	return Val;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char ishex(char DigHex) {
	if( (DigHex >= 'A') && (DigHex <= 'F') )return 1;
	if( (DigHex >= 'a') && (DigHex <= 'f') )return 2;
	return 0;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char isdigit(char DigNum) {
	if( (DigNum >= '0') && (DigNum <= '9' ) )return 1;
	return 0;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void PutNumUintToBuff(unsigned int Num, char * Buff) {
    int cif,i,Ix;
    char Aux;
    if(Num <= 0xF) {
        cif = 1;
    }
    else if (Num <= 0xFF) {
        cif = 2;
    }
    else if (Num <= 0xFFF) {
        cif = 3;
    }
    else {
        cif = 4;
    }
    for(i=0;i<cif;i++) {
        //Ix = 3 - i;
        Ix = cif - i - 1;
        Aux = (char)(Num & 0xF);
        if(Aux < 10) Aux = Aux + '0';
        else         Aux = Aux + 55;
        Buff[Ix] = Aux;
        Num = Num >> 4;
    }
    Buff[cif] = 0;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void PutlongInBuff(long ToPut,char * TarBuff) {
	int i;
	long auxl;
	for(i=0;i<4;i++) {
	auxl = ToPut;
	auxl = auxl & 0xFF;
	TarBuff[3-i] = auxl;
	ToPut = ToPut >> 8;
	}
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void PutIntInBuff(int ToPut,char * TarBuff) {
	int auxint;
	auxint = ToPut;
	auxint = (auxint >> 8) & 0xFF;
	TarBuff[0] = auxint ;
	auxint = ToPut & 0xFF;
	TarBuff[1] = auxint ;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
unsigned int GetNumUintfromBuff(char * buff, int len) {
    int i,Ix;
    unsigned int Aux,RetVal = 0;
    char NuHex;

    /*
    buff[0] = '6';
    buff[1] = 'a';
    buff[2] = '1';
    buff[3] = 'C';
    len = 1; test  */

    for(i=0;i<len;i++) {
        Ix = len - i - 1;
        NuHex = IsNumHex (buff[i]);
        if(NuHex > 2) {
            Aux = buff[i] - '0';
        }
        else if (NuHex == 2) {
            Aux = buff[i] - 'a' + 10;
        }
        else if (NuHex == 1) {
            Aux = buff[i] - 'A' + 10;
        }
        RetVal = RetVal + (Aux << (Ix * 4));
    }
    return RetVal;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
/* @brief Put Number to string format hexadecimal
 * @par Parameters:
 *  NumToPut: Number to put in the string
 *  Dest: String Buffer
 *  Len : Numbers of bytes that ocupped the number
 */
void PutHexToArray(unsigned long NumToPut,char * Dest, char Len) {
	int i,lenStr,LenFor,ofsetSource,ofsetDest;
	char LocTemp[10];
	for( i = 0; i < Len; i++)
	{	// Put in all places '0'
	Dest[i] = '0';
	}

	// Paste Number to put to String
	//sprintf(LocTemp, "%lX",NumToPut);
    PutNumUintToBuff((unsigned int) NumToPut, LocTemp);
	lenStr = strlen(LocTemp);
	if(lenStr > Len) {
	LenFor = Len;
	ofsetSource = lenStr - Len;
	ofsetDest   = 0;
	}
	else {
	LenFor = lenStr;
	ofsetSource = 0;
	ofsetDest   = Len - lenStr;
	}
	for( i = 0; i < LenFor; i++) {
	Dest[ofsetDest+i] = LocTemp[ofsetSource+i];
	}
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
void CopyStrAtNum(char * Tar,char * Src,int Num) {
	int i;
	for(i=0;i<Num;i++) {
	Tar[i] = Src[i];
	}
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
char CalcCheckSum(unsigned int InitVal,char * BuCk, char len) {
    int RetCK;
    unsigned int temp;
    temp = InitVal;
    for (RetCK = 0; RetCK < len ; RetCK++) {
        temp += (unsigned int)BuCk[RetCK];
    }
    RetCK = temp & 0xFF;
    return RetCK;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
int AriLen(char * BuffToCheck) {
    char Sw;
    int Ix;
    Sw = 1;
    Ix = 0;
    while(Sw) {
        if ( BuffToCheck[Ix] == 0 )  {
            return Ix;
        }
        Ix++;
        if(Ix >= 255) Sw = 0;
    }
    return 255;
}
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// calculate physical units by slope and offset
// Recuerda: n << m = n * ( 2^m )
// Vquant =( N2 *N28+(N34*2^(N27-N33)) +2^(N27-1))*2^(-N27)  Excel
// Vquant =((V16*S' +(O' << (m-n)) + (1<<(m-1))) >> m
// Maximun value 0xFFFF * 0.005 Volt = 327.675 Volts

//long val000;
//short adc000;
//short slope000;
//short offset000;

short calcRealVal(unsigned short adc,short slope,short offset,char m,char n)
{
	long val;
	//val = ( (( (long)adc ) * ((long)slope)) // Apply basic slope (0x8000 == 1.000, 1LSB = 2^-15)
	//+ ( ((long)offset) << 10 ) // Then basic offset (1LSB = 2^-6)
	//+ ( 1 << 14 )) // Round up
	//>> 15;  	// And divide to normalize

	val = ( (( (long)adc ) * ((long)slope)) // Apply basic slope (0x8000 == 1.000, 1LSB = 2^-15)
	+ ( ((long)offset) << (m-n) ) // Then basic offset (1LSB = 2^-6)
	+ ( 1 << (m-1) )) // Round up
	>> m;  	// And divide to normalize


/*
if(!InxRespToStore)
{
	val000 = val;
	adc000 = adc;
	slope000 = slope;
	offset000 = offset;
}
*/

	// clamping to unsigned 12bit
	//if(val <= 6)   // removed low level noise
	//{
	//	val = 0;
	//}

	//if(val > 0xFFFF)
	//{
	//	val = 0xFFFF;
	//}
	return((short) val );
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
void generalConvCharArrtoSortArr(char * arrCh, short * arrSh, int lenChar) {
	int i;
	if(lenChar % 2)
	lenChar = (lenChar >> 1) + 1; // si es impar division mas uno
	else
	lenChar = lenChar >> 1;
	for (i=0;i<lenChar;i++) {
	*arrSh = * ((int*)arrCh);
	arrSh++;
	arrCh++;
	arrCh++;
	}
}
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
pid_t find_pid(const char *process_name) {
    pid_t pid = -1;
    glob_t pglob;
    //char *procname, *readbuf;
    char procname[20], readbuf[20];
    int buflen = strlen(process_name) + 2;
    unsigned i;

    // Get a list of all comm files. man 5 proc
    if (glob("/proc/*/comm", 0, NULL, &pglob) != 0)
        return pid;

    // The comm files include trailing newlines, so...
    //procname = malloc(buflen);
    strcpy(procname, process_name);
    procname[buflen - 2] = '\n';
    procname[buflen - 1] = 0;

    // readbuff will hold the contents of the comm files.
    // readbuf = malloc(buflen);

    for (i = 0; i < pglob.gl_pathc; ++i)
    {
        FILE *comm;
        char *ret;
        // Read the contents of the file.
        if ((comm = fopen(pglob.gl_pathv[i], "r")) == NULL)
            continue;
        ret = fgets(readbuf, buflen, comm);
        fclose(comm);
        if (ret == NULL)
            continue;

        // If comm matches our process name, extract the process ID from the
        // path, convert it to a pid_t, and return it.
        if (strcmp(readbuf, procname) == 0)
        {
        	//printf("\nreadbuf:%s\n\n",readbuf);
            pid = (pid_t)atoi(pglob.gl_pathv[i] + strlen("/proc/"));
            break;
        }
    }
    // Clean up.
    //free(procname);
    //free(readbuf);
    globfree(&pglob);
    return pid;
}
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
short generalSearchStrInStr(char * source, char * toFind) {
   short ret_val = -1;
   short len1=0,len2=0,sw=1;
   short interactions;
   short x,y;
   // Len of the source string
   while(sw){
     if(source[len1]) len1++;
     else sw = 0;
   }
   // Len of the to find string
   sw=1;
   while(sw){
     if(toFind[len2]) len2++;
     else sw = 0;
   }

   if(len2 > len1) return -1; // to find string biget to source string

   interactions = len1 - len2 + 1;

   for(x=0;x<interactions;x++) {
      sw = 0;
      for(y=0;y<len2;y++) {
         if(source[y+x] == toFind[y]) sw++;
         else continue;
         if(sw == len2) return x;
      }
   }
   return ret_val;
}
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
long int generalDiferenceInMilliseconds(struct timeval * start,struct timeval * end) {
	static long int lret = 0l,litemp;
	static double dtemp;
	litemp = end->tv_sec - start->tv_sec;
	lret = litemp * 1000;
	litemp = end->tv_usec - start->tv_usec;
	dtemp = litemp / 1000.0; // convert to milliseconds
	litemp = (long int)dtemp;
	lret = lret + litemp;
	return lret;
}
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
// Example:
// Hola,papas,pita,cosa
// generalFindNPosInString (source, ',' , 1);  => return 4
// generalFindNPosInString (source, ',' , 2);  => return 10
// generalFindNPosInString (source, ',' , 3);  => return 15
// generalFindNPosInString (source, ',' , 4);  => return -1
short generalFindNPosInString (char * source, char toFind , short numOfCharacter) {
	short retval = -1;
	short couter = 1;
	int len,x;
	len = strlen (source);
	for(x=0;x<len;x++) 
    {
	    if(source[x] == toFind) 
        {
            if(couter == numOfCharacter) 
            {
                retval = (short)x;
                return retval;
            }
            couter++;
	    }
	}
	return retval;
}
// -------------------------------------------------------------------------


// -------------------------------------------------------------------------
int generalWrite_n(int n, char * fname) {

    char n_str[16];
    sprintf(n_str, "%d", n);

    int fd;
    fd = open(fname, O_RDWR | O_CREAT);

    if (-1 == fd) {
    	printf("!!!! Error:generalWrite_n !!!!");
        return -1; //perror(), etc etc
    }

    write(fd, n_str, strlen(n_str)); // pls check return value and do err checking
    close(fd);
    return 0;
}
// -------------------------------------------------------------------------

/*
// -------------------------------------------------------------------------
short generalFindAllPosiblesIpFromNmapFile(string * ipArr,char * namefile, short maxLintPlaces) {
	short i = 0;
	FILE * pFile = NULL;
	char readedNmap[100];
	char localIp[20];
	int len;
	char * pfgets = NULL;
	printf("\nOn:generalFindAllPosiblesIpFromNmapFile\nnamefile: %s\n\n\n",namefile);
	pFile = fopen(namefile,"r");
	if(pFile == NULL)
	return 0;
	while (1) {
	pfgets = fgets(readedNmap, 100, pFile);
	    if( pfgets != NULL ) {
	    	if(!strncmp(readedNmap,"Nmap",4)) {
	    	//printf("\nFounded: %s\n",readedNmap);
	    	len = strlen(readedNmap);
    	len = len - 22;
    	strncpy(localIp,&readedNmap[21],len);
    	localIp[len] = 0;
    	if( generalIsValidIp(IP4,localIp) )	{
    	    	generalCopyCharStrToString(localIp, &ipArr[i]);
    	    	i++;
    	}
	    	if(i >= maxLintPlaces) {
	    	if(pFile != NULL) fclose(pFile);
	    	return 2;
	    	}
	    	}
	    }
	    else {
	    	if(pFile != NULL) fclose(pFile);
	    	return i;
	    }
	} // while (1)
	if(pFile != NULL) fclose(pFile);
	return 0;
}
// -------------------------------------------------------------------------
*/

// -------------------------------------------------------------------------
/* nmap file example :

Starting Nmap 7.40 ( https://nmap.org ) at 2017-12-12 14:12 UTC
Nmap scan report for 192.168.1.3
Host is up (0.00017s latency).
MAC Address: 90:E2:BA:94:34:E5 (Intel Corporate)
Nmap scan report for 192.168.1.6
Host is up (0.12s latency).
MAC Address: CC:2F:71:21:E4:BD (Unknown)
Nmap scan report for 192.168.1.7
Host is up (0.0011s latency).
MAC Address: A0:2B:B8:0D:89:E0 (Hewlett Packard)
Nmap scan report for 192.168.1.8
Host is up (0.00034s latency).
MAC Address: 28:D2:44:AC:0E:4A (Lcfc(hefei) Electronics Technology)
Nmap scan report for 192.168.1.9
Host is up (0.00095s latency).
MAC Address: 00:50:B6:D6:51:42 (Good WAY IND.)
Nmap scan report for 192.168.1.10
Host is up (0.00032s latency).
MAC Address: 30:B5:C2:B3:B5:8A (Tp-link Technologies)
Nmap scan report for 192.168.1.11
Host is up (0.00027s latency).
MAC Address: 44:39:C4:50:81:41 (Universal Global Scientific Industrial)
Nmap scan report for 192.168.1.13
Host is up (-0.14s latency).
MAC Address: 00:50:B6:D8:96:20 (Good WAY IND.)
Nmap scan report for 192.168.1.15
Host is up (0.22s latency).
MAC Address: B0:E2:35:20:16:36 (Xiaomi Communications)
Nmap scan report for 192.168.1.16
Host is up (-0.14s latency).
MAC Address: 28:D2:44:54:06:5B (Lcfc(hefei) Electronics Technology)
Nmap scan report for 192.168.1.17
Host is up (-0.12s latency).
MAC Address: E4:A4:71:69:37:BE (Intel Corporate)
Nmap scan report for 192.168.1.19
Host is up (-0.11s latency).
MAC Address: 34:FC:EF:E7:FC:CB (LG Electronics (Mobile Communications))
Nmap scan report for 192.168.1.21
Host is up (-0.12s latency).
MAC Address: 28:B2:BD:1E:D6:B5 (Intel Corporate)
Nmap scan report for 192.168.1.23
Host is up (0.23s latency).
MAC Address: 8C:85:90:59:6F:59 (Unknown)
Nmap scan report for 192.168.1.27
Host is up (0.20s latency).
MAC Address: F4:F5:DB:0A:4C:83 (Unknown)
Nmap scan report for 192.168.1.29
Host is up (0.00024s latency).
MAC Address: 34:17:EB:AB:75:FD (Dell)
Nmap scan report for 192.168.1.30
Host is up (0.16s latency).
MAC Address: 90:18:7C:EB:ED:D6 (Samsung Electro Mechanics)
Nmap scan report for 192.168.1.35
Host is up (-0.066s latency).
MAC Address: 28:B2:BD:8A:8C:ED (Intel Corporate)
Nmap scan report for 192.168.1.150
Host is up (0.00017s latency).
MAC Address: 00:30:64:2B:D6:FB (Adlink Technology)
Nmap scan report for 192.168.1.199
Host is up (0.00028s latency).
MAC Address: 00:21:B7:E1:0A:BE (Lexmark International)
Nmap scan report for 192.168.1.200
Host is up (0.00018s latency).
MAC Address: 00:26:B9:58:2D:EB (Dell)
Nmap scan report for 192.168.1.202
Host is up (0.0011s latency).
MAC Address: 68:F7:28:1B:0A:1F (Lcfc(hefei) Electronics Technology)
Nmap scan report for 192.168.1.222
Host is up (0.00023s latency).
MAC Address: 98:5D:AD:7F:63:F0 (Texas Instruments)
Nmap scan report for 192.168.1.224
Host is up (0.00067s latency).
MAC Address: 98:5D:AD:7F:95:04 (Texas Instruments)
Nmap scan report for 192.168.1.254
Host is up (0.00015s latency).
MAC Address: 08:5B:0E:94:AA:8C (Fortinet)
Nmap scan report for 192.168.1.220
Host is up.
Nmap done: 256 IP addresses (26 hosts up) scanned in 18.85 seconds

On:generalFindIpFromMacNmapFile
namefile: listNmap.txt
macaddr To find: 28:D2:44:54:06:5B */

short generalFindIpFromMacNmapFile(char * ipFinded,char * namefile, char * macStr) {
	FILE * pFile = NULL;
	char readedNmap[100];
	char readedHost[50];
	char readedMAC[150];
	char macString[20];
	int len;
	char * pfgets = NULL;
	printf("\nOn:generalFindIpFromMacNmapFile\nnamefile: %s\nmacaddr To find: %s\n\n",namefile,macStr);
	pFile = fopen(namefile,"r");
	if(pFile == NULL) return 0;
	while (1) {
	pfgets = fgets(readedNmap, 100, pFile);
	    if( pfgets != NULL ) {
	    	if(!strncmp(readedNmap,"Nmap",4)) {
	    	//printf("\nFounded Nmap %s\n",readedNmap);
	    	fgets(readedHost, 50, pFile);
	    	fgets(readedMAC, 150, pFile);
	    	strncpy(macString,&readedMAC[13],17);
	    	macString[17] = 0;
	    	if(!strncmp(macString,macStr,17)) {
	    	len = strlen(readedNmap);
	    	len = len - 22;
	    	strncpy(ipFinded,&readedNmap[21],len);
	    	ipFinded[len] = 0;
	    	fclose(pFile);
	    	return 1;
	    	}
	    	}
	    }
	    else {
	    	fclose(pFile);
	    	return 0;
	    }
	}
	if(pFile != NULL)
	fclose(pFile);
	return 0;
}
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
/*
	arp command

	Address                  HWtype  HWaddress           Flags Mask            Iface
    192.168.1.11             ether   44:39:c4:50:81:41   C                     eth0
    192.168.1.16             ether   28:d2:44:54:06:5b   C                     eth0
    192.168.1.24             ether   78:92:9c:d7:cf:cb   C                     eth0
    192.168.1.254            ether   08:5b:0e:94:aa:8c   C                     eth0
    192.168.1.33             ether   5c:51:4f:f7:57:33   C                     eth0

    char ipFinded[30];
    short networkFindIpFromMacArpCommFile(ipFinded,"macAddList.txt", "28:d2:44:54:06:5b");  */

/*
short networkFindIpFromMacArpCommFile(char * ipFinded,char * namefile, char * macStr) {
   FILE * pFile = NULL;
   char readed[100];
   int retRead = 1234;
   pFile = fopen(namefile,"r");
   if(pFile == NULL) return 0;
   while (1) {
      retRead = fscanf(pFile,"%s",readed);
      if( retRead != EOF ) {
         if(generalfindstring (readed,macStr)) {
            networkGetIpFromLineArp(readed,ipFinded);
            if(generalIsValidIp(ipFinded)) {
               printf("\nIp Finded: %s\n", ipFinded);
               return 1;
            }
            return 0
         }
      }
      else return 0;
   }
   return 0;
}
*/
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------

void generalInit(void)
{
	generalState = 0;
}
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
/*
void networkGetIpFromLineArp( readed,ipFinded ) {
   int len,i,lenip;
   len = strlen(readed);
   //for(i=0;i<len;i++) {
   //   if(readed[i] == ' ') {
   //      lenip = i;
   //      break;
   //   }
   //}
   //for(i=0;i<lenip;i++) {
   //   ipFinded[i] = readed[i];
   //}
   for(i=0;i<len;i++) {
      if(readed[i] != ' ') {
         ipFinded[i] = readed[i];
      }
      else {
         ipFinded[i] = 0;
         return;
      }
   }
}
*/
// -------------------------------------------------------------------------

