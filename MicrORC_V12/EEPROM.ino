void Charge_Radio(void){

 //--Nom du proprio
  byte Err=0;
  for(byte i=EE_PROPRIO; i<(S_PROPRIO+EE_PROPRIO);i++){
    Radio.Nom_proprio[i]=EEPROM.read(i);
    if(Radio.Nom_proprio[i] >0x80 || Radio.Nom_proprio[i] <0x20 ){
      Err=1;
    }
  }  
  if(Err==1){
    Radio.Nom_proprio[0]='M';
    Radio.Nom_proprio[1]='i';
    Radio.Nom_proprio[2]='c';
    Radio.Nom_proprio[3]='r';
    Radio.Nom_proprio[4]='O';
    Radio.Nom_proprio[5]='R';
    Radio.Nom_proprio[6]='C';
    Radio.Nom_proprio[7]=' ';
  }

  //--Etallonnage des ELC
  byte j=0;
  for(byte i=0; i<(NBR_ANA);i++)
	{	
		Radio.B_ELC[i].Mini=EEPROMReadInt(j+EE_ETAL_ELC);
		j+=2;
		Radio.B_ELC[i].Centre=EEPROMReadInt(j+EE_ETAL_ELC);
		j+=2;
		Radio.B_ELC[i].Maxi=EEPROMReadInt(j+EE_ETAL_ELC);
		j+=2;		
		if(Radio.B_ELC[i].Maxi>1023){Radio.B_ELC[i].Maxi=1023;}
	}//8 valeurs min /maxi par voie mini v1 centre maxi v1 puis v2 etc


  //--Attribution des voies
  for(byte i=0; i<NBR_EX;i++){
    MonModel.Dir[i]=EEPROM.read(i+EE_DIREC_ELC);
    if(MonModel.Dir[i]>NBR_EX){
      MonModel.Dir[i]=0;
    }
  }//direction des ELC Ex[1]=ELC[Dir_ELC[1]] renvoie pour le manche 1=Ailerons la valeur de l'ELC N° 1; Le 0 est une valeurs pour un fixe
	
  //--Numéro du model courant
  MonModel.Num_model=EEPROM.read(EE_NUM_MODEL);//Num_model; //numéro du modele
  if(MonModel.Num_model>7){MonModel.Num_model=0;Raz();Sauv_Radio();}//si j'ai un numéro bidon je reset le model --AVOIR pour renvoyer plutot sur la selection d'un nouveau model

 
   //--Seuil de la batterie
  Radio.Batterie.Seuil=(char)EEPROM.read(EE_S_BAT);//S_Bat;//seuil d'alarme de la batterie
  if((byte)Radio.Batterie.Seuil > MAX_VSEUIL || (byte)Radio.Batterie.Seuil < MIN_VSEUIL){
    Radio.Batterie.Seuil=(char)DEFAULT_VSEUIL;
  }
  
  Radio.Contraste[0]=EEPROM.read(EE_CONTR);
  if(Radio.Contraste[0] > -56 || (byte)Radio.Contraste[0] < -80){
	 GlcdWrite( 0, 0x21 );  // LCD Extended Commands.
	 GlcdWrite( 0, GLCD_CONTRAST );  // Set LCD Vop (Contrast).
	 GlcdWrite(LOW, 0x20);
	 GlcdWrite(LOW, 0x0C);
	 Radio.Contraste[0]=-65;
	 EEPROM.write(EE_CONTR,(byte)Radio.Contraste[0]);
  }
}

void Charge_Model(void){

  //--Chargement du nom du modèle
  //--Nom du model
  word Start;
  
   //mise a jour des valeur du model pour sauvegarde
  
  Start = EE_START_MODEL +(MonModel.Num_model*EE_LEN_MODEL) + EE_NOM;// par le nombre de byte en tout
 
  for(byte i=0; i<8;i++){
    MonModel.Nom_model[i]=EEPROM.read(i+Start);
    }  

 //--chargement des infos Ex et mise en forme
  char temps;  
  Start=EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_EX_REGL; //* par le nombre de byte en tout
 
  for(byte channel=0;channel<NBR_EX;channel++){
    
    for(byte regl=0;regl<NBR_R_EX;regl++){
      temps=EEPROM.read(Start);
      if(regl==0){
        temps=0; //réglage sauvegarde du reverse. peut être utilisé pour autre chose 
      }//pour le reverse
      if(regl==1 && (temps > 100 || temps <-100)){
        temps=-100;
      }//pour le pt1
      if(regl==2 && (temps > 100 || temps <-100)){
        temps=0;
      }//Pour le pt2
      if(regl==3 && (temps > 100 || temps <-100)){
        temps=+100;
      }//pour le pt3
	  if(channel!=GAZ)
		 {
		  if(regl==4 && (temps > 100 || temps <1)){
			temps=100;
		  }//pour la course
		  if(regl==5 && (temps > 100 || temps <0)){
				temps=0;
		  }//pour l'expo
	  }else
	  	 {
			if(regl==4 && (temps > PT3 || temps <PT1)){
				temps=PT1;
			}//pour le trims
			if(regl==5 && (temps > 100 || temps <-100)){
				temps=0;
			}//pour la valeur du cut
		}
      MonModel.EX[channel].Reglages[regl]=temps;
      Start++;
    }
    
  }

  //chargement des Mx et mise en formes (mixage)
  Start=EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_MX_REGL; //* par le nombre de byte en tout
 
  for(byte channel=0;channel<NBR_MX;channel++){
    
    for(byte regl=0;regl<5;regl++){
      temps=EEPROM.read(Start);
      if(regl==0 && (temps > MX6 || temps < AILERONS)){
        temps=AILERONS;
      }//pour le in1
      if(regl==1 && (temps < -100 || temps >100)){
        temps=0;
      }//pour la course 1
      if(regl==2 && (temps > LEN_LISTE_NOM_EX-1 || temps < PLUS)){
        temps=PLUS;
      }//pour l'opération
      if(regl==3 && (temps > MX6 || temps <AILERONS)){
        temps=AILERONS;
      }//pour le in2
      if(regl==4 && (temps < -100 || temps >100)){
        temps=0;
      }//pour la course2
      MonModel.MX[channel].Reglages[regl]=temps;
      Start++;
          
    }
      
  }
  
  //chargement des Vx et mise en formes
  Start=EE_START_MODEL +(MonModel.Num_model*EE_LEN_MODEL)+ EE_VX_REGL; //* par le nombre de byte en tout

  for(byte channel=0;channel<NBR_VX;channel++){
     
    for(byte regl=0;regl<5;regl++){
      temps=EEPROM.read(Start);
      MonModel.VX[channel].Reglages[regl]=temps;
      Start++;
      
    }
 
  }

  //--chargement du temps model
  Start=EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_TIME; //* par le nombre de byte en tout
   
  MonModel.Time.Minutes=EEPROM.read(Start);//récupération des minutes
  MonModel.Time.Heures=EEPROM.read(Start +1 );//récupération des heures
 
  
  //recuperation du timer 
  Start = EE_START_MODEL +(MonModel.Num_model*EE_LEN_MODEL)+ EE_TIMER;// par le nombre de byte en tout
  for(byte i=0; i<NBR_R_CHRONO;i++){
  MonModel.Chrono.Reglages[i]= EEPROM.read(Start+i);
 
  }
  
  //mise a jour de la valeur du chrono
  if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){//je decompte
  MonModel.Chrono.Secondes=0;
  MonModel.Chrono.Minutes=MonModel.Chrono.Reglages[R_CHRONO_TIME]*-1;
  }else{
  MonModel.Chrono.Minutes=0;
  MonModel.Chrono.Secondes=0;
  }

  
}

void Sauv_Radio(void){
  /*Sauvegarde des definitions lier a la radio*/

	Sauv_Proprio();
  
	Sauv_E_EX();
	
	Sauv_ELC();
 
	Sauv_Num();
 
	Sauv_VBAT();

	Sauv_Contrast();
 }
 
 void Sauv_Proprio(void)
 {
//Je sauvegarde le nouveau nom
for(byte i=0; i<8;i++){
	EEPROM.write(i+EE_PROPRIO,Radio.Nom_proprio[i]);
}
Sauv_View(T_NOM_PROPRIO);
 }

void Sauv_E_EX(void)
{
  //--Etallonnage des ELC
  byte j=0;
  for(byte i=0; i<NBR_ANA;i++){
	  EEPROMWriteInt(j+EE_ETAL_ELC,Radio.B_ELC[i].Mini);
	  j+=2;
	  EEPROMWriteInt(j+EE_ETAL_ELC,Radio.B_ELC[i].Centre);
	  j+=2;
	  EEPROMWriteInt(j+EE_ETAL_ELC,Radio.B_ELC[i].Maxi);
	  j+=2;
  }
  Sauv_View(T_ETALO);
  
}

void Sauv_ELC(void)
{
  //Direction des ELC
  for(byte i=0; i<NBR_EX;i++){
	  EEPROM.write((i+EE_DIREC_ELC),MonModel.Dir[i]);
  }
  Sauv_View(T_ATTRIB);	
}

void Sauv_Num(void)
{
  EEPROM.write(EE_NUM_MODEL,MonModel.Num_model);//Num_model; //numéro du modele 	
}

void Sauv_Contrast(void)
{
	//Valeur du contrast
	EEPROM.write(EE_CONTR,(byte)Radio.Contraste[0]);
	Sauv_View(T_CONTRAST);
}

void Sauv_VBAT(void)
{
  //Seuil de la batterie
  EEPROM.write(EE_S_BAT,(byte)Radio.Batterie.Seuil);
  Sauv_View(T_V_BAT);
}

void Sauv_Nom(void){
  
//sauvegarde du nom du model 
  word Start_Nom = EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_NOM;// par le nombre de byte en tout
  for(byte i=0; i<8;i++){
    EEPROM.write(Start_Nom+i,MonModel.Nom_model[i]);
  }
  Sauv_View(T_NOM);

}

void Sauv_Ex(void){

  //--Je sauvegarde  
  word Start_Ex=EE_START_MODEL + (MonModel.Num_model*EE_LEN_MODEL)+ EE_EX_REGL; //* par le nombre de byte en tout
  for(byte channel=0;channel<NBR_EX;channel++){
    for(byte regl=0;regl<NBR_R_EX;regl++){
      EEPROM.write(Start_Ex,MonModel.EX[channel].Reglages[regl]);
      Start_Ex++;
    }
  }
  Sauv_View(T_EXTX);
}

void Sauv_Mx(void){
    //--Je sauvegarde
  word Start_Mx=EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_MX_REGL; //* par le nombre de byte en tout
  for(byte channel=0;channel<NBR_MX;channel++){
    for(byte regl=0;regl<5;regl++){
      EEPROM.write(Start_Mx,MonModel.MX[channel].Reglages[regl]);
      Start_Mx++;
    }
  }
  Sauv_View(T_MX);
}

void Sauv_Vx(void){
    //--Je sauvegarde  
  word Start_Vx=EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_VX_REGL; //* par le nombre de byte en tout
  for(byte channel=0;channel<NBR_VX;channel++){
    for(byte regl=0;regl<5;regl++){
      EEPROM.write(Start_Vx,MonModel.VX[channel].Reglages[regl]);
      Start_Vx++;
    }
  }
  Sauv_View(T_VXRX);
}

void Sauv_Chrono(void){
//sauvegarde du nom du model 
  word Start_Timer = EE_START_MODEL+(MonModel.Num_model*EE_LEN_MODEL) + EE_TIMER;// par le nombre de byte en tout
  for(byte i=0; i<NBR_R_CHRONO;i++){
    EEPROM.write(Start_Timer+i,MonModel.Chrono.Reglages[i]);
  }
  Sauv_View(T_TIMER);
}

void  Sauv_View(const char *Text){
GlcdClear();
GlcdCurseur(1,2);
GlcdLenString_P(T_SAVE,GLCD_GRAS,5);
GlcdCurseur(0,3);
GlcdString_P(Text,GLCD_NORMAL);
delay(500);
}

//This function will write a 2 byte integer to the eeprom at the specified address and address + 1
void EEPROMWriteInt(int p_address, int p_value)
{
	byte lowByte = ((p_value >> 0) & 0xFF);
	byte highByte = ((p_value >> 8) & 0xFF);

	EEPROM.write(p_address, lowByte);
	EEPROM.write(p_address + 1, highByte);
}

//This function will read a 2 byte integer from the eeprom at the specified address and address + 1
unsigned int EEPROMReadInt(int p_address)
{
	byte lowByte = EEPROM.read(p_address);
	byte highByte = EEPROM.read(p_address + 1);

	return ((lowByte << 0) & 0xFF) + ((highByte << 8) & 0xFF00);
}
