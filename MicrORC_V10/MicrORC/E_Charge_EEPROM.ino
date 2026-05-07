void Charge_Radio(void){

  /*chargement des definitions lier a la radio
   enum{
   PROPRIO = START_RADIO,
   ETAL_ELC = PROPRIO + 9, //*4 car il ya deux valeurs par voies et sur deux bytes
   DIREC_ELC= ETAL_ELC + NBR_ANA*4+1, //un direction par voies
   S_BAT=DIREC_ELC+NBR_EX+1,
   NUM_MODEL=S_BAT+1,
   TIME = NUM_MODEL + 1
   };*/

  //--Nom du proprio
  byte Err=0;
  for(byte i=0; i<8;i++){
    Nom_proprio[i]=EEPROM.read(i);
    if(Nom_proprio[i] >0x80){
      Err=1;
    }//si j'ai un caractère zarbi je charge la valeur par défaut
    if(Nom_proprio[i] <0x20){
      Err=1;
    }  
  }  
  if(Err==1){
    Nom_proprio[0]='M';
    Nom_proprio[1]='i';
    Nom_proprio[2]='c';
    Nom_proprio[3]='r';
    Nom_proprio[4]='O';
    Nom_proprio[5]='R';
    Nom_proprio[6]='C';
    Nom_proprio[7]=' ';
  }


  //--Etallonnage des ELC
  for(byte i=0; i<(NBR_ANA*2);i++){
    E_ELC[i]=(EEPROM.read((i*2)+ETAL_ELC))<<8 | (EEPROM.read((i*2)+ETAL_ELC+1));
    if(E_ELC[i]>1023){
      E_ELC[i]=1023;
    }
  }//8 valeurs min /maxi par voie mini v1 maxi v1 puis v2 etc

  //--Attribution des voies
  for(byte i=0; i<NBR_EX;i++){
    Dir_ELC[i]=EEPROM.read(i+DIREC_ELC);
    if(Dir_ELC[i]>NBR_EX){
      Dir_ELC[i]=i;
    }
  }//direction des ELC Ex[1]=ELC[Dir_ELC[1]] renvoie pour le manche 1=Ailerons la valeur de l'ELC N° 1; Le 0 est une valeurs pour un fixe

  //--Seuil de la batterie
  S_Bat=EEPROM.read(S_BAT);//S_Bat;//seuil d'alarme de la batterie
  if(S_Bat > 60 || S_Bat < 32){
    S_Bat=32;
  }

  //--Numéro du model courant
  Num_model=EEPROM.read(NUM_MODEL);//Num_model; //numéro du modele
  if(Num_model>8){Num_model=0;Raz();}//si j'ai un numéro bidon je reset le model

  //--Sauvegarde du temps radio
  Time_RC[0]=EEPROM.read(TIME);//récupération des minutes
  Time_RC[1]=EEPROM.read(TIME +1 );//récupération des heures

}


void Charge_Model(void){
  //--Chargement du nom du modèle
  //--Nom du model
  byte Err=0;
  
  Start_model=100+Num_model*(LEN_MODEL); //mise a jour des valeur du model pour sauvegarde
  word Start_Nom = Start_model + EE_NOM;// par le nombre de byte en tout
  
  for(byte i=0; i<8;i++){
    Nom_model[i]=EEPROM.read(i+Start_Nom);
  }  

  
  //--chargement des infos Ex et mise en forme
  char temps;  
  word Start_Ex=Start_model + EE_EX_REGL; //* par le nombre de byte en tout
  
  for(byte channel=0;channel<NBR_EX;channel++){
    for(byte regl=0;regl<6;regl++){
      temps=EEPROM.read(Start_Ex);
      if(regl==0 && (temps > 1 || temps <-1)){
        temps=1;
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
      if(regl==4 && (temps > 100 || temps <1)){
        temps=100;
      }//pour la course
      if(regl==5 && (temps > 100 || temps <1)){
        temps=1;
      }//pour l'expo
      Ex_reglage[channel][regl]=temps;
      Start_Ex++;
    }
  }

  //chargement des Vx et mise en formes
  word Start_Mx=Start_model + EE_MX_REGL; //* par le nombre de byte en tout
  
  for(byte channel=0;channel<NBR_MX;channel++){
    for(byte regl=0;regl<5;regl++){
      temps=EEPROM.read(Start_Mx);
      if(regl==0 && (temps > NBR_EX+NBR_MX -1 || temps <0)){
        temps=0;
      }//pour le in1
      if(regl==1 && (temps < -100 || temps >100)){
        temps=0;
      }//pour la course 1
      if(regl==2 && (temps > NBR_EX+NBR_MX +3 || temps <NBR_EX+NBR_MX -1)){
        temps=NBR_EX+NBR_MX;
      }//pour l'opération
      if(regl==3 && (temps > NBR_EX+NBR_MX -1 || temps <0)){
        temps=0;
      }//pour le in2
      if(regl==4 && (temps < -100 || temps >100)){
        temps=0;
      }//pour la course2
      Mx_reglage[channel][regl]=temps;
      Start_Mx++;
    }
  }
  
  
  //chargement des Vx et mise en formes
  word Start_Vx=Start_model + EE_VX_REGL; //* par le nombre de byte en tout
  
  for(byte channel=0;channel<NBR_VX;channel++){
    for(byte regl=0;regl<5;regl++){
      temps=EEPROM.read(Start_Vx);
      if(regl==0 && (temps > NBR_EX+NBR_MX -1 || temps <0)){
        temps=0;
      }//pour le in
      if(regl==1 && (temps > 1 || temps <-1)){
        temps=1;
      }//pour le reverse
      if(regl==2 && (temps > 100 || temps <-100)){
        temps=-100;
      }//Pour le pt1
      if(regl==3 && (temps > 100 || temps <-100)){
        temps=0;
      }//pour le pt2
      if(regl==4 && (temps > 100 || temps <1)){
        temps=100;
      }//pour la pt3
      Vx_reglage[channel][regl]=temps;
      Start_Vx++;
    }
  }

  //--Sauvegarde du temps model
  word Start_timer=Start_model + EE_TIME; //* par le nombre de byte en tout
  Time[0]=EEPROM.read(Start_timer);//récupération des minutes
  Time[1]=EEPROM.read(Start_timer +1 );//récupération des heures
  
  //recuperation du timer 
  Start_timer = Start_model + EE_TIMER;// par le nombre de byte en tout
  for(byte i=0; i<4;i++){
  Timer[i]= EEPROM.read(Start_timer+i);
  }
  
  //mise a jour de la valeur du chrono
  if(Timer[2]<0){//je decompte
  Chrono[0]=0;
  Chrono[1]=Timer[2]*-1;
  }else{
  Chrono[0]=0;
  Chrono[1]=0;
  }

}

