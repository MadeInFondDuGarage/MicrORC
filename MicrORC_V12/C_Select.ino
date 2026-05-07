									

void Select(void){
	GlcdClear();
    char Menu_Index = Affichage_Menu(M_Select,MiniTempo);      
}

void Ouvrir(void){
  
  byte NumModel=MonModel.Num_model,first=1; //valeur local du numero de model
  word Start_Nom;
  char str[8]="       ", str1[1];

  GlcdClear();
  GlcdCurseur(0,0);
  GlcdLenString_P(M_Select[2].Nom,GLCD_GRAS,8);
	
  while(1)       // Ce menu etant la racine on ne peut en sortir que avec le retour a 1
  { 
	
        Joystick();
	NumModel=constrain((NumModel+Joy.Jx),0,5);
	
	GlcdCurseur(0,2);
	GlcdString(itoa(NumModel,str1,DEC),GLCD_NORMAL);	
	GlcdString(":",GLCD_NORMAL);	
	if(Joy.Ch!=0 || first==1)
		{
		first=0;
		Start_Nom = EE_START_MODEL +(NumModel*EE_LEN_MODEL) + EE_NOM;// par le nombre de byte en tout

		for(byte i=0; i<8;i++)
			{
			str[i]=EEPROM.read(i+Start_Nom);
			}
		}	

	GlcdLenString(str,GLCD_NORMAL,8);
	
	GlcdCurseur(0,5);
	if(NumModel==MonModel.Num_model){GlcdString_P(T_RETOUR,GLCD_INVERSE);}
		else{GlcdString_P(T_OK,GLCD_INVERSE);GlcdString("   ",GLCD_NORMAL);}
	
      if(Joy.Ent==1 && MonModel.Num_model!=NumModel){
      MonModel.Num_model=NumModel;
      EEPROM.write(EE_NUM_MODEL,MonModel.Num_model); //numéro du modele 
      Charge_Model();
      delay(500);

      GlcdClear();
      GlcdCurseur(0,2);
      GlcdString_P(T_CHARGE,GLCD_NORMAL);
      GlcdCurseur(0,3);
      GlcdString_P(T_NUM,1);
      GlcdString(itoa(MonModel.Num_model,str,DEC),GLCD_NORMAL);
      GlcdCurseur(0,4);
      GlcdLenString(MonModel.Nom_model,GLCD_NORMAL,8);
      delay(1000);

      break;
    }
    else{
		if(Joy.Ent==1){ break;}
    }
  }

}


void Clone(void){
	
	byte NumModel=MonModel.Num_model,first=1; //valeur local du numero de model
	word Start_Nom;
	char str[8]="       ", str1[1];

	GlcdClear();
	GlcdCurseur(0,0);
	GlcdLenString_P(T_CLONE,GLCD_GRAS,8);
	
	
	while(1)       // Ce menu etant la racine on ne peut en sortir que avec le retour a 1
	{
		Joystick();
		NumModel=constrain((NumModel+Joy.Jx),0,5);
		
		GlcdCurseur(0,2);
		GlcdString(itoa(NumModel,str1,DEC),GLCD_NORMAL);
		GlcdString(":",GLCD_NORMAL);
		if(Joy.Ch!=0 || first==1)
		{
			first=0;
			Start_Nom = EE_START_MODEL +(NumModel*EE_LEN_MODEL) + EE_NOM;// par le nombre de byte en tout

			for(byte i=0; i<8;i++)
			{
				str[i]=EEPROM.read(i+Start_Nom);
			}
		}

		GlcdLenString(str,GLCD_NORMAL,8);
		
		GlcdCurseur(0,5);
		if(NumModel==MonModel.Num_model){GlcdString_P(T_RETOUR,GLCD_INVERSE);}
		else{GlcdString_P(T_OK,GLCD_INVERSE);GlcdString("   ",GLCD_NORMAL);}
		
		if(Joy.Ent==1 && MonModel.Num_model!=NumModel){
			first=MonModel.Num_model; //je sauvegarde la position actuel
			MonModel.Num_model=NumModel;
			
			Charge_Model(); //je charge le modele en memoire;
			
			MonModel.Num_model=first; //je repasse sur l'emplacement mémoire initial
			
			delay(500);
			//et je le sauvegarde sur l'emplacement actuel
			
			Sauv_Nom();
			Sauv_Chrono();
			Sauv_Ex();
			Sauv_Mx();
			Sauv_Vx();
			
			GlcdClear();
			GlcdCurseur(0,2);
			GlcdString_P(T_CHARGE,GLCD_NORMAL);
			GlcdCurseur(0,3);
			GlcdString_P(T_NUM,1);
			GlcdString(itoa(MonModel.Num_model,str,DEC),GLCD_NORMAL);
			GlcdCurseur(0,4);
			GlcdLenString(MonModel.Nom_model,GLCD_NORMAL,8);
			delay(1000);

			break;
		}
		else{
			if(Joy.Ent==1){ break;}
		}
	}

}

void Template(void){
char Menu_Index = Affichage_Menu(M_Templates,Vide);
//Pour l'instant je ne choisi pas entre différents model pres enregistrer donc un seul appel avec retour menu supérieur donc index
if(Menu_Index!=RETOUR)
	{
	if(Menu_Index==0){Templ_spektrum();}
	if(Menu_Index==1){Templ_delta();}
	if(Menu_Index==2){Templ_vtail();}
	if(Menu_Index==3){Templ_gaz2prof();}
	if(Menu_Index==4){Templ_ail2der();}
	Sauv_Nom();
	Sauv_Chrono();
	Sauv_Ex();
	Sauv_Mx();
	Sauv_Vx();	
	}
}

void Raz_Menu(void){
char Menu_Index = Affichage_Menu(M_Raz,Vide);
//Pour l'instant je ne choisi pas entre différents model pres enregistrer donc un seul appel avec retour menu supérieur donc index
if(Menu_Index!=RETOUR){Raz();}
}

void Raz(void){

  //--Nom du modele
  MonModel.Nom_model[0]='M';
  MonModel.Nom_model[1]='y';
  MonModel.Nom_model[2]=' ';
  MonModel.Nom_model[3]='p';
  MonModel.Nom_model[4]='l';
  MonModel.Nom_model[5]='a';
  MonModel.Nom_model[6]='n';
  MonModel.Nom_model[7]='e';


	init_template();
  

  //en sortie je reinitialise le modèle en cours pour tous les paramètres en mode défaut
  Sauv_Nom();
  Sauv_Ex();
  Sauv_Mx();
  Sauv_Vx();
  Sauv_Chrono();

  EEPROM.write(EE_START_MODEL + (MonModel.Num_model*EE_LEN_MODEL)+ EE_TIME,0);
  EEPROM.write(EE_START_MODEL + (MonModel.Num_model*EE_LEN_MODEL)+ EE_TIME + 1 ,0);

  GlcdClear();
  GlcdCurseur(5,0);
  GlcdString("OK",3);
  delay(1000);

}









