
char* M_select[]={
  "Ouvrir",
  "Raz"
}; 

void (*M_select_funct[])(void) = {
  Ouvrir,
  Raz_Menu
};

char* M_ouvrir[]={
  "0> ",
  "1> ",
  "2> ",
  "3> ",
  "4> ",
  "5> ",
  "6> ",
  "7> "
};

char* M_Raz[]={
  "Raz"
}; 

void (*M_Raz_funct[])(void) = {
  Raz
};

void Select(void){


  while(1)       // Ce menu Ã©tant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Select",M_select,2);      
    if(Menu_Index!=RETOUR){
      (*M_select_funct[Menu_Index])();
    }
    else{
      break;
    }
  }

}

void Ouvrir(void){
  
  char Str1[1];

  while(1)       // Ce menu Ã©tant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Ouvrir",M_ouvrir,8);      
    if(Menu_Index!=RETOUR){
      Num_model=Menu_Index;
      EEPROM.write(NUM_MODEL,Num_model);//Num_model; //numéro du modele 
      Charge_Model();
      delay(500);

      GlcdClear();
      GlcdCurseur(0,2);
      GlcdString("Chargement",1);
      GlcdCurseur(0,3);
      GlcdString("Num:",1);
      GlcdString(itoa(Num_model,Str1,DEC),1);
      GlcdCurseur(0,4);
      GlcdLenString(Nom_model,1,8);
      delay(1000);

      break;
    }
    else{
      break;
    }
  }

}




void Raz_Menu(void){

  while(1)       // Ce menu Ã©tant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Raz ?",M_Raz,1);      
    if(Menu_Index!=RETOUR){
      (*M_Raz_funct[Menu_Index])();
    }
    else{
      break;
    }
  }
}

void Raz(void){

  //--Attribution des voies
  for(byte i=0; i<NBR_EX;i++){
    Dir_ELC[i]=i;
  }

  //--Nom du modÃ¨le
  Nom_model[0]='M';
  Nom_model[1]='y';
  Nom_model[2]=' ';
  Nom_model[3]='p';
  Nom_model[4]='l';
  Nom_model[5]='a';
  Nom_model[6]='n';
  Nom_model[7]='e';


  //--Sauvegarde du temps radio
  Time[0]=0;//raz des minutes
  Time[1]=0;//raz des heures

  for(byte channel=0;channel<NBR_EX;channel++){
    Ex_reglage[channel][0]=1;
    Ex_reglage[channel][1]=-100;
    Ex_reglage[channel][2]=0;
    Ex_reglage[channel][3]=100;
    Ex_reglage[channel][4]=100;
    Ex_reglage[channel][5]=0;
  }

  for(byte channel=0;channel<NBR_MX;channel++){
    Mx_reglage[channel][0]=0;//ailerons par défaut
    Mx_reglage[channel][1]=0;//course a zéro
    Mx_reglage[channel][2]=NBR_EX+NBR_MX;//+ par défaut
    Mx_reglage[channel][3]=0;
    Mx_reglage[channel][4]=0;
  }

  for(byte channel=0;channel<NBR_VX;channel++){
    if(channel<NBR_EX){
      Vx_reglage[channel][0]=channel;
      Vx_reglage[channel][1]=1;
    }
    else{
      Vx_reglage[channel][0]=0;
      Vx_reglage[channel][1]=0; //ici zéro pour desactiver la sortie par defaut au dela du nombre d'EX si existe
    }
    Vx_reglage[channel][2]=-100;
    Vx_reglage[channel][3]=0;
    Vx_reglage[channel][4]=100;
  }

  Timer[0]=3;//Gaz par défaut
  Timer[1]=-90;//valeur de déclenchement
  Timer[2]=5;//5minutes
  Timer[3]=0;//0secondes

  //en sortie je reinitialise le modèle en cours pour tous les paramètres en mode défaut
  Sauv_Nom();
  Sauv_Ex();
  Sauv_Mx();
  Sauv_Vx();
  Sauv_Timer();

  word Start_time=Start_model + EE_TIME; //* par le nombre de byte en tout
  EEPROM.write(Start_time,Time[0]);
  EEPROM.write(Start_time + 1 ,Time[1]);

  GlcdClear();
  GlcdCurseur(5,0);
  GlcdString("OK",3);
  delay(1000);

}









