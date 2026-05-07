/* 
	Editor: http://www.visualmicro.com
	        arduino debugger, visual micro +, free forum and wiki
	
	Hardware: Arduino Pro or Pro Mini w/ ATmega328 (3.3V, 8 MHz), Platform=avr, Package=arduino
*/

#define __AVR_ATmega328p__
#define __AVR_ATmega328P__
#define ARDUINO 101
#define ARDUINO_MAIN
#define F_CPU 8000000L
#define __AVR__
#define __cplusplus
extern "C" void __cxa_pure_virtual() {;}

void Vide();
void setup(void);
void loop(void);
void Ex_int(void);
void Mx_int(void);
void Vx_int(void);
void Background(void);
char mapping_char(char x, char in_min, char in_max, char out_min, char out_max);
byte GlcdGetASCII(int character,int index);
byte GlcdGetASCII(char character,int index);
void GlcdASCII(int character, unsigned char Type);
void GlcdCharacter(char character, unsigned char Type,byte size);
void GlcdClear(void);
void GlcdInitialise(void);
void GlcdString(char *characters, unsigned char Type,byte size);
void GlcdString(char *characters, unsigned char Type);
void GlcdLenString(char *characters, unsigned char Type, byte Len,byte size);
void GlcdLenString(char *characters, unsigned char Type, byte Len);
void GlcdString_P(const char *characters, unsigned char Type, byte size);
void GlcdString_P(const char *characters, unsigned char Type);
void GlcdLenString_P(const char *characters, unsigned char Type,byte Len, byte size);
void GlcdLenString_P(const char *characters, unsigned char Type,byte Len);
void GlcdPut(byte data);
void GlcdWrite(byte dc, byte data);
void GlcdgotoXY(int x, int y);
void GlcdCurseur(int x, int y);
void GlcdsetPixel( unsigned char x, unsigned char y );
void GlcdVertiClean (char x, char Posy1, char Posy2);
void GlcdVertiLine(char x, char Posy1, char Posy2);
void Joystick(void);
void RotaryEncoder(void);
void Joystick(void);
void Affichage_Nom (const char* Titre, char Nom[], char Len_Nom);
void VueEx(byte x, byte y,const char* Nom,char pt2,char Valeur);
void VueSmallEx(byte x, byte y,char Valeur);
void Model(void);
void Infos(void);
void Chrono_menu(void);
void MiniChrono(void);
void Ex(void);
void MiniEx();
void MiniGaz();
void MiniEx_main();
void Mixage(void);
void MiniMx();
void MiniMx_main();
void Vx(void);
void MiniVx();
void MiniVx_main();
void Select(void);
void Ouvrir(void);
void Clone(void);
void Template(void);
void Raz_Menu(void);
void Raz(void);
void Protocole_Bind(void);
void Protocole_View_Out(void);
void Init_Protocole(void);
void Protocole_Bind(void);
void Protocole_View_Out(void);
void DSM2_out_lp4dsm(void);
void Init_Protocole(void);
void Radio_Menu(void);
void E_Ex(void);
void A_Ex(void);
void MiniAEx(void);
void V_bat(void);
void MiniVbat();
void Proprio(void);
void Contrast(void);
void MiniContrast();
void Temps_calcul(void);
void About(void);
void Horloge(void);
void Alarmes_int(void);
void Alarme_Buzzer(void);
void MiniTempo (void);
void Charge_Radio(void);
void Charge_Model(void);
void Sauv_Radio(void);
void Sauv_Proprio(void);
void Sauv_E_EX(void);
void Sauv_ELC(void);
void Sauv_Num(void);
void Sauv_Contrast(void);
void Sauv_VBAT(void);
void Sauv_Nom(void);
void Sauv_Ex(void);
void Sauv_Mx(void);
void Sauv_Vx(void);
void Sauv_Chrono(void);
void  Sauv_View(const char *Text);
void EEPROMWriteInt(int p_address, int p_value);
unsigned int EEPROMReadInt(int p_address);
void Templ_spektrum(void);
void Templ_delta(void);
void Templ_vtail(void);
void Templ_gaz2prof(void);
void Templ_ail2der(void);
void init_template(void);

#include "C:\Documents and Settings\DavidVantieghem\Mes documents\arduino-1.5.6-r2\hardware\arduino\avr\variants\standard\pins_arduino.h" 
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\arduino-1.5.6-r2\hardware\arduino\avr\cores\arduino\arduino.h"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\MicrORC_V11.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\AA_Ticks.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\AA_glcd.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\AA_joystick.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\A_Menu.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\B_Model.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\C_Select.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\DA_Protocole.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\D_Radio.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\EEPROM.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\MicrORC.h"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\Templates.ino"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\Text.h"
#include "C:\Documents and Settings\DavidVantieghem\Mes documents\Downloads\MicrORC_V11\Z_TODO.ino"
