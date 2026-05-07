


//-------------Menu Gestion de la radio. Lorsque l'on sort de là on sauvegarde les infos
void Radio_Menu(void){
GlcdClear();
char Menu_Index = Affichage_Menu(M_Radio,MiniTempo);   //appel du menu 
}

//-------------Menu Etalonnage des entrées analogique
void E_Ex(void){
  byte index_menu;
  char Str[4];//pour l'affichage des valeurs
  byte Ecart=50/NBR_ANA; //valeur d'écart pour l'affichage des lignes

  index_menu=0;

  GlcdClear();
  GlcdCurseur(0,0);
  GlcdLenString_P(M_Radio[2].Nom,GLCD_GRAS,5);//Menu etalonage
  
  for(byte i=0;i<NBR_ANA;i++){
	  Radio.B_ELC[i].Maxi=512;
	  Radio.B_ELC[i].Centre=512;
	  Radio.B_ELC[i].Mini=512;
  }

  while(1){
	for(byte i=0;i<NBR_ANA;i++){ 
	 GlcdgotoXY(i*14,1);
	 GlcdString(itoa(Radio.B_ELC[i].Maxi,Str,DEC),GLCD_NORMAL);
	 GlcdgotoXY(i*14,2);
	 GlcdString(itoa(Radio.B_ELC[i].Centre,Str,DEC),GLCD_NORMAL);
	 GlcdgotoXY(i*14,3);
	 GlcdString(itoa(Radio.B_ELC[i].Mini,Str,DEC),GLCD_NORMAL);
 
      //Etallonnage
      if(Radio.B_ELC[i].Valeurs<Radio.B_ELC[i].Mini){//acquisition des minimums
        Radio.B_ELC[i].Mini=Radio.B_ELC[i].Valeurs;
      }
      if(Radio.B_ELC[i].Valeurs>Radio.B_ELC[i].Maxi){//acquisition des maximum
        Radio.B_ELC[i].Maxi=Radio.B_ELC[i].Valeurs;
      } 
	  Radio.B_ELC[i].Centre=((Radio.B_ELC[i].Maxi-Radio.B_ELC[i].Mini)/2)+Radio.B_ELC[i].Mini;   
    }
  
	Joystick();
	index_menu=constrain(index_menu+Joy.Jx,0,1); //contrainte de u menu pour le retour et le raz
	
    //Affichage du menu
    GlcdCurseur(0,5);
    if(index_menu==0){
      GlcdString_P(T_RETOUR,GLCD_INVERSE);
    }
    else{
      GlcdString_P(T_RETOUR,GLCD_NORMAL);
    }
    GlcdString(" ",GLCD_NORMAL);
    if(index_menu==1){
      GlcdString_P(T_RAZ,GLCD_INVERSE);
    }
    else{
      GlcdString_P(T_RAZ,GLCD_NORMAL);
    }
  
    if(Joy.Ent==1 && index_menu==0){ //je sort si j'ai appui sur Ent et que je suis sur Exit
      break; 
    }
    if(Joy.Ent==1 && index_menu==1){ //Je reinitiliser l'ensemble si je suis sur le RAZ
      for(byte i=0;i<NBR_ANA;i++){
        Radio.B_ELC[i].Maxi=512;
		Radio.B_ELC[i].Centre=512;
		Radio.B_ELC[i].Mini=512;
      }
    }
  }
Sauv_E_EX();
}

//-------------Menu Attribution des entrée analogique vers les elements de commandes
void A_Ex(void){
	Affichage_Reglage(R_Attrib,MonModel.Dir,Nom_ex,MiniAEx);
	Sauv_ELC();
}

void MiniAEx(void)
{
	char str[5];
	static char Temp_value;
		if(Temp_value!=MonModel.VX[Mini_Nfo.B_Index-2].Valeurs)
		{
			Temp_value=MonModel.VX[Mini_Nfo.B_Index-2].Valeurs;
			GlcdgotoXY(54,0);
			GlcdString("     ",GLCD_GRAS);
		}
	GlcdCurseur(11,0);
	if(Mini_Nfo.B_Index>=2){GlcdString(itoa(Radio.B_ELC[MonModel.Dir[Mini_Nfo.B_Index-2]].Valeurs,str,DEC),GLCD_GRAS);} //-2 car l'index compte le titre et le retour
}


//-------------Menu gestion alarme voltage batterie
void V_bat(void){
char Copie[1];
Copie[0]=Radio.Batterie.Seuil;
Affichage_Reglage(R_Vbat,Copie,Nom_ex,MiniVbat);
Radio.Batterie.Seuil=Copie[0];
Sauv_VBAT();
}

void MiniVbat(){	//Affichage en temps réel de la valeur de la batterie
	char str[5],ModeTexte;
	byte dix,unit;
	static int calc4;
        static byte nbr_moye_vbat;
        #define NBR_MOYEN    10
        
        calc4=calc4+(analogRead(0)*10)/COEF;
        nbr_moye_vbat++;
        if(nbr_moye_vbat==NBR_MOYEN){Radio.Batterie.Valeurs=calc4/NBR_MOYEN;}//valeur de la batterie
	if(nbr_moye_vbat>NBR_MOYEN){nbr_moye_vbat=0;calc4=0;}

	dix=Radio.Batterie.Valeurs/10;
	unit=Radio.Batterie.Valeurs-(dix*10);
	if(Radio.Batterie.Valeurs<Radio.Batterie.Seuil){//gestion de la batterie faible.
		Radio.Alarme.Batterie=1;
		ModeTexte=GLCD_INVERSE;
		}else{ModeTexte=GLCD_NORMAL;}//mise en mode normal du texte
	GlcdgotoXY(56,0);
	GlcdASCII(0x82,GLCD_NORMAL);
	GlcdString(itoa(dix,str,DEC),ModeTexte);
	GlcdString(",",ModeTexte);
	GlcdString(itoa(unit,str,DEC),ModeTexte);
	GlcdString("v",ModeTexte);
	GlcdASCII(0x83,GLCD_NORMAL);
}

//-------------Menu information sur le nom du proprio
void Proprio(void){
 Affichage_Nom(T_NOM_PROPRIO,Radio.Nom_proprio,8);
 Sauv_Proprio();
}

//-------------Menu gestion du contraste
void Contrast(void){
Affichage_Reglage(R_Contraste,Radio.Contraste,Nom_ex,MiniContrast);  
Sauv_Contrast();
}

void MiniContrast()
{
	GlcdWrite( LCD_CMD, 0x21 );  // LCD Extended Commands.
	GlcdWrite( LCD_CMD, (byte)Radio.Contraste[0] );  // Set LCD Vop (Contrast).
	GlcdWrite(LCD_C, 0x20);
	GlcdWrite(LCD_C, 0x0C);
}

void Temps_calcul(void)
{
	char str[6];
	GlcdClear();
	while (1)
	{
		Joystick();
		if(Joy.Ch==1){break;}
		GlcdCurseur(0,0);
		GlcdString_P(T_CPU,GLCD_GRAS);
		GlcdCurseur(0,2);
		GlcdString(itoa(max_cycle_background,str,DEC),GLCD_NORMAL);
		GlcdString("us",GLCD_NORMAL);
		if (millis_background<millis())
		{millis_background=millis()+1000;
			micro_background=micros();
			Background();
			max_cycle_background=micros()-micro_background;
		}
	}
	
}

void About(void)
{	GlcdClear();
        noInterrupts();
	while (1)
	{
		Joystick();
		if(Joy.Ch==1){break;}
		GlcdCurseur(0,0);
		GlcdString_P(T_FOMENAL,GLCD_NORMAL);
		GlcdCurseur(0,1);
		GlcdString_P(T_VERSION,GLCD_NORMAL);
		GlcdCurseur(0,2);
		GlcdString_P(T_PROTOCOLE,GLCD_NORMAL);
	}
        interrupts();
}

void Horloge(void)
{
	//Time[] definie le temps de fonctionnement du model
	//Time_rc[] definie le timer de fonctionnement de la radio

	if(MonModel.Time.Secondes>59){
		MonModel.Time.Secondes=0;
		MonModel.Time.Minutes++; //Minutes
		if(MonModel.Time.Minutes>59){
			MonModel.Time.Minutes=0; //Les minutes
			MonModel.Time.Heures++; //Les heures
		}
	}
}

void Alarmes_int(void){ //mis dans la boucle prinicpal
	//gestion du chrono/timer
	if((MonModel.EX[(MonModel.Chrono.Reglages[R_CHRONO_IN])].Valeurs>MonModel.Chrono.Reglages[R_CHRONO_SEUIL])&&MonModel.Chrono.Reglages[R_CHRONO_SENS]==SUPERIEUR ||
	   (MonModel.EX[(MonModel.Chrono.Reglages[R_CHRONO_IN])].Valeurs<MonModel.Chrono.Reglages[R_CHRONO_SEUIL])&&MonModel.Chrono.Reglages[R_CHRONO_SENS]==INFERIEUR){//declenchment atteind
		//mise a jour de la valeur du chrono
		if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){//je decompte

			if(Radio.Pulse_scd==1){
				Radio.Pulse_scd=0;
				MonModel.Chrono.Secondes--;
			}
			if(MonModel.Chrono.Secondes>59 || MonModel.Chrono.Secondes<0 ){
				MonModel.Chrono.Minutes--;
				MonModel.Chrono.Secondes=59;
			}
			if(MonModel.Chrono.Minutes==0 && MonModel.Chrono.Secondes==0){//remise a zéro
				MonModel.Chrono.Secondes=0;
				MonModel.Chrono.Minutes=MonModel.Chrono.Reglages[R_CHRONO_TIME]*-1;
				Radio.Alarme.Chrono=0;
			}
			if(MonModel.Chrono.Minutes==0 && MonModel.Chrono.Secondes<10){
				Radio.Alarme.Chrono=1;//lancement de l'alarme
			}

		}
		if(MonModel.Chrono.Reglages[R_CHRONO_TIME]>0){

			if(Radio.Pulse_scd==1){
				Radio.Pulse_scd=0;
				MonModel.Chrono.Secondes++;
			}
			if(MonModel.Chrono.Secondes>59){
				MonModel.Chrono.Minutes++;
				MonModel.Chrono.Secondes=0;
			}
			if(MonModel.Chrono.Minutes>=MonModel.Chrono.Reglages[R_CHRONO_TIME]){
				//je suis en alarme..
				Radio.Alarme.Chrono=1;
				//Je continue a compter apres l'alarme en cours si je desire voler a fond d'accu
			}
		}
	}

}

void Alarme_Buzzer(void)
{
	//---Gestion des sons des differentes alarmes
	if(MonModel.Time.Secondes%2){
		if(Radio.Alarme.Batterie==1 && Radio.Batterie.Valeurs > 10){//alarmes batterie
			Radio.Alarme.Batterie=0;
			tone(BUZZER,3500,30);
		}
		if(Radio.Alarme.Chrono==1){//alarme chrono
			Radio.Alarme.Chrono=0;
			tone(BUZZER,4000,10);
		}
	}
	if(Radio.Alarme.DR==1 || Radio.Alarme.TC==1){//bip pour les bp des manches
		Radio.Alarme.DR=0;
		Radio.Alarme.TC=0;
		tone(BUZZER,5000,10);
	}
	if(Radio.Alarme.Trims==1){//bip pour les bp des manches
		Radio.Alarme.Trims=0;
		tone(BUZZER,3000,30);
	}
}

void MiniTempo (void)
{
	//Pour ralentir les menu sans affichage particulier.
	delay(7);
	
}