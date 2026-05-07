
char* M_model[]={
  "Nom",
  "Ex->TX",
  "Mixage",
  "Vx->RX",
  "Timer"
}; 

void (*M_model_funct[])(void) = {
  Infos,   
  Ex,
  Mixage,
  Vx,
  Timer_menu
};

char* M_timer_r[]={
  "In",
  "Seuil",
  "Min"
};

char L_timer[][4]={
  {
    RETOUR,INVISIBLE,0,0        }
  ,//valeur définissant le retour 121 pour une demande de retour

  { 
    TXT,VISIBLE,0,NBR_EX+NBR_MX -1   } //je lis la liste en entier

  ,
  {
    ANA,VISIBLE,-100,100        } //au passage par zéro cela permet de désactiver la sortie
  ,
  {
    ANA,VISIBLE,-99,99    }//en négatif pour un décompte
};

void Model(void){

  while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Modele",M_model,5);      
    if(Menu_Index!=RETOUR){
      (*M_model_funct[Menu_Index])();
    }
    else{
      break;
    }
  };
}

void Infos(void){

  byte index_menu, index_nom,modif;

  index_menu=1;
  index_nom=0;
  modif=0;
  GlcdClear();

  while(1){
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
      delay(100);
    }
    if(modif==1 && index_nom <8 ){
      Nom_model[index_nom]=constrain(Nom_model[index_nom]+Jx,0x20,0x7A);
    }

    //preparation de l'écran
    GlcdCurseur(0,0);
    GlcdString("Nom du model",1);
    GlcdCurseur(0,1);
    GlcdString("Ent pour modif",1);
    GlcdCurseur(0,3);
    GlcdString("-",1);
    for(byte i=0;i<8;i++){
      if(i==index_nom ){
        if(modif==1){
          GlcdASCII(Nom_model[i],4);
        }
        else{
          GlcdASCII(Nom_model[i],3);
        }
      }
      else{
        GlcdASCII(Nom_model[i],1);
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
      break;
    }
    }

  }
  Sauv_Nom(); //sauvegarde du nom du model
}

void Timer_menu(void){ 

  //je récupère le nom du réglage choisi
  Reglage("Timer",M_timer_r,Timer,L_timer,Nom_ex,0,3);//3   est le nombre de réglage apres le titre et le retour

  Sauv_Timer();
  //mise a jour de la valeur du chrono
  if(Timer[2]<0){//je decompte
    Chrono[0]=0;
    Chrono[1]=Timer[2]*-1;
  }
  else{
    Chrono[0]=0;
    Chrono[1]=0;
  }
}



