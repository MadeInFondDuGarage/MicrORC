

void Model(void){
char Menu_Index = Affichage_Menu(M_Model,MiniTempo);
}

void Infos(void){
 Affichage_Nom(T_NOM,MonModel.Nom_model,8);
 Sauv_Nom(); //sauvegarde du nom du model
}

//-------------Menu gestion du chrono
void Chrono_menu(void){ 

  //je récupère le nom du réglage choisi
  char str[10];
 
 Affichage_Reglage(R_Chrono,MonModel.Chrono.Reglages,Nom_ex,MiniChrono);

 Sauv_Chrono();
 
 //mise a jour de la valeur du chrono
  if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){//je decompte
    MonModel.Chrono.Secondes=0;
    MonModel.Chrono.Minutes=MonModel.Chrono.Reglages[R_CHRONO_TIME]*-1;
  }
  else{
    MonModel.Chrono.Minutes=0;
    MonModel.Chrono.Secondes=0;
  }
}

void MiniChrono(void)
{	char Str[3];
	static char Mem_Chrono_Time;
	if(MonModel.Chrono.Reglages[R_CHRONO_TIME]!=Mem_Chrono_Time)
	{
		Mem_Chrono_Time=MonModel.Chrono.Reglages[R_CHRONO_TIME];
		  if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){//je decompte
			  MonModel.Chrono.Secondes=0;
			  MonModel.Chrono.Minutes=MonModel.Chrono.Reglages[R_CHRONO_TIME]*-1;
		  }
		  else{
			  MonModel.Chrono.Minutes=0;
			  MonModel.Chrono.Secondes=0;
		  }
	}
	GlcdCurseur(10,0);
	if(MonModel.Chrono.Reglages[R_CHRONO_TIME]<0){GlcdASCII(0x81,GLCD_NORMAL);}//affiche la flêche vers le bas
	if(MonModel.Chrono.Reglages[R_CHRONO_TIME]>0){GlcdASCII(0x80,GLCD_NORMAL);}//affiche la fleche vers le haut
	if(MonModel.Chrono.Reglages[R_CHRONO_TIME]==0){
		GlcdString("--OFF--",GLCD_NORMAL);
		}else{
		GlcdString(" ",1);
		GlcdString(itoa(MonModel.Chrono.Minutes,Str,DEC),GLCD_NORMAL);
		GlcdString("m",GLCD_NORMAL);
		GlcdString(itoa(MonModel.Chrono.Secondes,Str,DEC),GLCD_NORMAL);
		GlcdString("s",GLCD_NORMAL);
		GlcdString(" ",GLCD_NORMAL);
		}
	Alarmes_int();
	
}

//-------------Menu gestion des elements de commandes et des informations
void Ex(void){
	//On choisi les informations lié au ailerons et autre
	while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
	{
		char Menu_Index = Affichage_Menu(M_Ex,MiniEx_main);
		if(Menu_Index==RETOUR){
			break;
		}
		else{
			//je récupère le nom du réglage choisi
			if(Menu_Index==GAZ)
			{
			R_GAZ[0].Nom= M_Ex[Menu_Index+2].Nom; //Plus 2 pour le titre et le retour
			Mini_Nfo.C_Nfo1=Menu_Index;
			Affichage_Reglage(R_GAZ,MonModel.EX[Menu_Index].Reglages,Nom_ex,MiniGaz);				
			}else
			{
				if(Menu_Index>GAZ)
				{
				R_AUX[0].Nom= M_Ex[Menu_Index+2].Nom; //Plus 2 pour le titre et le retour
				Mini_Nfo.C_Nfo1=Menu_Index;
				Affichage_Reglage(R_AUX,MonModel.EX[Menu_Index].Reglages,Nom_ex,MiniEx);
				}else			
					{
					R_Ex[0].Nom= M_Ex[Menu_Index+2].Nom; //Plus 2 pour le titre et le retour
					Mini_Nfo.C_Nfo1=Menu_Index;
					Affichage_Reglage(R_Ex,MonModel.EX[Menu_Index].Reglages,Nom_ex,MiniEx);
					}
			}
		}
	}
	
	Sauv_Ex(); //sauvegarde en EEproms

}

void MiniEx()
{
	char str[5],temp_pt1,temp_pt2;
	static char Temp_value;
	
	if(Temp_value!=MonModel.EX[Mini_Nfo.C_Nfo1].Valeurs)
	{
		Temp_value=MonModel.EX[Mini_Nfo.C_Nfo1].Valeurs;
		GlcdgotoXY(54,0);
		GlcdString("     ",GLCD_GRAS);
	}
	GlcdCurseur(11,0);
	GlcdString(itoa(MonModel.EX[Mini_Nfo.C_Nfo1].Valeurs,str,DEC),GLCD_GRAS);
	
	//---Fonction du reverse dans les EX
	if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_REVERSE]==1)
	{
		//j'inverse les ensemble
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_REVERSE]=0;
		temp_pt1=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1];
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1]=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3];
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3]=temp_pt1;
		temp_pt2=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT2];
		Joy.Ch=1;
		Joy.Ent=1;
	}
}

void MiniGaz()
{
	char str[5],temp_pt1,temp_pt2;
	static char Temp_value;
	
	if(Temp_value!=MonModel.EX[Mini_Nfo.C_Nfo1].Valeurs)
	{
		Temp_value=MonModel.EX[Mini_Nfo.C_Nfo1].Valeurs;
		GlcdgotoXY(54,0);
		GlcdString("     ",GLCD_GRAS);
	}
	GlcdCurseur(11,0);
	GlcdString(itoa(MonModel.EX[Mini_Nfo.C_Nfo1].Valeurs,str,DEC),GLCD_GRAS);
	if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_REVERSE]==1)
	{
		//j'inverse les ensemble
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_REVERSE]=0;
		temp_pt1=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1];
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1]=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3];
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3]=temp_pt1;
		temp_pt2=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT2];
		if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TRIMS]==PT1){MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TRIMS]=PT3;}
			else
		{
			if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TRIMS]==PT3){MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TRIMS]=PT1;}
		}
		MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]*=-1;
		Joy.Ch=1;
		Joy.Ent=1;
	}
	if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TRIMS]==PT1)
	{
		if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]<MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1] && MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1]> 0){MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1];}	
		if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]>MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1] && MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1]< 0){MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT1];}	
	}
	if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TRIMS]==PT3)
	{
		if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]<MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3] && MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3]> 0){MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3];}
		if(MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]>MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3] && MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3]< 0){MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_TC]=MonModel.EX[Mini_Nfo.C_Nfo1].Reglages[R_EX_PT3];}

	}
}

void MiniEx_main()
{	static char Temp_value;
	char	str[5];
		
	if(Temp_value!=MonModel.EX[Mini_Nfo.B_Index-2].Valeurs|| Mini_Nfo.B_Index!=1)
	{
		Temp_value=MonModel.EX[Mini_Nfo.B_Index-2].Valeurs;
		GlcdgotoXY(54,0);
		GlcdString("     ",GLCD_GRAS);
	}
	else
	{
	GlcdCurseur(11,0);
	GlcdString(itoa(MonModel.EX[Mini_Nfo.B_Index-2].Valeurs,str,DEC),GLCD_GRAS);
	}
	delay(2);
	
}

//-------------Menu gestion des mixages
void Mixage(void){
	while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
	{
		char Menu_Index = Affichage_Menu(M_Mx,MiniMx_main);
		if(Menu_Index==RETOUR)
		{
			break;
		}
		else
		{
			//je récupère le nom du réglage choisi
			R_Mx[0].Nom=M_Mx[Menu_Index+2].Nom; //Plus 2 pour le titre et le retour
			Mini_Nfo.C_Nfo1=Menu_Index;
			Affichage_Reglage(R_Mx,MonModel.MX[Menu_Index].Reglages,Nom_ex,MiniMx);
		}
	}
	
	Sauv_Mx();
}

void MiniMx()
{
	char str[5];
	static char Temp_value;
	
	if(Temp_value!=MonModel.MX[Mini_Nfo.C_Nfo1].Valeurs)
	{
		Temp_value=MonModel.MX[Mini_Nfo.C_Nfo1].Valeurs;
		GlcdgotoXY(54,0);
		GlcdString("     ",GLCD_GRAS);
	}else
	{
		GlcdCurseur(11,0);
		GlcdString(itoa(MonModel.MX[Mini_Nfo.C_Nfo1].Valeurs,str,DEC),GLCD_GRAS);
	}
}

void MiniMx_main()
{	byte Max_screen;
	byte Menu_Size = M_Mx[0].Act-1;
	static char Temp_value;
		
	if(Menu_Size<5){Max_screen=Menu_Size;}else{Max_screen=NBR_LIGNE_MAX;}//je definie le max screen en fonction du nombre d'information a afficher
	byte j=2;
	for( byte i=Mini_Nfo.C_Menu_start;i<(Mini_Nfo.C_Menu_start+Max_screen);i++){ //on affiche les lignes du menu sur la zone visible de l'écran (le Max_screen, ici 5), les lignes sont les 5 de la listes meme si la liste est longue de 20 items
		if(j<NBR_LIGNE_MAX+1){
			GlcdCurseur(11,j); //j sert a positionner le curseur sur les bonnes lignes. il est indépendant de i qui lui varie entre 0 et menu_size avec toujours une fenêtre de la valeur max_screen, donc i peut avoir la valeur 0 a 5 ou 3 à 8
			GlcdString("    ",GLCD_NORMAL);//efface la ligne
			GlcdCurseur(11,j);//et je me repositionne
			if(MonModel.MX[i-1].Reglages[1]!=0 || MonModel.MX[i-1].Reglages[4]!=0)
			{
			GlcdLenString_P(Nom_ex[MonModel.MX[i-1].Reglages[0]],GLCD_NORMAL,2,Taille_MENU);
			GlcdLenString_P(Nom_ex[MonModel.MX[i-1].Reglages[2]],GLCD_NORMAL,1,Taille_MENU);
			GlcdLenString_P(Nom_ex[MonModel.MX[i-1].Reglages[3]],GLCD_NORMAL,2,Taille_MENU);				
			}else
			{
			GlcdLenString("Off",GLCD_NORMAL,3,Taille_MENU);	
			}

			j++; //ligne suivante
		}
	}
	char str[5];

	if(Temp_value!=MonModel.MX[Mini_Nfo.B_Index-2].Valeurs || Mini_Nfo.B_Index==RETOUR)
	{
		Temp_value=MonModel.MX[Mini_Nfo.B_Index-2].Valeurs;
		GlcdgotoXY(54,0);
		GlcdString("     ",GLCD_GRAS);
	}	
	if(MonModel.MX[Mini_Nfo.B_Index-2].Reglages[R_MX_PC1]!=0 || MonModel.MX[Mini_Nfo.B_Index-2].Reglages[R_MX_PC2]!=0)
	{
		GlcdCurseur(11,0);
		GlcdString(itoa(MonModel.MX[Mini_Nfo.B_Index-2].Valeurs,str,DEC),GLCD_GRAS); //Affichage		
	}

	
}
//-------------Menu gestion des sortie voix du recepteur
void Vx(void){
	while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
	{
		char Menu_Index = Affichage_Menu(M_VxRx,MiniVx_main);
		if(Menu_Index==RETOUR){
			break;
		}
		else{
			//je récupère le nom du réglage choisi
			R_Vx[0].Nom=M_VxRx[Menu_Index+2].Nom; //Plus 2 pour le titre et le retour j'attribue le nom au réglage générique
			Mini_Nfo.C_Nfo1=Menu_Index;
			Affichage_Reglage(R_Vx,MonModel.VX[Menu_Index].Reglages,Nom_ex,MiniVx);
		}
	}
	Sauv_Vx();
}

void MiniVx()
{
	char str[5];
	static char Temp_value;
	
	if(Temp_value!=MonModel.VX[Mini_Nfo.C_Nfo1].Valeurs)
	{
		Temp_value=MonModel.VX[Mini_Nfo.C_Nfo1].Valeurs;
		GlcdgotoXY(54,0);
		GlcdString("     ",GLCD_GRAS);
	}else
	{
	GlcdCurseur(11,0);
	GlcdString(itoa(MonModel.VX[Mini_Nfo.C_Nfo1].Valeurs,str,DEC),GLCD_GRAS);
	}

}

void MiniVx_main()
{		byte Max_screen;
		byte Menu_Size = M_VxRx[0].Act-1;
		static char Temp_value,Temp_index;
		char str[5];
		

	if(Menu_Size<5){Max_screen=Menu_Size;}else{Max_screen=NBR_LIGNE_MAX;}//je definie le max screen en fonction du nombre d'information a afficher
		byte j=2;
		for( byte i=Mini_Nfo.C_Menu_start;i<(Mini_Nfo.C_Menu_start+Max_screen);i++){ //on affiche les lignes du menu sur la zone visible de l'écran (le Max_screen, ici 5), les lignes sont les 5 de la listes meme si la liste est longue de 20 items
				if(j<NBR_LIGNE_MAX+1){
				GlcdCurseur(11,j); //j sert a positionner le curseur sur les bonnes lignes. il est indépendant de i qui lui varie entre 0 et menu_size avec toujours une fenêtre de la valeur max_screen, donc i peut avoir la valeur 0 a 5 ou 3 à 8
				GlcdString("    ",GLCD_NORMAL);//efface la ligne
				GlcdCurseur(11,j);//et je me repositionne
				GlcdLenString_P(Nom_ex[MonModel.VX[i-1].Reglages[0]],GLCD_NORMAL,4,Taille_MENU);
				j++; //ligne suivante
				}
		}
	
	if(Temp_value!=MonModel.VX[Mini_Nfo.B_Index-2].Valeurs || Mini_Nfo.B_Index==1)
		{
			Temp_value=MonModel.VX[Mini_Nfo.B_Index-2].Valeurs;
			GlcdgotoXY(54,0);
			GlcdString("     ",GLCD_GRAS);
		}
	else
		{
			GlcdCurseur(11,0);
			GlcdString(itoa(MonModel.VX[Mini_Nfo.B_Index-2].Valeurs,str,DEC),GLCD_GRAS);
		}
		
}


