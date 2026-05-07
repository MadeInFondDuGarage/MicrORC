/*Main code page*
 *Pro MINI 328 3.3V 8Mhz or 16Mhz
 Made by F.Omenal for kid and all people want to made a small RC*/


#include <avr/pgmspace.h>
#include <EEPROM.h>

#include "Config.h"
#include "MicrORC.h"
#include "Text.h"

//------------------------------------------------------------------------------------------------------------------------
static byte Ticks;//pour le lancement cyclique d'un certain nombre de truc tout les 2ms
static long cycle_scd; //compte tour pour les secondes
static byte Trame; //Valeur informant du nombre de trame envoyer vers le module lp4dsm2 ou en PPM
static int max_cycle_background;
static long millis_background,micro_background;
static long retro_Delay;

//----Définition pour l'écran et les menu
struct Joysticks
{
	char Jx;
	char Jy;
	char Ent;
	char Ch;
};
static struct Joysticks Joy; //infos pour le joystick -> en char pour avoir une version signé
//------------------------------------------------------------------------------------------------------------------------
/*Structure des infos dans la radio*/
struct Radio_Control {
	char Nom_proprio[S_PROPRIO];	//nom du proprio
	unsigned Pulse_scd :1;			//Pulse des secondes pour le chrono. permet de suivre un déclenchment indépendant.
	struct Batterie
		{
		byte Valeurs;				//Valeur de la batterie a afficher, elle est independante des autre voie niveau aquisition.
		char Seuil;				//seuil d'alarme de la batterie
		}Batterie;
	struct B_ELC
		{
		int Valeurs;				//valeur temp réel des Brutes ELC
		int Mini;				//Borne Mini de l'étallonnage
		int Centre;				//valeurs au centre pour les manches
		int	Maxi;				//Borne Maxi de l'étallonnage
		char Trims;				//trims detecter sur une voies
		}B_ELC[NBR_ANA];
	char Contraste[1];					 //valeur du contraste
	struct Alarme
		{
		unsigned Batterie :1;	// pour le buzzer
		unsigned Chrono :1;		// pour le buzzer
		unsigned TC :1;			// pour le buzzer
		unsigned SAFETY_TC :1;  //Pour vérouille le démarrage
		unsigned DR :1;			// pour le buzzer
		unsigned Trims :1;		// pour le buzzer
		unsigned Trims_mem :1;	//pour info de demande de sauvegarde des trims Un fois par minutes si modifier
		}Alarme;
};
static struct Radio_Control Radio;

//------------------------------------------------------------------------------------------------------------------------
/*Structure pour le Model*/
struct Model_Base
{
	/*Structure du model en mémoire
	**
	*/
	byte Num_model;				//numéro du model
	char Nom_model[S_NOM];		//nom du model
	struct Chrono
		{
		char Minutes;			//valeur temps réel pour le chrono des minutes
		char Secondes;			//Valeur temps réel pour le chrono des secondes				
		char Reglages[NBR_R_CHRONO];	//Réglage du Chrono - sens du seuil (<ou >) seuil de marche, Minute( en positif on compte, en négatif on decompte et 0 pour l'arrêt)	
		} Chrono ;
	struct Time					//Temp de fonctionnement global du model
		{
		byte Heures;			//valeur temps reel du temps de fonctionnement du model
		byte Minutes;			//valeur temps reel du temps de fonctionnement du model
		byte Secondes;			//Valeur temps réel des secondes	
		} Time;	
	byte	Dual_Rate;			//dual rate, valeurs pour l'activation ou non. appui sur le manche de la radio valeur 0 pour non actif, 1 pour actif
	byte	Throttle_Cut;		//idem au dessus 0 pour couper les gaz, 1 pour le remettre en service
	struct ELC
		{
		char Valeurs;
		}ELC[NBR_ANA];
		char Dir[NBR_EX];				//Valeur imformation du numéro d'elc qui correspond
	struct EX
		{
		char Valeurs;			//Valeurs courantes
		char Reglages[NBR_R_EX];		//Réglage Reverse - PT1 - PT2 - PT3 - Course -Expo ->define R_EX_PT1 or R_EX_EXPO
		}EX[NBR_EX];
	struct MX
		{
		char Valeurs;			//Valeurs courantes
		char Reglages[NBR_R_MX];	//Reglage In1 - % - Operand - In2 - %
		}MX[NBR_MX];
	struct VX
		{
		char Valeurs;			//Valeurs courantes
		char Reglages[NBR_R_VX];	//Reglage OUT - Reverse - PT1 - PT2 - PT3
		}VX[NBR_VX];
};

static struct Model_Base MonModel;

//------------------------------------------------------------------------------------------------------------------------
//Déclaration de la liste global des Nom
char* Nom_ex[LEN_LISTE_NOM_EX]; //Permet de fixer une taille

//------------------------------------------------------------------------------------------------------------------------
//declaration de la structure pour les menus Global
struct Menu_Base {
	const char* Nom;
	void (*Fonction)(void);
	const byte Act;
};
#define M_RETOUR	2	//Information pour lancer la fonction associer
#define M_FONCTION	1	//Information pour lancer la fonction associer
#define M_INDEX		0	//Information pour remonter l'index
typedef void(*funct_t)();
void (*MaFunction)(void);
void Vide(){} //declaration d'une version vide pour le debut du menu
	
//------------------------------------------------------------------------------------------------------------------------
//declaration des structures pour les menu
/**/ struct Menu_Base M_Main[5]={{T_MENU,Vide,5},{T_RETOUR,Vide,M_RETOUR},{T_MODEL,Model,M_FONCTION},{T_SELECT,Select,M_FONCTION},{ T_RADIO,Radio_Menu,M_FONCTION}};
/*1*/  struct Menu_Base M_Model[7]={{T_MODEL,Vide,7},{T_RETOUR,Vide,M_RETOUR},{T_NOM,Infos,M_FONCTION},{T_EXTX,Ex,M_FONCTION},{ T_MX,Mixage,M_FONCTION},{T_VXRX,Vx,M_FONCTION},{T_TIMER,Chrono_menu,M_FONCTION}};	
/*1.1*/ struct Menu_Base M_Ex[8]={{T_EXTX,Vide,8},{T_RETOUR,Vide,M_RETOUR},{T_AILERONS,Vide,M_INDEX},{T_PROFONDEUR,Vide,M_INDEX},{T_DERIVE,Vide,M_INDEX},{T_GAZ,Vide,M_INDEX},{T_AUX1,Vide,M_INDEX},{T_AUX2,Vide,M_INDEX}};
/*1.2*/ struct Menu_Base M_Mx[8]={{T_MIX,Vide,8},{T_RETOUR,Vide,M_RETOUR},{T_MX1,Vide,M_INDEX},{T_MX2,Vide,M_INDEX},{T_MX3,Vide,M_INDEX},{T_MX4,Vide,M_INDEX},{T_MX5,Vide,M_INDEX},{T_MX6,Vide,M_INDEX}};
/*1.3*/ struct Menu_Base M_VxRx[8]={{T_VXRX,Vide,8},{T_RETOUR,Vide,M_RETOUR},{T_VX1,Vide,M_INDEX},{T_VX2,Vide,M_INDEX},{T_VX3,Vide,M_INDEX},{T_VX4,Vide,M_INDEX},{T_VX5,Vide,M_INDEX},{T_VX6,Vide,M_INDEX}};
/*2*/ struct Menu_Base M_Select[6]={{T_SELECT,Vide,6},{T_RETOUR,Vide,M_RETOUR},{T_OUVRIR,Ouvrir,M_FONCTION},{T_CLONE,Clone,M_FONCTION},{T_TEMPLATE,Template,M_FONCTION},{T_RAZ,Raz_Menu,M_FONCTION}};
/*2.1*/ struct Menu_Base M_Templates[7]={{T_TEMPLATE,Vide,7},{T_RETOUR,Vide,M_RETOUR},{T_SPEKTRUM,Vide,M_INDEX},{T_DELTA,Vide,M_INDEX},{T_VTAIL,Vide,M_INDEX},{T_GAZ2PRO,Vide,M_INDEX},{T_AIL2DER,Vide,M_INDEX}};
/*2.2*/ struct Menu_Base M_Raz[3]={{T_RAZ_1,Vide,3},{T_RETOUR,Vide,M_RETOUR},{T_RAZ_2,Raz,M_INDEX}};
/*3*/ struct Menu_Base M_Radio[9]={{T_RADIO,Vide,9},{T_RETOUR,Vide,M_RETOUR},{T_ETALO,E_Ex,M_FONCTION},{T_ATTRIB,A_Ex,M_FONCTION},{ T_V_BAT,V_bat,M_FONCTION},{ T_NOM_PROPRIO,Proprio,M_FONCTION},{ T_CONTRAST,Contrast,M_FONCTION},{ T_CPU,Temps_calcul,M_FONCTION},{ T_ABOUT,About,M_FONCTION}};

	
//------------------------------------------------------------------------------------------------------------------------
struct Reglage_Base
{
	const char* Nom;	//Pour le Nom du reglage, le titre en sram, les autres qui sont fixes en flash PRGOMEM
	char Type;		//pour le type TITRE,RETOUR,TXT, ANA, TOR
	char Mini;
	char Maxi;
	const char* Unit;		//pour les unités
};

//----------structure pour le transfert de réglage entre les menu/reglage et les minifonctions
struct Reglage_Mini
{
	char C_Nfo1;
	byte B_Nfo2;
	byte B_Index;
	char C_Menu_start;
};
struct Reglage_Mini Mini_Nfo;

//------------------------------------------------------------------------------------------------------------------------
//declaration des menus de réglage
struct Reglage_Base R_Chrono[6]={{T_TIMER,TITRE,2,6,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_IN,TXT,AILERONS,MX6,T_VIDE},{T_SEUIL,TXT,SUPERIEUR,INFERIEUR,T_VIDE},{T_VALEUR,ANA,-100,100,T_PC},{T_MIN,ANA,-99,99,T_MIN}};
struct Reglage_Base R_Ex[8]={{T_EXTX,TITRE,2,8,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_REVERSE,TOR,1,1,T_VIDE},{T_PT1,ANA,-100,100,T_VIDE},{T_PT2,ANA,-100,100,T_VIDE},{T_PT3,ANA,-100,100,T_VIDE},{T_COURSE,ANA,1,100,T_PC},{T_EXPO,ANA,0,100,T_PC}};
struct Reglage_Base R_GAZ[8]={{T_EXTX,TITRE,2,8,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_REVERSE,TOR,1,1,T_VIDE},{T_PT1,ANA,-100,100,T_VIDE},{T_PT2,ANA,-100,100,T_VIDE},{T_PT3,ANA,-100,100,T_VIDE},{T_TRIMS,ANA,1,3,T_VIDE},{T_CUT,ANA,-100,100,T_VIDE}};
struct Reglage_Base R_AUX[7]={{T_EXTX,TITRE,2,7,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_REVERSE,TOR,1,1,T_VIDE},{T_PT1,ANA,-100,100,T_VIDE},{T_PT2,ANA,-100,100,T_VIDE},{T_PT3,ANA,-100,100,T_VIDE},{T_COURSE,ANA,1,100,T_PC}};
struct Reglage_Base R_Mx[7]={{T_MX,TITRE,2,7,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_IN1,TXT,AILERONS,MX6,T_VIDE},{T_PC1,ANA,0,100,T_PC},{T_OPE,TXT,PLUS,MOINS_DOWN,T_VIDE},{T_IN2,TXT,AILERONS,MX6,T_VIDE},{T_PC2,ANA,0,100,T_PC}};
struct Reglage_Base R_Vx[7]={{T_VXRX,TITRE,2,7,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_IN,TXT,AILERONS,MX6,T_VIDE},{T_REVERSE,ANA,-1,1,T_VIDE},{T_PT1,ANA,-100,100,T_VIDE},{T_PT2,ANA,-100,100,T_VIDE},{T_PT3,ANA,-100,100,T_VIDE}};
struct Reglage_Base R_Contraste[3]={{T_CONTRAST,TITRE,2,3,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_VALEUR,ANA,160,200,T_VIDE}};
struct Reglage_Base R_Vbat[3]={{T_V_BAT,TITRE,2,3,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_SEUIL,ANA,40,90,T_VOLT}};
struct Reglage_Base R_Attrib[8]={{T_ATTRIB,TITRE,2,8,T_VIDE},{T_RETOUR,RETOUR,0,0,T_VIDE},{T_AILERONS,ANA,AILERONS,AUX2,T_VIDE},{T_PROFONDEUR,ANA,AILERONS,AUX2,T_VIDE},{T_DERIVE,ANA,AILERONS,AUX2,T_VIDE},{T_GAZ,ANA,AILERONS,AUX2,T_VIDE},{T_AUX1,ANA,AILERONS,AUX2,T_VIDE},{T_AUX2,ANA,AILERONS,AUX2,T_VIDE}};

//------------------------------------------------------------------------------------------------------------------------
void setup(void)
{
  GlcdInitialise();
  GlcdClear();
  
 for(byte i=30;i<50;i++) //Signalisation que les infos radios et l'init de base est finie
 {
	 tone(BUZZER,100*i,60);
	 delay(20);
 }
 
Radio.Alarme.SAFETY_TC=1; //mise en sécurité de l'émmission au cas ou les gaz ne sont pas OK

char Str[1];

#ifndef DEBUG_ON
#ifdef DSM2_OUT
  Serial.begin(125000);//activation du serial pour le module DSM2 a mettre a 125000
#endif
#else
  Serial.begin(9600); //desactiver si ppm car j'utilise la pin TX pour faire le ppm
#endif
  
  pinMode(ROT_A, INPUT);//Pour pouvoir activer les resistances de tirage il faut mettre le pin en sortie et le passer a l'état haut..
  digitalWrite(ROT_A, HIGH);
  pinMode(ROT_B, INPUT);
  digitalWrite(ROT_B, HIGH);
  pinMode(ROT_ENT, INPUT);
  digitalWrite(ROT_ENT, HIGH);
  
  pinMode(BP_DR, INPUT);
  digitalWrite(BP_DR, HIGH);
  pinMode(BP_TC, INPUT);
  digitalWrite(BP_TC, HIGH);
  
  //------------------------------------------------------------------------------------------------------------------------
  /*Réaffectation dynamique pour être sur que tout soit au bonne endroit*/
  Nom_ex[AILERONS]=(char*)T_AILERONS; Nom_ex[PROFONDEUR]=(char*)T_PROFONDEUR;Nom_ex[DERIVE]=(char*)T_DERIVE; Nom_ex[GAZ]=(char*)T_GAZ;Nom_ex[AUX1]=(char*)T_AUX1; Nom_ex[AUX2]=(char*)T_AUX2;
  Nom_ex[MX1]=(char*)T_MX1; Nom_ex[MX2]=(char*)T_MX2; Nom_ex[MX3]=(char*)T_MX3; Nom_ex[MX4]=(char*)T_MX4; Nom_ex[MX5]=(char*)T_MX5; Nom_ex[MX6]=(char*)T_MX6;
  Nom_ex[PLUS]=(char*)T_PLUS; Nom_ex[MOINS]=(char*)T_MOINS; Nom_ex[MULTIPLI]=(char*)T_MULTI; Nom_ex[DIVISE]=(char*)T_DIVIS;
  Nom_ex[PLUS_UP]=(char*)T_PLUS_UP;Nom_ex[PLUS_DOWN]=(char*)T_PLUS_DOWN;Nom_ex[MOINS_UP]=(char*)T_MOINS_UP;Nom_ex[MOINS_DOWN]=(char*)T_MOINS_DOWN;
  Nom_ex[SUPERIEUR]=(char*)T_SUPERIEUR;Nom_ex[INFERIEUR]=(char*)T_INFERIEUR;
 // Nom_ex[PT1]=(char*)T_PT1;Nom_ex[PT2]=(char*)T_PT2;Nom_ex[PT3]=(char*)T_PT3;
  //------------------------------------------------------------------------------------------------------------------------
  
  Charge_Radio(); //charge les valeurs de la radio
  
  Charge_Model();
  
  Background();
  
  //ajustement du contraste en fonction de la valeur en mémoire
  GlcdWrite( 0, 0x21 );  // LCD Extended Commands.
  GlcdWrite( 0, (byte)Radio.Contraste[0] );  // Set LCD Vop (Contrast).
  GlcdWrite(LOW, 0x20);
  GlcdWrite(LOW, 0x0C);
  
  while(1)
  {
	Radio.Alarme.SAFETY_TC=1;
	if (MonModel.EX[GAZ].Reglages[R_EX_TC]<0)
	{
		if(MonModel.EX[GAZ].Valeurs < (MonModel.EX[GAZ].Reglages[R_EX_TC]+10)){Radio.Alarme.SAFETY_TC=0; break;}
	}else
	{
		if(MonModel.EX[GAZ].Valeurs > (MonModel.EX[GAZ].Reglages[R_EX_TC]-10)){Radio.Alarme.SAFETY_TC=0; break;}
	}
	
	if((MonModel.EX[GAZ].Reglages[R_EX_TRIMS]==PT2)){Radio.Alarme.SAFETY_TC=0; break;}
	Background();
	GlcdClear();
	GlcdCurseur(0,0);
	GlcdString_P(T_ALERT,GLCD_GRAS,GLCD_P_NORMAL);
	GlcdCurseur(0,1);
	GlcdString_P(T_GAZ,GLCD_GRAS,GLCD_P_NORMAL);
	
	tone(BUZZER,3000,60);
	delay(200);
	
  }
  
  GlcdClear();
  

  
  GlcdCurseur(0,0);
  GlcdString_P(T_BONJOUR,GLCD_NORMAL);
  GlcdCurseur(0,1);
  GlcdLenString(Radio.Nom_proprio,GLCD_NORMAL,8);
  GlcdCurseur(0,2);
  GlcdString_P(T_CHARGE,GLCD_NORMAL);
  GlcdCurseur(0,3);
  GlcdString_P(T_NUM,GLCD_NORMAL);
  GlcdString(itoa(MonModel.Num_model,Str,DEC),1);

  delay(WELCOME_TIME);
  
  //on charge le modèle en question


 for(byte i=50;i>30;i--) //Signalisation que les infos model sont chargés
 {
	 tone(BUZZER,100*i,60);
	 delay(20);
 }

  GlcdCurseur(0,4);	//On affiche le nom du model
  GlcdLenString(MonModel.Nom_model,1,8);

  delay(1000); //un pause s'impose pour la lecture

  GlcdClear();
#ifdef ROT_ENCODER_ON //pour le codeur rotatif
  attachInterrupt(ROT_B-2, RotaryEncoder, CHANGE); //interruption de l'encodeur rotatif
#endif


#ifndef DEBUG_ON //desactivation du protocole pour pouvoir utiliser la sortie rx-tx
 //passage en mode bind si appui sur le joystick au démarrage
 if(digitalRead(ROT_ENT)==0){
	 Protocole_Bind();
 }
if(Radio.Alarme.SAFETY_TC==0){Init_Protocole();} //lancement du protocole //DSM2 ou PPM suivant la version uniquement si j'ai pas le warning des gaz
#endif	
  

}

void loop(void)
{ 

  char Str[4];
  char ModeTexte=GLCD_NORMAL;
  byte Page=0;

  while(1)// Ce menu étant la racine on ne peut pas en sortir
  { 
	  
	#ifdef DEBUG_ON
	Background();
	#endif
//------------------------------------------------------------------------------------------------------------------------

//Gestion des sauvegarde du temps model tous les 15 minutes pour evite d'écrire trop souvent en eeprom
    byte go_time_rc;//mot pour la sauvegarde sur un seul cyle
#ifndef DEBUG_ON
    if(MonModel.Time.Minutes==0 || MonModel.Time.Minutes==10 || MonModel.Time.Minutes==20 || MonModel.Time.Minutes==30 || MonModel.Time.Minutes==40 || MonModel.Time.Minutes==50){
      go_time_rc=1;
    }//je lance l'autorisation de sauvegarde
    if(MonModel.Time.Minutes==1 || MonModel.Time.Minutes==11 || MonModel.Time.Minutes==21 || MonModel.Time.Minutes==31 || MonModel.Time.Minutes==41 || MonModel.Time.Minutes==51){
      if(go_time_rc==1){
        go_time_rc=0;
        //Sauvegarde du temps modèle
        EEPROM.write(EE_START_MODEL + (MonModel.Num_model*EE_LEN_MODEL)+ EE_TIME,MonModel.Time.Minutes);
        EEPROM.write(EE_START_MODEL + (MonModel.Num_model*EE_LEN_MODEL)+ EE_TIME + 1 ,MonModel.Time.Heures);
      }
    } //je fait cela pour être sur de n'écrire qu'une seul fois par quart d'heure sinon on flingue l'eeprom.
	if(Radio.Alarme.Trims_mem==1 && MonModel.Time.Secondes%2==1){
		Radio.Alarme.Trims_mem=0;
		  word Start_Ex=EE_START_MODEL + (MonModel.Num_model*EE_LEN_MODEL)+ EE_EX_REGL; //* par le nombre de byte en tout
		 for(byte channel=0;channel<NBR_EX;channel++){
			 for(byte regl=0;regl<NBR_R_EX;regl++){
			  EEPROM.write(Start_Ex,MonModel.EX[channel].Reglages[regl]);
			 Start_Ex++;
			}
		 }
	}
#endif
//------------------------------------------------------------------------------------------------------------------------

//Gestion affichage nom et numéro
//---------------------------affichage du nom du modèle en haut avec le N°
    GlcdCurseur(0,0);
    GlcdString(itoa(Trame%99,Str,DEC),1); //affichage du cycle DSM2
    GlcdCurseur(2,0);
    GlcdString(":",1);
    GlcdString(itoa(MonModel.Num_model,Str,DEC),GLCD_NORMAL);    
    GlcdString(">",GLCD_NORMAL);
    GlcdLenString(MonModel.Nom_model,GLCD_NORMAL,8);

//---------------------------Affichage de la batteries
	MiniVbat(); //gestion et affichage de la batterie.

//---------------------------affichage du temps modèles
    GlcdCurseur(1,1);
    GlcdString(itoa(MonModel.Time.Heures,Str,DEC),1);
    GlcdString("h",1);
    GlcdString(itoa(MonModel.Time.Minutes,Str,DEC),1);
    GlcdString("m",1);
    if(MonModel.Time.Secondes%2){GlcdString("s",1);}else{
    GlcdString(" ",1);}
    GlcdString(" ",1);

//---------------------------affichage du "sauv" lors d'une sauvegarde

GlcdgotoXY(37,1);
if(Radio.Alarme.Trims_mem==1 || go_time_rc==1)
{GlcdString("sv",GLCD_NORMAL);}else{GlcdString("   ",GLCD_NORMAL);}

//---------------------------affichage du chrono
GlcdCurseur(10,1);
if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){GlcdASCII(0x81,GLCD_NORMAL);}//affiche la flêche vers le bas  
if(MonModel.Chrono.Reglages[R_CHRONO_TIME]>0){GlcdASCII(0x80,GLCD_NORMAL);}//affiche la fleche vers le haut
if(MonModel.Chrono.Reglages[R_CHRONO_TIME]==0){
    GlcdString("--OFF--",GLCD_NORMAL);
    }else{
    if(Radio.Alarme.Chrono==1){
      ModeTexte=GLCD_INVERSE;
    }else{
      ModeTexte=GLCD_NORMAL;
    }
    GlcdString(" ",1);
    GlcdString(itoa(MonModel.Chrono.Minutes,Str,DEC),ModeTexte);
    GlcdString("m",ModeTexte);
    GlcdString(itoa(MonModel.Chrono.Secondes,Str,DEC),ModeTexte);
    GlcdString("s",ModeTexte);
    GlcdString(" ",ModeTexte);
 }
//---------------------------Affichage Dual rate et throttle cut
 GlcdgotoXY(37,2);
    if(MonModel.Dual_Rate==1){
	    GlcdString("DR",GLCD_NORMAL);
    }else{GlcdString("  ",GLCD_NORMAL);}
 GlcdgotoXY(37,3);
    if(MonModel.Throttle_Cut==1){
	    GlcdString("TC",GLCD_NORMAL);
    }else{ GlcdString("  ",GLCD_NORMAL);}
		
//---------------------------Gestion des raz des compteur
  if(digitalRead(ROT_ENT)==0 && Page!=NBR_PAGE){
      if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){//je decompte
        MonModel.Chrono.Secondes=0;
        MonModel.Chrono.Minutes=MonModel.Chrono.Reglages[R_CHRONO_TIME]*-1;
      }
      else{
        MonModel.Chrono.Minutes=0;
        MonModel.Chrono.Secondes=0;
		}
	Radio.Alarme.Chrono=0;
	}
//---------------------------affichage des position des manches et des trims
if(Page==0)
{
	VueEx(0,2,T_PROFONDEUR,MonModel.EX[PROFONDEUR].Reglages[R_EX_PT2],MonModel.EX[PROFONDEUR].Valeurs);
	VueEx(18,2,T_DERIVE,MonModel.EX[DERIVE].Reglages[R_EX_PT2],MonModel.EX[DERIVE].Valeurs);
	VueSmallEx(36,4,MonModel.EX[AUX1].Valeurs);
	VueSmallEx(43,4,MonModel.EX[AUX2].Valeurs);
	VueEx(50,2,T_GAZ,MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]],MonModel.EX[GAZ].Valeurs);
	VueEx(68,2,T_AILERONS,MonModel.EX[AILERONS].Reglages[R_EX_PT2],MonModel.EX[AILERONS].Valeurs);
}
if(Page==1)
{
	GlcdgotoXY(30,5);
	GlcdString_P(T_VXRX,GLCD_NORMAL);
	VueEx(0,2,T_VIDE,1,MonModel.VX[0].Valeurs);
	VueEx(10,2,T_VIDE,2,MonModel.VX[1].Valeurs);
	VueEx(20,2,T_VIDE,3,MonModel.VX[2].Valeurs);
	VueEx(48,2,T_VIDE,4,MonModel.VX[3].Valeurs);
	VueEx(58,2,T_VIDE,5,MonModel.VX[4].Valeurs);
	VueEx(68,2,T_VIDE,6,MonModel.VX[5].Valeurs);
}
if(Page==NBR_PAGE)//Obligatoirement la dernière
{
GlcdCurseur(0,4);
GlcdString_P(T_MODIF,GLCD_GRAS);
GlcdCurseur(0,5);
GlcdString_P(T_MENU,GLCD_GRAS);
}
//------------------------------------------------------------------------------------------------------------------------
/*Gestion de l'alarme pour le buzzer */
Horloge();
Alarmes_int();//gestion des alarmes lier au chrono, inutile en background et marchera aussi bien dans la boucle
Alarme_Buzzer();

//------------------------------------------------------------------------------------------------------------------------
 Joystick();
    
     if(Joy.Jx!=0 || Joy.Jy!=0 )
     {
		 Page++;
		 if(Page>NBR_PAGE){Page=0;}
                
		 GlcdClear();
      }
       if(digitalRead(ROT_ENT)==0 && Page==NBR_PAGE) 
       {
          char Menu_Index = Affichage_Menu(M_Main,MiniTempo);
          Page=0;      
          GlcdClear();
       }
	
//---FIN DE LA BOUCLE    
  }
}









