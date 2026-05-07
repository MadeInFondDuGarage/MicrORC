void Ana_int(void){
  //ici les acquisitions des entrÃ©es analogiques
  static byte mem_dr, mem_tc; //mot pour le debounce des bp

  //ici 5 a mesurer
  for(byte i=0;i<NBR_ANA;i++){ //la voie zÃ©ro sera pour la batterie
    B_ELC[i]=analogRead(i+1);//on fait les acquisitions
    ELC[i]=map(B_ELC[i],E_ELC[i*2],E_ELC[(i*2)+1],-100,100);//on les transforme en fonction des valeur d'Ã©talonages des manches en -100/+100
    ELC[i]=constrain(ELC[i],-100,100);
  }
  Batterie=58;//valeur fixe car pas de place en ana pour l'instant a mettre sur ana0 comme cela on est tranquille

  if(digitalRead(BP_DR)==0){
    mem_dr++;
  }

  if(mem_dr>3){
    if(Dual_Rate==0){
      Dual_Rate=1;
    }
    else{
      Dual_Rate=0;
    }
    mem_dr=0; 
    bitSet(alarmes,BP); 
  }


  if(digitalRead(BP_TC)==0){
    mem_tc++;
  }
  if(mem_tc>3){
    if(Throttle_Cut==0){
      Throttle_Cut=1;
    }
    else{
      Throttle_Cut=0;
    }
    mem_tc=0;
    bitSet(alarmes,BP);
  }
}

byte Base_Expo[100]={//est equivalent a la valeur de base au cube et remis sur 100
  0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0,
  0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
  1, 1, 1, 1, 2, 2, 2, 2, 2, 3,
  3, 3, 4, 4, 4, 5, 5, 5, 6, 6,
  7, 7, 8, 9, 9,10,10,11,12,13,
  13,14,15,16,17,18,19,20,21,22,
  23,24,25,26,27,29,30,31,33,34,
  36,37,39,41,42,44,46,47,49,51,
  53,55,57,59,61,64,66,68,70,73,
  75,78,80,83,86,88,91,94,97,100};

void Ex_int(void){
  int calc,calc1,calc2;//valeur pour les calculs
  char Val_courant;

  //ici le passages des ELC vers les EX avec la transformation des reverse pt 1 a 3 et dr-expos
  for(byte i =0; i<NBR_EX; i++){//on prepare le calcul pour les 4 axes
    Val_courant=ELC[(Dir_ELC[i])];  

    if(Val_courant>0){
      calc2=Val_courant+Base_Expo[Val_courant]*Ex_reglage[i][5]/10;//calcul de l'expo, on plaque en % la courbe maxi en mémoire
      calc1=100+10*Ex_reglage[i][5];//valeur max calculer pour les expo
      calc=map(calc2,0,calc1,Ex_reglage[i][2],Ex_reglage[i][3]);//remise maps avec les points de reglages
    } //je map la premiere partie de la courbe
    else{
      calc2=Val_courant-Base_Expo[(Val_courant*-1)]*Ex_reglage[i][5]/10;//calcul de l'expo, on plaque en % la courbe maxi en mémoire
      calc1=-100-10*Ex_reglage[i][5];//valeur max calculer pour les expo
      calc=map(calc2,calc1,0,Ex_reglage[i][1],Ex_reglage[i][2]);//remise maps avec les points de reglages
    } //et la deuxieme
    if(Dual_Rate==1){
      calc1=Ex_reglage[i][4];
    }
    else{
      calc1=100;
    }
    calc=((calc*calc1)/100)*Ex_reglage[i][0]; //pour la course et le reverse et le dual_rate a zéro il désactive la course et le met a fond
    EX[i]=constrain(calc,-100,100);
    if(Throttle_Cut==1){//egal au gaz
      EX[3]=Ex_reglage[3][1];//je force la valeur du premier point de réglage, cela évite de forcer par exemple sur une chappe
    }

  }

}

void Mx_int(void){
  int calc1,calc2,calc3;//valeur pour les calculs

  //ici le passages des ELC vers les EX avec la transformation des reverse pt 1 a 3 et dr-expos
  for(byte i =0; i<NBR_MX; i++){//on prÃ©pare le calcul pour les 4 axes
    if(Mx_reglage[i][0]<NBR_EX){//je suis dans la partie ex
      calc1=(EX[(Mx_reglage[i][0])]*Mx_reglage[i][1])/100;//premier opérateur avec la course
    }
    else{//sinon c'est un mx
      calc1=(MX[(Mx_reglage[i][0]-NBR_EX)]*Mx_reglage[i][1])/100;
    }
    if(Mx_reglage[i][3]<NBR_EX){//je suis dans la partie ex
      calc2=(EX[(Mx_reglage[i][3])]*Mx_reglage[i][4])/100;//deuxième opérateur avec la course
    }
    else{
      calc2=(MX[(Mx_reglage[i][3]-NBR_EX)]*Mx_reglage[i][4])/100;
    }

    switch((Mx_reglage[i][2])-(NBR_EX+NBR_MX)){
    case 0:
      calc3=calc1+calc2;
      break;
    case 1:
      calc3=calc1-calc2;
      break;   
    case 2:
      calc3=calc1*calc2;
      break; 
    case 3:
      calc3=calc1/calc2;
      break;  
    }

    MX[i]=constrain(calc3,-100,100);

  } 

}

void Vx_int(void){
  int calc;
  for(byte i =0; i<NBR_VX; i++){//on prÃ©pare le calcul pour les 4 axes
    if(Vx_reglage[i][0]<NBR_EX){//je suis dans la partie ex
      if(EX[(Vx_reglage[i][0])]>0){
        calc=map(EX[(Vx_reglage[i][0])],0,100,Vx_reglage[i][3],Vx_reglage[i][4]);
      } //je map la premiere partie de la courbe
      else{
        calc=map(EX[(Vx_reglage[i][0])],-100,0,Vx_reglage[i][2],Vx_reglage[i][3]);
      } //et la deuxieme
    }
    else{
      if(MX[(Vx_reglage[i][0]-NBR_EX)]>0){
        calc=map(MX[(Vx_reglage[i][0]-NBR_EX)],0,100,Vx_reglage[i][3],Vx_reglage[i][4]);
      } //je map la premiere partie de la courbe
      else{
        calc=map(MX[(Vx_reglage[i][0]-NBR_EX)],-100,0,Vx_reglage[i][2],Vx_reglage[i][3]);
      } //et la deuxieme
    }
    calc=calc*Vx_reglage[i][1]; //pour la course et le reverse
    VX[i]=constrain(calc,-100,100);
    //reste l'expo a voir

  }
}


void Alarmes_int(void){

}




