
const char Base_Expo[105]={//est equivalent a la valeur de base au cube et remis sur 100
	0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0,
	0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
	1, 1, 1, 1, 2, 2, 2, 2, 2, 3,
	3, 3, 4, 4, 4, 5, 5, 5, 6, 6,
	7, 7, 8, 9, 9,10,10,11,12,13,
	13,14,15,16,17,18,19,20,21,22,
	23,24,25,26,27,29,30,31,33,34,
	36,37,39,41,42,44,46,47,49,51,
	53,55,57,59,61,64,66,68,70,73,
	75,78,80,83,86,88,91,94,97,100,
100,100,100,100,100};

void Ex_int(void){
	
  int Val_courant,calc,calc1,calc2,calc3;//valeur pour les calculs
  char Val_trims,Val_PT2;
  
  //ici les acquisitions des entrées analogiques
  static byte mem_dr, mem_tc; //mot pour le debounce des bp
  int Mem_Valeur,Mem_Mini,Mem_Maxi; //memoire de les valeurs courantes
 
 //------------------------------------------------------------------------------------------------------------------------ 
   //ici 5 a mesurer
   for(byte i=0;i<NBR_ANA;i++)
   { //la voie zéro sera pour la batterie
	   Radio.B_ELC[i].Valeurs=analogRead(i+1);//on fait les acquisitions
   }
   
   MonModel.Dual_Rate=digitalRead(BP_DR);
   if(MonModel.Dual_Rate==1 && mem_dr==0){Radio.Alarme.DR=1;mem_dr=1;}
   if(MonModel.Dual_Rate==0 && mem_dr==1){Radio.Alarme.DR=1;mem_dr=0;}
   
  MonModel.Throttle_Cut=digitalRead(BP_TC) ;
   if(MonModel.Throttle_Cut==1 && mem_tc==0){Radio.Alarme.TC=1;mem_tc=1;}
   if(MonModel.Throttle_Cut==0 && mem_tc==1){Radio.Alarme.TC=1;mem_tc=0;}
 //------------------------------------------------------------------------------------------------------------------------  
  
  //ici le passages des ELC vers les EX avec la transformation des reverse pt 1 a 3 et dr-expos
  for(byte i =0; i<NBR_EX; i++){//on prepare le calcul pour les 4 axes
   

	if(MonModel.Dual_Rate==1){
		calc1=MonModel.EX[i].Reglages[R_EX_COURSE];//Pour le dual rate en %
	}
	else{
		calc1=100; //Sinon on reste sur 100%
	}
	if (Radio.B_ELC[MonModel.Dir[i]].Valeurs>Radio.B_ELC[MonModel.Dir[i]].Centre)
	{
		calc3=((MonModel.EX[i].Reglages[R_EX_PT3]*calc1)/100); //pour le dual_rate a zéro il désactive la course et le met a fond
		Val_courant=map(Radio.B_ELC[MonModel.Dir[i]].Valeurs,Radio.B_ELC[MonModel.Dir[i]].Centre,Radio.B_ELC[MonModel.Dir[i]].Maxi,0,100);	
		if(i>=GAZ)
		{
			calc=Val_courant; //Pour les gaz je supprime l'expo et le dual rate. je supprime l'expo aussi pour les auxiliaire
			calc1=100;
			if(i==GAZ){calc3=MonModel.EX[i].Reglages[R_EX_PT3];}
				
		}else
		{
			calc=Val_courant+(Base_Expo[Val_courant]*MonModel.EX[i].Reglages[R_EX_EXPO])/10;//calcul de l'expo, on plaque en % la courbe maxi en mémoire
			calc1=100+(10*MonModel.EX[i].Reglages[R_EX_EXPO]);//valeur max calculer pour les expo

		}
   		Val_courant=map(calc,0,calc1,MonModel.EX[i].Reglages[R_EX_PT2],calc3);//remise maps avec les points de reglages

	}else
	{
		calc3=((MonModel.EX[i].Reglages[R_EX_PT1]*calc1)/100); //pour le dual_rate a zéro il désactive la course et le met a fond
		Val_courant=map(Radio.B_ELC[MonModel.Dir[i]].Valeurs,Radio.B_ELC[MonModel.Dir[i]].Mini,Radio.B_ELC[MonModel.Dir[i]].Centre,-100,0);	
		
		if(i>=GAZ )
		{
			calc=Val_courant; //Pour les gaz je supprime l'expo et le dual rate. je supprime l'expo aussi pour les auxiliaire
			calc1=-100;
			if(i==GAZ){calc3=MonModel.EX[i].Reglages[R_EX_PT1];}			
		}else
		{
			calc=Val_courant-(Base_Expo[(Val_courant*-1)]*MonModel.EX[i].Reglages[R_EX_EXPO])/10;//calcul de l'expo, on plaque en % la courbe maxi en mémoire
			calc1=-100-(10*MonModel.EX[i].Reglages[R_EX_EXPO]);//valeur max calculer pour les expo
		}
		Val_courant=map(calc,calc1,0,calc3,MonModel.EX[i].Reglages[R_EX_PT2]);//remise maps avec les points de reglages
	}
		
	if((Radio.B_ELC[MonModel.Dir[i]].Valeurs > (Radio.B_ELC[MonModel.Dir[i]].Maxi+50) || Radio.B_ELC[MonModel.Dir[i]].Valeurs < (Radio.B_ELC[MonModel.Dir[i]].Mini-50)) && i<AUX1 )//gestion des trims
	{
		++Radio.B_ELC[MonModel.Dir[i]].Trims;
		if(Radio.B_ELC[MonModel.Dir[i]].Trims > R_BELC_DEB_TRIMS)
		{
			if(i!=GAZ || MonModel.EX[GAZ].Reglages[R_EX_TRIMS]==PT2)
			{
				if(Val_courant>0 && MonModel.EX[i].Reglages[R_EX_PT2]< 99){++MonModel.EX[i].Reglages[R_EX_PT2];Radio.B_ELC[MonModel.Dir[i]].Trims=0;Radio.Alarme.Trims_mem=1;}
				if(Val_courant<0 && MonModel.EX[i].Reglages[R_EX_PT2]> -99){--MonModel.EX[i].Reglages[R_EX_PT2];Radio.B_ELC[MonModel.Dir[i]].Trims=0;Radio.Alarme.Trims_mem=1;}
			}else
			{
				if(MonModel.EX[GAZ].Reglages[R_EX_TC]>0){
				if(Val_courant>0 && MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]]< MonModel.EX[GAZ].Reglages[R_EX_TC]){++MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]];Radio.B_ELC[MonModel.Dir[i]].Trims=0;Radio.Alarme.Trims_mem=1;}
				if(Val_courant<0 && MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]]> -99){--MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]];Radio.B_ELC[MonModel.Dir[i]].Trims=0;Radio.Alarme.Trims_mem=1;}
				}else{
				if(Val_courant>0 && MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]]< 99){++MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]];Radio.B_ELC[MonModel.Dir[i]].Trims=0;Radio.Alarme.Trims_mem=1;}
				if(Val_courant<0 && MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]]> MonModel.EX[GAZ].Reglages[R_EX_TC]){--MonModel.EX[GAZ].Reglages[MonModel.EX[GAZ].Reglages[R_EX_TRIMS]];Radio.B_ELC[MonModel.Dir[i]].Trims=0;Radio.Alarme.Trims_mem=1;}
				}
			
			}

			Radio.Alarme.Trims=1;
		}
		
	}else
	{
		MonModel.EX[i].Valeurs=constrain(Val_courant,-100,100); //Je le limitte a 100 et -100.
		if(MonModel.Throttle_Cut==1){//egal au gaz
			   MonModel.EX[GAZ].Valeurs=MonModel.EX[GAZ].Reglages[R_EX_TC];//je force la valeur a la valeur définie dans le menu
		  }
	}
	


  }
}

void Mx_int(void){
	int calc1,calc2,calc3;//valeur pour les calculs
	
	//ici le passages des ELC vers les EX avec la transformation des reverse pt 1 a 3 et dr-expos
	for(byte i =0; i<NBR_MX; i++){//on prÃ©pare le calcul pour les 4 axes
		if(MonModel.MX[i].Reglages[R_MX_IN1]<NBR_EX){//je suis dans la partie ex
			calc1=(MonModel.EX[MonModel.MX[i].Reglages[R_MX_IN1]].Valeurs*MonModel.MX[i].Reglages[R_MX_PC1])/100;//premier opérateur avec la course
		}
		else{//sinon c'est un mx
			calc1=(MonModel.MX[(MonModel.MX[i].Reglages[R_MX_IN1]-NBR_EX)].Valeurs*MonModel.MX[i].Reglages[R_MX_PC1])/100;
		}
		if(MonModel.MX[i].Reglages[R_MX_IN2]<NBR_EX){//je suis dans la partie ex
			calc2=(MonModel.EX[MonModel.MX[i].Reglages[R_MX_IN2]].Valeurs*MonModel.MX[i].Reglages[R_MX_PC2])/100;//deuxième opérateur avec la course
		}
		else{
			calc2=(MonModel.MX[MonModel.MX[i].Reglages[R_MX_IN2]-NBR_EX].Valeurs*MonModel.MX[i].Reglages[R_MX_PC2])/100;
		}

		switch(MonModel.MX[i].Reglages[R_MX_OPE]){
			case PLUS:
			calc3=calc1+calc2;
			break;
			case MOINS:
			calc3=calc1-calc2;
			break;
			case MULTIPLI:
			calc3=calc1*calc2;
			break;
			case DIVISE:
			calc3=calc1/calc2;
			break;
			case PLUS_UP:
			if(calc1<0){calc2=0;}
			calc3=calc1+calc2;
			break;
			case MOINS_UP:
			if(calc1<0){calc2=0;}
			calc3=calc1-calc2;
			break;
			case PLUS_DOWN:
			if(calc1>0){calc2=0;}
			calc3=calc1+calc2;			
			break;
			case MOINS_DOWN:
			if(calc1>0){calc2=0;}
			calc3=calc1-calc2;
			break;

		}

		MonModel.MX[i].Valeurs=constrain(calc3,-100,100);

	}

}

void Vx_int(void){
  int calc;
  for(byte i =0; i<NBR_VX; i++){//on prÃ©pare le calcul pour les 4 axes
    if(MonModel.VX[i].Reglages[R_VX_OUT]<NBR_EX){//je suis dans la partie ex
      if(MonModel.EX[MonModel.VX[i].Reglages[R_VX_OUT]].Valeurs>0){
        calc=mapping_char(MonModel.EX[MonModel.VX[i].Reglages[R_VX_OUT]].Valeurs,0,100,MonModel.VX[i].Reglages[R_VX_PT2],MonModel.VX[i].Reglages[R_VX_PT3]);
      } //je map la premiere partie de la courbe
      else{
        calc=mapping_char(MonModel.EX[MonModel.VX[i].Reglages[R_VX_OUT]].Valeurs,-100,0,MonModel.VX[i].Reglages[R_VX_PT1],MonModel.VX[i].Reglages[R_VX_PT2]);
      } //et la deuxieme
    }
    else{
      if(MonModel.MX[MonModel.VX[i].Reglages[R_VX_OUT]-NBR_EX].Valeurs>0){
        calc=mapping_char(MonModel.MX[MonModel.VX[i].Reglages[R_VX_OUT]-NBR_EX].Valeurs,0,100,MonModel.VX[i].Reglages[R_VX_PT2],MonModel.VX[i].Reglages[R_VX_PT3]);
      } //je map la premiere partie de la courbe
      else{
        calc=mapping_char(MonModel.MX[MonModel.VX[i].Reglages[R_VX_OUT]-NBR_EX].Valeurs,-100,0,MonModel.VX[i].Reglages[R_VX_PT1],MonModel.VX[i].Reglages[R_VX_PT2]);
      } //et la deuxieme
    }
    calc=calc*MonModel.VX[i].Reglages[R_VX_REVERSE]; //pour le reverse
    MonModel.VX[i].Valeurs=constrain(calc,-100,100);
    //reste l'expo a voir

  }
}

void Background(void) {
	
	Ex_int();//gestion des acqsuisition et premiere transformationEx 
	Mx_int();//gestion des mixage Mx
	Vx_int();//gestion des sortie Vx 


#ifndef DEBUG_ON
	Protocole_View_Out(); 
#endif

 if(cycle_scd<=millis()){
	 cycle_scd=millis()+1000;
	  Radio.Pulse_scd=1; 
	  MonModel.Time.Secondes++;
  }
}


char mapping_char(char x, char in_min, char in_max, char out_min, char out_max) //!!!!
{
	return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
