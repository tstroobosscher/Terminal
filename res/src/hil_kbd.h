extern volatile unsigned int Counter;
extern volatile unsigned char Key;
extern volatile unsigned int CfgWord;
extern volatile unsigned int CfgWordWork;
extern unsigned char Lang;
extern volatile unsigned char Mouse;
extern int mousex;
extern int mousey;
extern int Language;        // Keyboard language, 0x1F is US English

void HILInit(void);
int HILSend(bool cmd, char address, char data);
int HILPutch(int data);     // Put a serial character
int RX_test (void);
int RX_getc (void);
int TX_test (void);
int TX_getc (void);
unsigned char ReverseByte (unsigned char In);
unsigned char ReverseAddress (unsigned char In);
void HILParse(bool cmd, unsigned char address, unsigned char data);
int HILPutTX(char data);
char HILGetTX(void);
//
extern char *HILNames[256];
