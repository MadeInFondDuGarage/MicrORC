/*Main code page
 Petit logiciel qui vas avec le montage arduino plus nokia 3310 ou équivalent
 joystick de manipulation pour les menus
 possibilité d'extension temps qu'il y a de la place
 de base:
 Oscilloscope deux voies de 0 a 5volt uniquement 
 visualisateur de valeur ana 4 valeurs en tout maxi 5volt aussi
 visu de niveau logique pour analyse de signaux
 écoute de réseau pour par exemple le spi ou i2c, ou une liaison série simple
 */
/*
Todo 
mise en place du calcul d'exponitiel
mise en place de la liste des nom
mise en place destrims
mise en place du buzzer
mise en place des bp.
etudiez les mouvements lent

*/
#include <avr/pgmspace.h>
#include <EEPROM.h>


//------------------------------------------------------------------------------------------------------------------------
//----defintion des ana pour infos uniquement
#define BATT  0
#define EC1  1
#define EC2  2
#define EC3  3
#define EC4  4
#define AUX1  5
#define AUX2  6
#define AUX3  7

//----defintion des I/O

#define BUZZER 13 //sortie buzzer


#define BP_TC 10 //bp du manche de throttle cut
#define BP_DR 11 //bp du manche pour le dual rate


#define CONTRAST 0xB8 //plus la valeur est grande plus le contraste est important idélement entre B0 et B9
#define PIN_RESET 9  // LCD RST .... Pin 1
#define PIN_SCE   8  // LCD CS  .... Pin 3
#define PIN_DC    7  // LCD Dat/Com. Pin 5
#define PIN_SDIN  6  // LCD SPIDat . Pin 6
#define PIN_SCLK  5  // LCD SPIClk . Pin 4

#define ROT_A    4 //rotary encoder canal A
#define ROT_B    3 //rotary encoder canal B
#define ROT_ENT  2 //rotary encoder enter

//----Definition pour les ticks systeme
#define CYCLE  2000//2000us pour un cycle soit 2ms pour un ticks
#define SECOND 1000000/CYCLE
static byte Ticks;//pour le lancement cyclique d'un certain nombre de truc tout les 2ms
static byte seconde[2],minute,heure;//valeur pour les secondes
static int cycle_scd; //compte tour pour les secondes
static byte alarmes;//byte pour les diverse alarme  //-0:Seuil bas batteries
enum{
  BATTERIE,
  CHRONO,
  BP
};
//----Définition pour l'écran et les menu
static char Jx, Jy, Ent,Ch; //infos pour le joystick -> en char pour avoir une version signé
static int xy;

//----Info définissant le menu principal
//--Infos definissant le menu réglages eet les commandent possible
#define CMD_REG 50 // plage pour les valeur de commande entre 101 et 127 maxi. debut a 120 pour l'instant
enum{
  RETOUR = CMD_REG, //commande retour
  VISIBLE = CMD_REG+1,//commande de visibilité des valeurs
  INVISIBLE= CMD_REG+2,//commande de masquage des valeurs
  TOR= CMD_REG+3, //valeurs entre 2 points 
  ANA= CMD_REG+4, //Valeur varient entre 2 points
  TXT = CMD_REG+5, //affichage du text en loop
  TR= CMD_REG+6 //affichage de la valeur Temp réel pour voir l'évolution en fonction des modifications
};

char* M_menu[]={
  "Model",
  "Select",
  "Radio"
}; 

void (*M_menu_funct[])(void) = {
  Model, 
  Select,
  Radio
};


//--Definition pour les entrée ana
#define NBR_ANA 5 //nombre de voies ana en entré de l'arduino +1 pour le zéro

static char ELC[NBR_ANA];//valeurs des elements de commande en -100% +100%
static int B_ELC[NBR_ANA];//valeur brute de l'ELC
static int E_ELC[NBR_ANA*2];//Etallonage 8 valeurs min /maxi par voie mini v1 maxi v1 puis v2 etc


//--Defintion pour les EX
#define NBR_EX 5 //Nombre des Elements de commande
static char Dir_ELC[NBR_EX];//direction des ELC Ex[1]=ELC[Dir_ELC[1]] renvoie pour le manche 1=Ailerons la valeur de l'ELC N° 1
char* Nom_ex[]={
  "Ailerons",
  "Profondeur",
  "Derive",
  "Gaz",
  "Aux1",
  "Mx1",
  "Mx2",
  "Mx3",
  "Mx4",
  "Mx5",
  "Mx6",
  " + ",
  " - ",
  " * ",
  " /"
};


static char EX[NBR_EX];//valeur des Ex apres traitement remis sur -100/0/+100
static char Ex_reglage[NBR_EX][6];//valeur des réglages des ailerons, profondeur, derive, gaz 6 valeurs pour reverse,pt1,pt2,pt3,dr,expo
static byte Dual_Rate; //dual rate, valeurs pour l'activation ou non. appui sur le manche de la radio valeur 0 pour non actif, 1 pour actif
static byte Throttle_Cut; //idem au dessus 0 pour couper les gaz, 1 pour le remettre en service

//--Definiton pour les mixage
#define NBR_MX 6 //definition du nombre de mixage
static char MX[NBR_MX];
static char Mx_reglage[NBR_MX][5];

//--Defintion pour les VX (voie de sortie vers le rx)
#define NBR_VX 6 //definition du nombre de sortie voies.
static char VX[NBR_VX];
static char Vx_reglage[NBR_VX][5]; //valeur pour l'attribution, le sens, les 3 points


static char Nom_proprio[8];//nom du proprio

static byte S_Bat;//seuil d'alarme de la batterie

static byte Time_RC[2];//valeur du temps de fonctionnement global de la radio a sauver en eeprom tout les 1/4d'heure?
static byte Batterie; //Valeur de la batteri a afficher

static byte DSM2;

//---------Infos définissant les modele issue de l'EEPROM 110 bytes utilisert sur 1024 - 100 pour les bases de la radio soit maxi 8 m

word Start_model; //zone du démarrage de la sauvegarde 
static byte Time[2];//temps definissant le modèle
static char Timer[4]; //Minute seconde, voies de declenchement, seuil de marche. compte a rebour obligatoire
static char Chrono[2];//valeur temps réel pour le timer

static byte Num_model; //numéro du modele
enum{
  EE_NOM=0,//le 0 etant le Numéro du modele et me permet de savoir si il existe
  EE_EX_REGL=EE_NOM+9,
  EE_MX_REGL=EE_EX_REGL+(NBR_EX*6),
  EE_VX_REGL=EE_MX_REGL+(NBR_MX*5),
  EE_TIMER=EE_VX_REGL+(NBR_VX*5),
  EE_TIME=EE_TIMER+4
};
#define LEN_MODEL EE_EX_REGL+(NBR_EX*6)+(NBR_MX*5)+(NBR_VX*5)+4+2//2 pour les infos du temps modèles

static char Nom_model[8]; //nom du model

//----Definition des elements lier a la radio
#define START_RADIO 0 //demarrage pour les sauvegarde en eeproms
enum{
  PROPRIO = START_RADIO,
  ETAL_ELC = PROPRIO + 9, //*4 car il ya deux valeurs par voies et sur deux bytes
  DIREC_ELC= ETAL_ELC + NBR_ANA*4+1, //un direction par voies
  S_BAT=DIREC_ELC+NBR_EX+1,
  NUM_MODEL=S_BAT+1,
  TIME = NUM_MODEL + 1
};

//------------------------------------------------------------------------------------------------------------------------

void setup(void)
{

  GlcdInitialise();
  GlcdClear();

  char Str[1];

  Serial.begin(125000);//activation du serial pour le module DSM2 a mettre a 125000

  pinMode(ROT_A, INPUT);
  digitalWrite(ROT_A, HIGH);
  pinMode(ROT_B, INPUT);
  digitalWrite(ROT_B, HIGH);
  pinMode(ROT_ENT, INPUT);
  digitalWrite(ROT_ENT, HIGH);
  
  pinMode(BP_DR, INPUT);
  digitalWrite(BP_DR, HIGH);
  pinMode(BP_TC, INPUT);
  digitalWrite(BP_TC, HIGH);
  
  Charge_Radio(); //charge les valeurs de la radio

  GlcdCurseur(0,0);
  GlcdString("Bonjour,",1);
  GlcdCurseur(0,1);
  GlcdLenString(Nom_proprio,1,8);
  GlcdCurseur(0,2);
  GlcdString("Chargement",1);
  GlcdCurseur(0,3);
  GlcdString("Num:",1);
  GlcdString(itoa(Num_model,Str,DEC),1);

  //valeur par defaut temps que pas les bp et trims
  Dual_Rate=0; //dual rate desactive
  Throttle_Cut=1; //moteur desactivé

  //on charge le modèle en question
  Start_model=100+Num_model*(LEN_MODEL);
  Charge_Model();
show_1(LEN_MODEL);
show_1(Start_model);

  GlcdCurseur(0,4);
  GlcdLenString(Nom_model,1,8);

  delay(3000);

  GlcdClear();

    //passage en mode bind si appui sur le joystick au démarrage
  if(digitalRead(ROT_ENT)==0){
    DSM2bind_lp4dsm();

 

  }
  
  //demarrage des interruptions
  ICR1=CYCLE; //pour le démarrage; juste en débordement
  TCCR1A= _BV(WGM11);
  TCCR1B= _BV(WGM13) | _BV(WGM12) | _BV(CS11);
  TIMSK1 = _BV(TOIE1);

}

void loop(void)

{ 

  byte mode_prog;//valeur du nombre de seconde en appui sur jx pour rentrer en mode prog
  char Str[4];
  char temps=1;
  

  while(1)// Ce menu étant la racine on ne peut pas en sortir
  { 

//-----------------------------------------------------Debut zone temps non critique 

//Gestion des sauvegarde du temps model tous les 15 minutes pour evite d'écrire trop souvent en eeprom
    byte go_time_rc;//mot pour la sauvegarde sur un seul cyle
    if(Time_RC[0]==0 || Time_RC[0]==15 || Time_RC[0]==30 || Time_RC[0]==45){
      go_time_rc=1;
    }//je lance l'autorisation de sauvegarde
    if(Time_RC[0]==1 || Time_RC[0]==16 || Time_RC[0]==31 || Time_RC[0]==46){
      if(go_time_rc==1){
        go_time_rc=0;
        //sauvegarde du temps radio
        EEPROM.write(TIME,Time_RC[0]);
        EEPROM.write(TIME + 1 ,Time_RC[1]);
        //Sauvegarde du temps modèle
        word Start_timer=Start_model + EE_TIME; //* par le nombre de byte en tout
        EEPROM.write(Start_timer,Time[0]);
        EEPROM.write(Start_timer + 1 ,Time[1]);
      }
    } //je fait cela pour être sur de n'écrire qu'une seul fois par quart d'heure sinon on flingue l'eeprom.

//Gestion des sauvegarde du temps model tous les 15 minutes pour evite d'écrire trop souvent en eeprom FIN

//Gestion affichage nom et numéro
    //affichage du nom du modèle en haut avec le N°
    GlcdCurseur(0,0);
    GlcdString("N:",1);
    GlcdString(itoa(Num_model,Str,DEC),1);    
    GlcdString(">",1);
    GlcdLenString(Nom_model,1,8);

    //Affichage de la batteries
    byte dix,unit;
    dix=Batterie/10;
    unit=Batterie-(dix*10);
    if(Batterie<S_Bat){//gestin de la batterie faible.
      bitSet(alarmes,0);
      temps=3;
    }
    else{
      temps=1;    }//mise a 1 pour le futur traitement par le hp.

    GlcdCurseur(2,1);
    GlcdString(itoa(dix,Str,DEC),temps);
    GlcdString(",",temps);
    GlcdString(itoa(unit,Str,DEC),temps);
    GlcdString("v",temps);

    //affichage du temps modèles
    GlcdCurseur(9,1);
    GlcdString(itoa(Time[1],Str,DEC),1);
    GlcdString("h",1);
    GlcdString(itoa(Time[0],Str,DEC),1);
    GlcdString("m",1);
    if(seconde[0]%2){
      GlcdString("s",1);
    }
    else{
      GlcdString(" ",1);
    }
    GlcdString(" ",1);

    GlcdCurseur(0,2);
    GlcdString(itoa(DSM2%99,Str,DEC),1);

//Gestion affichage nom et numéro FIN

//gestion du chrono/timer
    if(EX[(Timer[0])]>Timer[1]){//declenchment atteind
      //mise a jour de la valeur du chrono
      if(Timer[2]<0){//je decompte

        if(seconde[1]>0){
          seconde[1]=0;
          Chrono[0]--;
        }   
        if(Chrono[0]>59 || Chrono[0]<0 ){
          Chrono[1]--;
          Chrono[0]=59;
          temps=1;
        }  
        if(Chrono[1]==0 && Chrono[0]==0){//remise a zéro
          Chrono[0]=0;
          Chrono[1]=Timer[2]*-1;
          bitClear(alarmes,CHRONO);
        }
        if(Chrono[1]==0 && Chrono[0]<10){
          bitSet(alarmes,CHRONO);//lancement de l'alarme
          temps=3;
        }

      }
      else{

        if(seconde[1]>0){
          seconde[1]=0;
          Chrono[0]++;
          temps=1;
        }
        if(Chrono[0]>59){
          Chrono[1]++;
          Chrono[0]=0;
        }
        if(Chrono[1]==Timer[2] || Chrono[1]>Timer[2]){
          //je suis en alarme..
          bitSet(alarmes,CHRONO);
          temps=3;
          //Je continue a compter apres l'alarme en cours si je desire voler a fond d'accu
        }
      }
    }
//gestion du chrono/timer FIN

//---Gestion des sons des differentes alarmes
  if(seconde[0]%2){
    if(bitRead(alarmes,BATTERIE)==1){//alarmes batterie
      bitClear(alarmes,BATTERIE);
      tone(BUZZER,2000,10);
    }
    if(bitRead(alarmes,CHRONO)==1){//alarme chrono
      bitClear(alarmes,CHRONO);
      tone(BUZZER,5000,60);
      tone(BUZZER,3500,30);
    }
  }
  if(bitRead(alarmes,BP)==1){//bip pour les bp des manches
    bitClear(alarmes,BP);
    tone(BUZZER,5000,10);
  }

//---Gestion des sons des differentes alarmes FIN

//---Gestion de l'affichage du chrono
    GlcdCurseur(7,2);

    if(Timer[2]<0){
      GlcdASCII(0x81,1);//affiche la flche vers le bas  
    }
    else{
      GlcdASCII(0x80,1);//affiche la fleche vers le haut
    }

    GlcdString(" ",1);

    GlcdString(itoa(Chrono[1],Str,DEC),temps);
    GlcdString("m",temps);
    GlcdString(itoa(Chrono[0],Str,DEC),temps);
    GlcdString("s",temps);
    GlcdString(" ",temps);
//---Gestion de l'affichage du chrono FIN

//---Gestion de l'affichage des dr, tc et elc
    GlcdCurseur(2,3);
    if(Dual_Rate==1){
      GlcdString("D/R",1);
    }
    else{
      GlcdString("   ",1);
    }

    GlcdCurseur(8,3);
    if(Throttle_Cut==1){
      GlcdString("Th Cut",1);
    }
    else{
      GlcdString("      ",1);
    }

    //affichage des valeurs des manches 
    GlcdCurseur(0,4);
    GlcdLenString(Nom_ex[0],1,3);
    GlcdString(itoa(EX[0],Str,DEC),1);
    GlcdString(" ",1);
    GlcdgotoXY(42,4);
    GlcdLenString(Nom_ex[1],1,3);
    GlcdString(itoa(EX[1],Str,DEC),1);
    GlcdString(" ",1);
    GlcdCurseur(0,5);
    GlcdLenString(Nom_ex[2],1,3);
    GlcdString(itoa(EX[2],Str,DEC),1);
    GlcdString(" ",1);
    GlcdgotoXY(42,5);
    GlcdLenString(Nom_ex[3],1,3);
    GlcdString(itoa(EX[3],Str,DEC),1);    
    GlcdString(" ",1);
//---Gestion de l'affichage des dr, tc et elc FIN

//---Gestion des raz des compteur
    Joystick(Jx,Jy,Ent,Ch);
    if(Ent==1){
      if(Timer[2]<0){//je decompte
        Chrono[0]=0;
        Chrono[1]=Timer[2]*-1;
      }
      else{
        Chrono[0]=0;
        Chrono[1]=0;
      }
      bitClear(alarmes,CHRONO);
    }
    if(Jx==0){
      mode_prog=seconde[0];
    }//je sauve le nombre de seconde courante
//---Gestion des raz des compteur FIN

//---Appel du menu
    if((Jx==1 || Jx==-1))  {// && seconde[0]>mode_prog+2){
      char Menu_Index = Menu("Menu",M_menu,3);      
      if(Menu_Index!=RETOUR){
        (*M_menu_funct[Menu_Index])();
      }
      GlcdClear();
    }
//---Appel du menu FIN
  }


  //arret des interruptions
  TCCR1A = 0;
  TCCR1B &= ~_BV(WGM13) | ~_BV(WGM12) | ~_BV(CS11); //je desactive uniquement le timer 1 pour garder les autres en marches, sinon, plus d'entré ppm, et plus de milli() et co..
  TIMSK1 &= ~_BV(TOIE1) | ~_BV(OCIE1A);          

}


ISR (TIMER1_OVF_vect){ //vecteur d'interruption débordement
  byte sreg;
  sreg=SREG; //je sauvegarde les registres
  cycle_scd++;

  if(cycle_scd==SECOND){
    cycle_scd=0;
    seconde[0]++;
    seconde[1]++;
  }
  if(seconde[0]>59){
    seconde[0]=0;
    minute++;
    Time_RC[0]++;
    Time[0]++;
  }
  if(minute>59){
    minute=0;
    heure++;
    Time_RC[0]=0;
    Time_RC[1]++;
  }
  if(heure>24){
    heure=0;
  }
  if(Time[0]>59){
    Time[0]=0;
    Time[1]++;
  }

  //lancement des cycles ana et calcul
  if(Ticks==0){
    Ana_int();
  }//aquisition des entrées ana

  if(Ticks==2){
    //    Start_model=100+Num_model*(LEN_MODEL); //mise a jour des valeur du model pour sauvegarde
    Ex_int();
  }//gestion des Ex

  if(Ticks==4){
    Mx_int();
  }//gestion des mixage Mx

  if(Ticks==6){
    Vx_int();
  }//gestion des sortie Vx 

  if(Ticks==8){
    Alarmes_int(); //vide mais peut etre utile plus tard
  }

  if(Ticks==15){
    DSM2view_out_lp4dsm();
  }

  if(Ticks==20){
    DSM2_out_lp4dsm();
  }

  Ticks++;
  if(Ticks==21){
    Ticks=0;
  }

  //  show_1(freeRam());

  SREG=sreg;
}

int freeRam () {
  extern int __heap_start, *__brkval; 
  int v; 
  return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval); 
}











