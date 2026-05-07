
char* M_radio[]={
  "Etalonnage Ex",
  "Attribution Ex",
  "Timer Radio",
  "V Bat",
  "Nom proprio"
}; 

void (*M_radio_funct[])(void) = {
  E_Ex,
  A_Ex,
  Timer_radio,
  V_bat,
  Proprio
};

void Radio(void){

  while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Radio",M_radio,5);     
    if(Menu_Index!=RETOUR){
      (*M_radio_funct[Menu_Index])();
    }
    else{
      break;
    }
  }
  Sauv_Radio(); //Je sauvegarde les infos en EEProms  
}

void E_Ex(void){
  byte index_menu;
  char Str[4];//pour l'affichage des valeurs
  byte Ecart=50/NBR_ANA; //valeur d'écart pour l'affichage des lignes

  index_menu=0;

  GlcdClear();
  GlcdCurseur(0,0);
  GlcdString("Etalo..",2);

  while(1){
    Joystick(Jx,Jy,Ent,Ch);
    index_menu=constrain(index_menu+Jx,0,1);


    for(byte i=0;i<NBR_ANA;i++){ 
      //affichage
      GlcdVertiLine(10+Ecart*i+1, 35-(E_ELC[i*2]/50), 35-(E_ELC[(i*2)+1]/50));
      GlcdVertiClean(10+Ecart*i,15,40);
      GlcdVertiLine(10+Ecart*i, 24-(ELC[i]/10), 25-(ELC[i]/10));
      GlcdVertiClean(10+Ecart*i+2,15,40);
      GlcdVertiLine(10+Ecart*i+2, 24-(ELC[i]/10), 25-(ELC[i]/10));
      //Etallonnage
      if(B_ELC[i]<E_ELC[i*2]){
        E_ELC[i*2]=B_ELC[i];
      }//stockage du mini
      if(B_ELC[i]>E_ELC[(i*2)+1]){
        E_ELC[(i*2)+1]=B_ELC[i];
      }//stockage du maxi    
    }

    delay(100);//pour calmer l'affichage

    GlcdCurseur(0,5);
    if(index_menu==0){
      GlcdString("Exit",3);
    }
    else{
      GlcdString("Exit",1);
    }
    GlcdCurseur(6,5);
    if(index_menu==1){
      GlcdString("Raz",3);
    }
    else{
      GlcdString("Raz",1);
    }
    GlcdCurseur(11,5);
    if(Ent==1 && index_menu==0){
      break;
    }
    if(Ent==1 && index_menu==1){
      for(byte i=1;i<NBR_ANA*2;i++){
        E_ELC[i]=B_ELC[i/2];
      };
      for(byte i=0;i< 60;i++){
        GlcdVertiClean(i,15,40);
      }
    }
  }

}

void A_Ex(void){

  char L_attrib[][4]={
    {
      RETOUR,INVISIBLE,-1,TR        }
    ,//valeur définissant le retour 121 pour une demande de retour
    {
      ANA,VISIBLE,0,NBR_ANA-1        }
    ,
    {
      ANA,VISIBLE,0,NBR_ANA-1        }
    ,
    {
      ANA,VISIBLE,0,NBR_ANA-1        }
    ,
    {
      ANA,VISIBLE,0,NBR_ANA-1        }
    ,
    {
      ANA,VISIBLE,0,NBR_ANA-1        }
  };   

  Reglage("Attrib",Nom_ex,Dir_ELC,L_attrib,0,ELC,NBR_EX);

}


void Timer_radio(void){
  byte index_menu,index_y;
  char Str[4];//pour l'affichage des valeurs

  byte Exit_timer_Radio=0;
  index_menu=0;
  index_y=0;

  GlcdClear();

  GlcdCurseur(0,0);
  GlcdString("Tps radio",1);

  while(1){ 
    Joystick(Jx,Jy,Ent,Ch);
    if(index_y==0){
      index_menu=constrain(index_menu+Jx,0,1);
    }


    GlcdCurseur(0,2);
    GlcdString(itoa(Time_RC[1],Str,DEC),2);
    GlcdString("h",2);
    GlcdString(itoa(Time_RC[0],Str,DEC),2);
    GlcdString("m",2);
    if(seconde[0]%2){
      GlcdString("s",2);
    }
    else{
      GlcdString(" ",2);
    }

    GlcdCurseur(0,5);
    if(index_menu==0){
      GlcdString("Exit",3);
    }
    else{
      GlcdString("Exit",1);
    }
    GlcdCurseur(6,5);
    if(index_menu==1){
      GlcdString("Raz",3);
    }
    else{
      GlcdString("Raz",1);
    }

    if(Ent==1 && index_menu==0){
      break;
    }
    if(Ent==1 && index_menu==1){
      Time_RC[0]=0;
      Time_RC[1]=0;
    }
  }

}

void V_bat(void){
  byte index_menu,index_y;
  char Str[4];//pour l'affichage des valeurs
  byte dix,unit;

  index_menu=0;
  index_y=0;

  GlcdClear();


  GlcdCurseur(0,0);
  GlcdString("V_Bat",2);
  while(1){ 
    Joystick(Jx,Jy,Ent,Ch);
    if(index_y==0){
      index_menu=constrain(index_menu+Jy,0,1);
    }
    if(Ent==1){
      index_y=index_y+Ent;
      delay(100);
    }
    else{
      delay(200);
    }
    if(index_y==2){
      index_y=0;
    }
    if(index_y==1){
      S_Bat=constrain(S_Bat-Jy+Jx,32,60);
    }

    GlcdCurseur(0,1);
    GlcdString("Seuil:",1);
    dix=S_Bat/10;
    unit=S_Bat-(dix*10);

    if(index_menu==0){
      if(index_y==0){
        GlcdString(itoa(dix,Str,DEC),3);
        GlcdString(",",3);
        GlcdString(itoa(unit,Str,DEC),3);
        GlcdString("volt",3);
      }

      if(index_y==1){
        GlcdString(itoa(dix,Str,DEC),2);
        GlcdString(",",2);
        GlcdString(itoa(unit,Str,DEC),2);
        GlcdString("    ",2);
      }
    }
    else{
      GlcdString(itoa(dix,Str,DEC),1);
      GlcdString(",",1);
      GlcdString(itoa(unit,Str,DEC),1);
      GlcdString("volt",1);
    }          

    GlcdCurseur(5,3);
    dix=Batterie/10;
    unit=Batterie-(dix*10);    
    GlcdString(itoa(dix,Str,DEC),1);
    GlcdString(",",1);
    GlcdString(itoa(unit,Str,DEC),1);
    GlcdString("volt",1); 

    GlcdCurseur(0,5);
    if(index_menu==1){
      GlcdString("Exit",3);
    }
    else{
      GlcdString("Exit",1);
    }
    if(Ent==1 && index_menu==1){
      break;
    }


  }
  //je sauvegarde
}

void Proprio(void){

  byte index_menu, index_nom,exit,modif;

  index_menu=1;
  index_nom=0;
  exit=0;
  modif=0;
  GlcdClear();

  while(exit==0){
    Joystick(Jx,Jy,Ent,Ch);

    if(modif==0){
      index_nom=constrain(index_nom+Jx,0,8);
    }
    if(Ent==1){
      modif++;
      delay(100);
    }
    if(modif==2){
      modif=0;
    }
    if(modif==1){
      Nom_proprio[index_nom]=constrain(Nom_proprio[index_nom]+Jx,0x20,0x7A);
    }

    //preparation de l'écran
    GlcdCurseur(0,0);
    GlcdString("Nom du Proprio",1);
    GlcdCurseur(0,1);
    GlcdString("Ent pour modif",1);
    GlcdCurseur(0,3);
    GlcdString("-",1);
    for(byte i=0;i<8;i++){
      if(i==index_nom && index_nom <8){
        if(modif==1){
          GlcdASCII(Nom_proprio[i],4);
        }
        else{
          GlcdASCII(Nom_proprio[i],3);
        }
      }
      else{
        GlcdASCII(Nom_proprio[i],1);
      }

    }  
    GlcdString("- ",1);
    GlcdCurseur(0,5);

    if(index_nom<8){
      GlcdString("Exit",1);
    }
    else{
      GlcdString("Exit",3);
      if(Ent==1){
        exit=1;
      }
    }
  }

}


