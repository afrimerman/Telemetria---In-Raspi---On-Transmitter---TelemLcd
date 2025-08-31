/*
 * General.h
 *
 *  Created on: Feb 27, 2013
 *      Author: userkubuntu
 */
#ifndef GENERAL_H_
#define GENERAL_H_

using namespace std;

char CalcCheckSum(unsigned int,char *,char);
void CopyStrAtNum(char *,char *,int);
void PutHexToArray(unsigned long,char *,char);
char IsNumHex(char);
char ishex(char);
char isdigit(char);
short calcRealVal(unsigned short,short,short,char,char);
int AriLen(char *);
void PutNumUintToBuff(unsigned int, char *);
unsigned int GetNumUintfromBuff(char *,int);
//pid_t find_pid(const char *process_name);
void PutlongInBuff(long,char *);
void PutIntInBuff(int,char *);
void clearConsole(void);
void generalPrintHexaAndAscii(char *, int);
short generalFindEndCommand(char * buff, int len,short n);
void generalConvCharArrtoSortArr(char *, short *, int);
short generalIsValidIp(short ipt,char * ipStr);
//int generalCopyCharStrToString(char * sourceCh, string * pStr);
//int generalCopyStringToCharStr(string source, char * pCh);
int generalIntConsTrain(int val,int inf,int sup);
short generalSearchForString(char * Original,int OriginalLen,char * search,int searchLen) ;
void generalPutStringInShortArr(char * str,short * shArr);
void generalPrintShortsToHexaAndAscii(short *pSH , int lenSh);
float generalfloatConsTrain(float val,float inf,float sup);
float generalAlphaFilter(float Xn ,float Alpha);
void generalTestTime(char,char,char *);
short generalSearchStrInStr(char * source, char * toFind);
long int generalDiferenceInMilliseconds(struct timeval * start,struct timeval * end);
int generalWrite_n(int n, char * fname);
short generalIsValidMacAdd(char * macToTest);
short generalIpGetBaseAddress( char * dest,char * srs );
short generalFindIpFromMacNmapFile(char * ipFinded,char * namefile, char * macStr);
//short generalFindAllPosiblesIpFromNmapFile(string * ipArr,char * namefile, short maxLintPlaces) ;
short generalFindNPosInString (char * source, char toFind , short numOfCharacter);
void generalPutCharInArray(char * source,char toput,int len);
void generalBuidIPFromBaseNet(char * base,int LenBase,  char * ipNew,int LenIpNew,short fourthNumIp);
void generalClearBuffer(char * buff,int lenBuff);
void generalInit(void);
int generalPorDos(int);

#endif
