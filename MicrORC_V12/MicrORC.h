

//Macro
#define cbi(sfr, bit) (_SFR_BYTE(sfr) &= ~_BV(bit))
#define sbi(sfr, bit) (_SFR_BYTE(sfr) |= _BV(bit))

//------------------------------------------------------------------------------------------------------------------------
//Debug
#define DEBUG_OFF //----Definitions pour les debugs

//------------------------------------------------------------------------------------------------------------------------
/*definitions des I/O Arduino*/
//----definition des ana pour infos uniquement
#define BATT			0	//A0
#define EC1			1	//A1
#define EC2			2	//A2
#define EC3			3	//A3
#define EC4			4	//A4
#define EC_AUX1			5	//A5
#define EC_AUX2			6	//A6 

//----defintion des I/O
#define ROT_ENT			2 // D2 rotary encoder enter
#define ROT_B			3 // D3 rotary encoder canal B !! WARNING ROT_B est obligatoirement sur une interruption + en BP
#define ROT_A			4 // D4 rotary encoder canal A - en BP

//Je n'utilise pas le SPI hardware, parce que j'ai des bugs étranges si j'utilise les interruption des timers en même temps.
#define PIN_SCE			5 //D5 LCD CS  
#define PIN_RESET		6 //D6 LCD RST  
#define PIN_DC			7 //D7 LCD Dat/Com
#define PIN_SDIN		8 //D8 LCD SPIDat PORTB,0
#define PIN_SCLK		9 //D9 LCD SPIClk PORTB,1 

#define MODE_SPEED_ON	 //Defini le mode utilise dans la partie GLCD utilisation du shiftout ou l'autre en soft mais plus rapide (mettre ON ou OFF)
#define PORT_SDIN		PORTB  //Pour l'utilisation du GLCD write en mode speed
#define PIN_PORT_SDIN	0		//Pour l'utilisation du GLCD write en mode speed
#define PORT_SCLK		PORTB //Pour l'utilisation du GLCD write en mode speed
#define PIN_PORT_SCLK	1		//Pour l'utilisation du GLCD write en mode speed

#define BP_TC			10	//D10 bp du manche de throttle cut
#define BP_DR			11	//D11 bp du manche pour le dual rate

#define LIBRE			12	//D12
#define BUZZER			13	//D13 sortie buzzer

/*FIN definitions des I/O Arduino*/

//------------------------------------------------------------------------------------------------------------------------
//----Definition pour les ticks systeme
#define CYCLE			2000 //2000us pour un cycle soit 2ms pour un ticks
#define SECOND			1000000/CYCLE

#define NBR_PAGE		2 //nombre de page de la vue principal

//------------------------------------------------------------------------------------------------------------------------
/*Definition de l'ordre de rangement des ELC en mémoire*/
#define	AILERONS			0
#define	PROFONDEUR			1
#define	DERIVE				2
#define	GAZ				3
#define	AUX1				4
#define	AUX2				5
#define	MX1				6
#define	MX2				7
#define	MX3				8
#define	MX4				9
#define	MX5				10
#define	MX6				11
#define	PLUS				12
#define	MOINS				13
#define	MULTIPLI			14
#define	DIVISE				15
#define PLUS_UP				16
#define PLUS_DOWN			17
#define MOINS_UP			18
#define MOINS_DOWN			19
#define SUPERIEUR			20
#define INFERIEUR			21
#define PT1					1
#define PT2					2
#define PT3					3
#define LEN_LISTE_NOM_EX	25	//Taille de la liste pour la déclaration

/*Valeur des directions par defaut pour le montage courant*/
#define REVERSE_AILERONS	1
#define REVERSE_DERIVE		1
#define REVERSE_PROFONDEUR  1
#define REVERSE_GAZ			1

//------------------------------------------------------------------------------------------------------------------------
//--Definition des infos pour le model
#define NBR_EX				6		//Nombre des Elements de commande 
/*R*/ #define R_EX_REVERSE	0		//Réglage du Reverse 
/*R*/ #define R_EX_PT1		1		//Réglage du PT1
/*R*/ #define R_EX_PT2		2		//Réglage du PT2
/*R*/ #define R_EX_PT3		3		//Réglage du PT3
/*R*/ #define R_EX_COURSE	4		//Réglage du Course
/*R*/ #define R_EX_TRIMS	4
/*R*/ #define R_EX_EXPO		5		//Réglage Expo
/*R*/ #define R_EX_TC		5		//Réglage de la valeur de coupure TC	
/*R*/ #define NBR_R_EX		6		//Nombre de réglage EX

#define NBR_MX				6		//definition du nombre de Mixage
/*R*/ #define R_MX_IN1		0		//Réglage du choix de l'entré 1
/*R*/ #define R_MX_PC1		1		//Réglage du choix du %
/*R*/ #define R_MX_OPE		2		//Réglage du choix de l'opération + - * /
/*R*/ #define R_MX_IN2		3		//Réglage du choix de l'entré 1
/*R*/ #define R_MX_PC2		4		//Réglage du choix de l'entré 1
/*R*/ #define NBR_R_MX		5		//Nombre de réglage dans les Mixages

#define NBR_VX				6		//definition du nombre de sortie voies.
/*R*/ #define R_VX_OUT		0		//Réglage des VX - voie choisi
/*R*/ #define R_VX_REVERSE	1		// le reverse
/*R*/ #define R_VX_PT1		2		//Le point 1
/*R*/ #define R_VX_PT2		3		//le point 2
/*R*/ #define R_VX_PT3		4		//le point 3
/*R*/ #define NBR_R_VX		5		// Le nombre de réglage


#define S_PROPRIO			8		//Longueur du nom du proprio !!MAX 15 caract!!
#define S_TIME_RC			2		//taille du timer dans la mémoire pour la structure
#define S_NOM				8		//nombre de caractère pour le modèle !!MAX 15 caract!!
#define S_TIME				2		//info de sauvegarde du temps écouler du modèle heures/minutes
/*R*/ #define R_CHRONO_IN	0		//Réglage timer - Voie de déclenchement
/*R*/ #define R_CHRONO_SENS 1		//Réglage du sens de déclenchement
/*R*/ #define R_CHRONO_SEUIL 2		//Réglage Timer seuil de déclenchement
/*R*/ #define R_CHRONO_TIME	3		//Réglage timer Valeur du timer 0 pour OFF, + pour comptage, - pour décomptage.
/*r*/ #define NBR_R_CHRONO	4		//nombre de réglage en Chrono


//------------------------------------------------------------------------------------------------------------------------
#define BACKGROUND_CYCLE	5500	//Temp mesurer avec les Serial.print micros()

//------------------------------------------------------------------------------------------------------------------------
//----Definition des elements lier a la radio et sauvegarder en EEPROM
#define EE_START_MODEL		100

//0<-Nom proprio->8<-Etalonage des elc->32<-attribution des ELC vers EX->38<-Numero du model a charger->39<-Valeur du temps de la radio->41<-Seuil de détection de la batterie->42<-Valeur du contrast->43
#define  EE_PROPRIO			0								//0 a 7 S_PROPRIO=8 caractères
#define  EE_ETAL_ELC		(EE_PROPRIO+S_PROPRIO)				//8
#define  EE_DIREC_ELC		(EE_ETAL_ELC + ((NBR_ANA*3)*2))		//8+((6*3)*2)= 44- 6 voie ana avec 3 valeur (min, centre, max) mais sur 16bits donc deux bytes EEProms
#define  EE_NUM_MODEL		(EE_DIREC_ELC+NBR_EX)				//44+6=50
#define  EE_TIME_RC			(EE_NUM_MODEL+1)					//50+1=51 
#define  EE_S_BAT			(EE_TIME_RC+S_TIME_RC)					//51+2=53
#define  EE_CONTR			(EE_S_BAT+1)							//53+1=54
#define  EE_END_RADIO		(EE_CONTR+1)						//54+1=55

//128 bytes par model, sur 924 (1024-100) soit maxi 7 modeles (de 0 a 6)
//0<-NOM->8<-EX_reglage->44<-MX_reglage->94<-VX_reglage->124<-Timer_reglage->126<-Temp_model->128
#define  EE_NOM				0								//0
#define  EE_EX_REGL			(EE_NOM+S_NOM)					//8
#define  EE_MX_REGL			(EE_EX_REGL+(NBR_EX*6))			//8+6*6=44
#define  EE_VX_REGL			(EE_MX_REGL+(NBR_MX*5))			//44+5*6=94
#define  EE_TIMER			(EE_VX_REGL+(NBR_VX*5))			//94+6*5=124
#define  EE_TIME			(EE_TIMER+NBR_R_CHRONO)				//124+3=126
#define  EE_END_MODEL		(EE_TIME+S_TIME)			//126+2=128	
#define  EE_LEN_MODEL		EE_END_MODEL

//------------------------------------------------------------------------------------------------------------------------
#define NBR_LIGNE_MAX		5 // nombre de ligne maximum de la zone du menu. exclus le titre
/*Information définissant les type de caractère possible dans le GLCD*/
#define Taille_MENU			GLCD_P_COMPACT // ou GLC_P_NORMAL /*Taille du menu*/
#define GLCD_NORMAL			1
#define GLCD_GRAS			2
#define GLCD_INVERSE		3
#define GLCD_INVERSE_GRAS	4
#define GLCD_P_NORMAL		0		//Valeur pour la taille des police en normal
#define GLCD_P_COMPACT		1		// ou en mode compact

//--Infos definissant le menu réglages et les commandent possible
#define	 TITRE				0  //commande pour info titre
#define  RETOUR				50 //commande retour
#define  INVISIBLE			52	//commande de masquage des valeurs
#define  VISIBLE			51	//
#define  TOR				53 //valeurs entre 2 points
#define  ANA				54 //Valeur varient entre 2 points
#define  TXT				55 //affichage du text en loop
#define  TR					56 //affichage de la valeur Temp réel pour voir l'évolution en fonction des modifications


char Affichage_Menu(struct Menu_Base Affichage[],void (*Valeur_Temps_Reel)(void)); //declarer ici car le compilo Arduino ne le voit pas
void Affichage_Reglage(struct Reglage_Base Affichage[],char Valeurs[],char* Texte[], void (*Valeur_Temps_Reel)(void) ); //declarer ici car le compilo Arduino ne le voit pas
void Affichage_Nom(const char* Titre, char Nom[], char Len_Nom);
