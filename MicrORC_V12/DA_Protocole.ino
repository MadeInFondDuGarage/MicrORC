//protocole DSM2 utilisant un module sur port série sur le TX de l'arduino
//----Defintion pour le Protocole

/*Options DSM2*/
#define DSM2_CYCLE_LONG	//LONG pour 9Ticks (soit 18ms), ou commenter (//)  pour 4 Ticks (soit 8ms) ideal pour les bnf, a tester entre les deux


#if F_CPU==8000000L //Pour du 8Mhz
#define SYNCHRO 7000 //valeur en us SYNCHRO=7000
#define SYNCHRO_PULSE 300 //300 valeur en us
#define MIN_PPM 1000-SYNCHRO_PULSE //valeur en us
#define NEUTRE_PPM 1500-SYNCHRO_PULSE //init uniquement
#define MAX_PPM 2000-SYNCHRO_PULSE //valeur en us
#else	//Pour du 16Mhz
#define SYNCHRO 14000 //valeur en us SYNCHRO=14000
#define SYNCHRO_PULSE 600 //300 valeur en us
#define MIN_PPM 2000-SYNCHRO_PULSE //valeur en us
#define NEUTRE_PPM 3000-SYNCHRO_PULSE //init uniquement
#define MAX_PPM 4000-SYNCHRO_PULSE //valeur en us
#endif

#define PPM_PIN 1


//------------------------------------------------------------------------------------------------------------------------
//------------------------------------------PPM PROTOCOLE----------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------

#ifdef PPM_OUT

static int PPM[6]={NEUTRE_PPM,NEUTRE_PPM,NEUTRE_PPM,NEUTRE_PPM,NEUTRE_PPM,NEUTRE_PPM}; //TRame du PPM avec les valeurs par defaut


void Protocole_Bind(void){ //pour le bind
	//NE DOIT PAS ETRE EFFACER	
}

void Protocole_View_Out(void){ //affichage des infos
	
for(byte i =0; i<6;i++) //14 = (6 channels)*2 
	{
		PPM[i]=map(MonModel.VX[i].Valeurs,-100,100,MIN_PPM,MAX_PPM);
	}
Trame++;
}

void Init_Protocole(void)
{
	pinMode(PPM_PIN, OUTPUT);
	
	ICR1=SYNCHRO; //Pour le premier tour on laisse de la marge
	cbi(TCCR1A,WGM10);
	sbi(TCCR1A,WGM11);
	sbi(TCCR1B,WGM13);
	sbi(TCCR1B,WGM12);
	cbi(TCCR1B,CS10);
	sbi(TCCR1B,CS11);
	cbi(TCCR1B,CS12);
	cbi(TIMSK1,OCIE1A);
	sbi(TIMSK1,TOIE1);
}

ISR (TIMER1_OVF_vect)
{ //overflow interupt
	static byte Channel_PPM,Pulse_PPM;
	if(Channel_PPM>6){Channel_PPM=0;} //Pour le demarrage et l'init
	/*Passage par la synchro pulse intermédiaire*/
	if(Pulse_PPM==0)
		{
		Pulse_PPM=1;
		#ifdef PPM_INVERSE
			digitalWrite(PPM_PIN,LOW);
		#else
			digitalWrite(PPM_PIN,HIGH);
		#endif
		ICR1=SYNCHRO_PULSE;
		}
	/*Envoie de sortie PPM*/
	else
		{
		Pulse_PPM=0;
		#ifdef PPM_INVERSE
		digitalWrite(PPM_PIN,HIGH);
		#else
		digitalWrite(PPM_PIN,LOW);
		#endif
			if(Channel_PPM<6)
			{
			ICR1=PPM[Channel_PPM];
			}
			if(Channel_PPM==6)
			{
			ICR1=SYNCHRO;
			Background();
			}
		Channel_PPM++;
		Trame++;
		}
}

	#endif /*fin de la partie PPM*/

//------------------------------------------------------------------------------------------------------------------------
//------------------------------------------DSM2 PROTOCOLE----------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------
#ifdef DSM2_OUT

static byte DSM2_max=6;                // Nombre maximum de voie envoyer mais peut etre moindre.
static byte DSM2_header[2];
static byte DSM2_base[12] = {0x00,0xAA,0x05,0xFF,0x09,0xFF,0x0D,0xFF,0x13,0x54,0x14,0xAA};
static byte DSM2_trame[] = {0x00,0xAA,0x05,0xFF,0x09,0xFF,0x0D,0xFF,0x13,0x54,0x14,0xAA};
	
void Protocole_Bind(void){ //pour le bind
   
  /*n'existe que pour le dsm2*/
  byte i,j;

  GlcdClear();//j'efface l'écran
  GlcdCurseur(0,1);
  GlcdString_P(T_BIND_1,1);  
  GlcdCurseur(0,2);
  GlcdString_P(T_BIND_2,1);
  DSM2_header[0] = 0x90;   //mise en place du bind. on modifie l'entete. //Mode france 80 
  DSM2_header[1] = 0;
  
  delay(1000);
  j=i=0;
  
  do{
          GlcdCurseur(i%12,4);
          GlcdString(" >> ",1);
          Serial.write(DSM2_header, 2);  //j'envoie l'ensemble
          Serial.write(DSM2_base, 12); //avec les valeur de base 12=au max(6) *2
          delay(14);
          GlcdString("    ",1);
          i++;
          if(i>60){i=0;j++;}
          if(j>50){GlcdCurseur(12,4);GlcdString_P(T_OK,GLCD_NORMAL);delay(1000);break;}
          
  }while(digitalRead(ROT_A));
  
  GlcdClear();
   
}

void Protocole_View_Out(void){ //affichage des infos

  DSM2_header[0] = 0x10;  //Mode france 00
  DSM2_header[1] = 0;
  int pulse; 
          DSM2_max= 6; //limitte le nombre de data entre mini 4 et 6 suivant les entrées
     for (byte i=0; i<6; i++) { // prépare et copie les infos ppm vers dsm
			pulse=map(MonModel.VX[i].Valeurs,-100,100,0,1000);
			pulse=constrain(pulse,0,1023);
			DSM2_trame[i*2]   = (byte)(i<<2) | highByte(pulse); //on le convertie
			DSM2_trame[i*2+1] = lowByte(pulse); 
          }
   Trame++;
}

void DSM2_out_lp4dsm(void){ //transmission du signal sur le tx
  Serial.write(DSM2_header, 2);
  Serial.write(DSM2_trame, DSM2_max*2); 
  Trame++;
}

void Init_Protocole(void)
{
	//config timer1
#if F_CPU==8000000L //8Mhz
#ifdef DSM2_CYCLE_LONG
	ICR1=18000; //standart neutral size pulse pour le premier tour tout est au neutre
#else
	ICR1=8000;
#endif
#else //16Mhz
#ifdef DSM2_CYCLE_LONG
ICR1=36000; //standart neutral size pulse pour le premier tour tout est au neutre
#else
ICR1=16000;
#endif
#endif //end F_CPU select
	cbi(TCCR1A,WGM10);
	sbi(TCCR1A,WGM11);
	sbi(TCCR1B,WGM13);
	sbi(TCCR1B,WGM12);
	cbi(TCCR1B,CS10);
	sbi(TCCR1B,CS11);
	cbi(TCCR1B,CS12);
	cbi(TIMSK1,OCIE1A);
	sbi(TIMSK1,TOIE1);
}

ISR (TIMER1_OVF_vect){ //overflow interupt
	static byte Tour;
#ifdef DSM2_CYCLE_LONG
	Background();
	DSM2_out_lp4dsm();
#else
	if(Tour==1){
	Background();	
	DSM2_out_lp4dsm();
	}else{DSM2_out_lp4dsm();Tour=0;}
	Tour++;
#endif
}

#endif /*fin de la partie DM2*/
