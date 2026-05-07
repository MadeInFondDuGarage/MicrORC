void Sauv_Radio(void){
  /*Sauvegarde des definitions lier a la radio*/


  //Je sauvegarde le nouveau nom
  for(byte i=0; i<8;i++){
    EEPROM.write(i+PROPRIO,Nom_proprio[i]);
  }

  //--Etallonnage des ELC
  for(byte i=0; i<NBR_ANA*2;i++){
    EEPROM.write((i*2)+ETAL_ELC,(E_ELC[i]>>8));
    EEPROM.write((i*2)+ETAL_ELC+1,E_ELC[i]);
  }

  //Direction des ELC
  for(byte i=0; i<NBR_EX;i++){
    EEPROM.write((i+DIREC_ELC),Dir_ELC[i]);
  }   
 
  EEPROM.write(NUM_MODEL,Num_model);//Num_model; //numéro du modele 

  //Seuil de la batterie 
  EEPROM.write(S_BAT,S_Bat);

}

void Sauv_Nom(void){
//sauvegarde du nom du model 
  word Start_Nom = Start_model + EE_NOM;// par le nombre de byte en tout
  for(byte i=0; i<8;i++){
    EEPROM.write(Start_Nom+i,Nom_model[i]);
  }

}
void Sauv_Ex(void){
    //--Je sauvegarde
  char temps;
  
  word Start_Ex=Start_model + EE_EX_REGL; //* par le nombre de byte en tout
  for(byte channel=0;channel<NBR_EX;channel++){
    for(byte regl=0;regl<6;regl++){
      EEPROM.write(Start_Ex,Ex_reglage[channel][regl]);
      Start_Ex++;
    }
  }
}

void Sauv_Mx(void){
    //--Je sauvegarde
  char temps;
  
  word Start_Mx=Start_model + EE_MX_REGL; //* par le nombre de byte en tout
  for(byte channel=0;channel<NBR_MX;channel++){
    for(byte regl=0;regl<5;regl++){
      EEPROM.write(Start_Mx,Mx_reglage[channel][regl]);
      Start_Mx++;
    }
  }
}

void Sauv_Vx(void){
    //--Je sauvegarde
  char temps;
  
  word Start_Vx=Start_model + EE_VX_REGL; //* par le nombre de byte en tout
  for(byte channel=0;channel<NBR_VX;channel++){
    for(byte regl=0;regl<5;regl++){
      EEPROM.write(Start_Vx,Vx_reglage[channel][regl]);
      Start_Vx++;
    }
  }
}

void Sauv_Timer(void){
//sauvegarde du nom du model 
  word Start_Timer = Start_model + EE_TIMER;// par le nombre de byte en tout
  for(byte i=0; i<4;i++){
    EEPROM.write(Start_Timer+i,Timer[i]);
  }
}
