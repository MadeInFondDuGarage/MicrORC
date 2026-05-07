/*
*Ici zone de définition des templates
*/

/*Spektrum out like*/
void Templ_spektrum(void)
{
	/*Définition d'un modèle de base pour les umx*/
	/*rien n'est modifier sur les EX et MX, uniquement les sortie sont adapter*/
	
	init_template();
	
 //--Nom du modele
 MonModel.Nom_model[0]='U';
 MonModel.Nom_model[1]='M';
 MonModel.Nom_model[2]='X';
 MonModel.Nom_model[3]=' ';
 MonModel.Nom_model[4]='l';
 MonModel.Nom_model[5]='i';
 MonModel.Nom_model[6]='k';
 MonModel.Nom_model[7]='e';
 
 MonModel.EX[GAZ].Reglages[R_EX_PT1]=-80;//PT1
 MonModel.EX[GAZ].Reglages[R_EX_PT2]=0;	//PT2 -Trims
 MonModel.EX[GAZ].Reglages[R_EX_PT3]=80;	//PT3
 MonModel.EX[GAZ].Reglages[R_EX_TRIMS]=PT1;	//DR
 MonModel.EX[GAZ].Reglages[R_EX_TC]=-100;	//Throttle cut

/*j'attribue les valeur de sortie dans l'ordre des umx*/
MonModel.VX[0].Reglages[R_VX_OUT]=GAZ; //Valeur de la voies
MonModel.VX[1].Reglages[R_VX_OUT]=AILERONS; //Valeur de la voies
MonModel.VX[2].Reglages[R_VX_OUT]=PROFONDEUR; //Valeur de la voies
MonModel.VX[3].Reglages[R_VX_OUT]=DERIVE; //Valeur de la voies
MonModel.VX[4].Reglages[R_VX_OUT]=AUX1; //Valeur de la voies
MonModel.VX[5].Reglages[R_VX_OUT]=AUX2; //Valeur de la voies

}

/*Delta mix and out like*/
void Templ_delta(void)
{
	init_template();
	//--Nom du modele
	MonModel.Nom_model[0]='D';
	MonModel.Nom_model[1]='E';
	MonModel.Nom_model[2]='L';
	MonModel.Nom_model[3]='T';
	MonModel.Nom_model[4]='A';
	MonModel.Nom_model[5]=' ';
	MonModel.Nom_model[6]=' ';
	MonModel.Nom_model[7]=' ';
	
	MonModel.MX[0].Reglages[R_MX_IN1]=PROFONDEUR;//ailerons par défaut
	MonModel.MX[0].Reglages[R_MX_PC1]=50;//course a zéro
	MonModel.MX[0].Reglages[R_MX_OPE]=PLUS;//+ par défaut
	MonModel.MX[0].Reglages[R_MX_IN2]=AILERONS;
	MonModel.MX[0].Reglages[R_MX_PC2]=50;

	MonModel.MX[1].Reglages[R_MX_IN1]=PROFONDEUR;//ailerons par défaut
	MonModel.MX[1].Reglages[R_MX_PC1]=50;//course a zéro
	MonModel.MX[1].Reglages[R_MX_OPE]=MOINS;//+ par défaut
	MonModel.MX[1].Reglages[R_MX_IN2]=AILERONS;
	MonModel.MX[1].Reglages[R_MX_PC2]=50;
	
	/*j'attribue les valeur de sortie */
	MonModel.VX[0].Reglages[R_VX_OUT]=GAZ; //Valeur de la voies
	MonModel.VX[1].Reglages[R_VX_OUT]=MX1; //Valeur de la voies
	MonModel.VX[2].Reglages[R_VX_OUT]=MX2; //Valeur de la voies
	MonModel.VX[3].Reglages[R_VX_OUT]=DERIVE; //Valeur de la voies
	MonModel.VX[4].Reglages[R_VX_OUT]=AUX1; //Valeur de la voies
	MonModel.VX[5].Reglages[R_VX_OUT]=AUX2; //Valeur de la voies
			
}


/*V-Tail mix and out like*/
void Templ_vtail(void)
{
	init_template();
	 //--Nom du modele
	 MonModel.Nom_model[0]='V';
	 MonModel.Nom_model[1]='-';
	 MonModel.Nom_model[2]='T';
	 MonModel.Nom_model[3]='A';
	 MonModel.Nom_model[4]='I';
	 MonModel.Nom_model[5]='L';
	 MonModel.Nom_model[6]=' ';
	 MonModel.Nom_model[7]=' ';
	 
	MonModel.MX[0].Reglages[R_MX_IN1]=PROFONDEUR;//ailerons par défaut
	MonModel.MX[0].Reglages[R_MX_PC1]=50;//course a zéro
	MonModel.MX[0].Reglages[R_MX_OPE]=PLUS;//+ par défaut
	MonModel.MX[0].Reglages[R_MX_IN2]=DERIVE;
	MonModel.MX[0].Reglages[R_MX_PC2]=50;

	MonModel.MX[1].Reglages[R_MX_IN1]=PROFONDEUR;//ailerons par défaut
	MonModel.MX[1].Reglages[R_MX_PC1]=50;//course a zéro
	MonModel.MX[1].Reglages[R_MX_OPE]=MOINS;//+ par défaut
	MonModel.MX[1].Reglages[R_MX_IN2]=DERIVE;
	MonModel.MX[1].Reglages[R_MX_PC2]=50;	 
	 
	/*j'attribue les valeur de sortie */
	MonModel.VX[0].Reglages[R_VX_OUT]=GAZ; //Valeur de la voies
	MonModel.VX[1].Reglages[R_VX_OUT]=AILERONS; //Valeur de la voies
	MonModel.VX[2].Reglages[R_VX_OUT]=MX1; //Valeur de la voies
	MonModel.VX[3].Reglages[R_VX_OUT]=MX2; //Valeur de la voies
	MonModel.VX[4].Reglages[R_VX_OUT]=AUX1; //Valeur de la voies
	MonModel.VX[5].Reglages[R_VX_OUT]=AUX2; //Valeur de la voies
	 
}


/*gaz vers profondeur mix and out like*/
void Templ_gaz2prof(void)
{
	init_template();
	//--Nom du modele
	MonModel.Nom_model[0]='G';
	MonModel.Nom_model[1]='2';
	MonModel.Nom_model[2]='P';
	MonModel.Nom_model[3]=' ';
	MonModel.Nom_model[4]='T';
	MonModel.Nom_model[5]='2';
	MonModel.Nom_model[6]='E';
	MonModel.Nom_model[7]=' ';
	
	MonModel.MX[0].Reglages[R_MX_IN1]=PROFONDEUR;//ailerons par défaut
	MonModel.MX[0].Reglages[R_MX_PC1]=100;//course a zéro
	MonModel.MX[0].Reglages[R_MX_OPE]=PLUS;//+ par défaut
	MonModel.MX[0].Reglages[R_MX_IN2]=GAZ;
	MonModel.MX[0].Reglages[R_MX_PC2]=10;
	
	/*j'attribue les valeur de sortie */
	MonModel.VX[0].Reglages[R_VX_OUT]=GAZ; //Valeur de la voies
	MonModel.VX[1].Reglages[R_VX_OUT]=AILERONS; //Valeur de la voies
	MonModel.VX[2].Reglages[R_VX_OUT]=MX1; //Valeur de la voies
	MonModel.VX[3].Reglages[R_VX_OUT]=DERIVE; //Valeur de la voies
	MonModel.VX[4].Reglages[R_VX_OUT]=AUX1; //Valeur de la voies
	MonModel.VX[5].Reglages[R_VX_OUT]=AUX2; //Valeur de la voies
	
}

/*ailerons vers derive mix and out like*/
void Templ_ail2der(void)
{
	init_template();
	//--Nom du modele
	MonModel.Nom_model[0]='A';
	MonModel.Nom_model[1]='2';
	MonModel.Nom_model[2]='D';
	MonModel.Nom_model[3]=' ';
	MonModel.Nom_model[4]='A';
	MonModel.Nom_model[5]='2';
	MonModel.Nom_model[6]='R';
	MonModel.Nom_model[7]=' ';
	
	MonModel.MX[0].Reglages[R_MX_IN1]=DERIVE;//ailerons par défaut
	MonModel.MX[0].Reglages[R_MX_PC1]=100;//course a zéro
	MonModel.MX[0].Reglages[R_MX_OPE]=PLUS;//+ par défaut
	MonModel.MX[0].Reglages[R_MX_IN2]=AILERONS;
	MonModel.MX[0].Reglages[R_MX_PC2]=20;
	
	/*j'attribue les valeur de sortie */
	MonModel.VX[0].Reglages[R_VX_OUT]=GAZ; //Valeur de la voies
	MonModel.VX[1].Reglages[R_VX_OUT]=AILERONS; //Valeur de la voies
	MonModel.VX[2].Reglages[R_VX_OUT]=PROFONDEUR; //Valeur de la voies
	MonModel.VX[3].Reglages[R_VX_OUT]=MX1; //Valeur de la voies
	MonModel.VX[4].Reglages[R_VX_OUT]=AUX1; //Valeur de la voies
	MonModel.VX[5].Reglages[R_VX_OUT]=AUX2; //Valeur de la voies
	
}

void init_template(void)
{
	 //--Sauvegarde du temps radio
	 MonModel.Time.Minutes=0;//raz des minutes
	 MonModel.Time.Heures=0;//raz des heures

	 for(byte channel=0;channel<NBR_EX;channel++){
		 MonModel.EX[channel].Reglages[R_EX_REVERSE]=0; //Sens
		 MonModel.EX[channel].Reglages[R_EX_PT1]=-100;//PT1
		 MonModel.EX[channel].Reglages[R_EX_PT2]=0;	//PT2 -Trims
		 MonModel.EX[channel].Reglages[R_EX_PT3]=100;	//PT3
		 MonModel.EX[channel].Reglages[R_EX_COURSE]=100;	//DR
		 MonModel.EX[channel].Reglages[R_EX_EXPO]=0;	//Expo
	 }
		 MonModel.EX[GAZ].Reglages[R_EX_TRIMS]=PT1;	//DR
		 MonModel.EX[GAZ].Reglages[R_EX_TC]=-100;	//Expo
		 
	 for(byte channel=0;channel<NBR_MX;channel++){
		 MonModel.MX[channel].Reglages[R_MX_IN1]=AILERONS;//ailerons par défaut
		 MonModel.MX[channel].Reglages[R_MX_PC1]=0;//course a zéro
		 MonModel.MX[channel].Reglages[R_MX_OPE]=PLUS;//+ par défaut
		 MonModel.MX[channel].Reglages[R_MX_IN2]=AILERONS;
		 MonModel.MX[channel].Reglages[R_MX_PC2]=0;
	 }

	 for(byte channel=0;channel<NBR_VX;channel++){
		 if(channel<NBR_EX){ //temps que je suis sur des valeurs ou des commandes existent je les attribuer
			 MonModel.VX[channel].Reglages[R_VX_OUT]=channel; //Valeur de la voies
			 MonModel.VX[channel].Reglages[R_VX_REVERSE]=1;	//direction -> Normal
		 }
		 else{//Sinon je les desactives
			 MonModel.VX[channel].Reglages[R_VX_OUT]=0;
			 MonModel.VX[channel].Reglages[R_VX_REVERSE]=0; //ici zéro pour desactiver la sortie par defaut au dela du nombre d'EX si existe
		 }
		 MonModel.VX[channel].Reglages[R_VX_PT1]=-100;	//PT1
		 MonModel.VX[channel].Reglages[R_VX_PT2]=0;		//PT2
		 MonModel.VX[channel].Reglages[R_VX_PT3]=100;	//PT3
	 }

	 MonModel.Chrono.Reglages[R_CHRONO_IN]=GAZ;//Gaz par défaut
	 MonModel.Chrono.Reglages[R_CHRONO_SENS]=INFERIEUR;
	 MonModel.Chrono.Reglages[R_CHRONO_SEUIL]=-80;//valeur de déclenchement
	 MonModel.Chrono.Reglages[R_CHRONO_TIME]=5;//5minutes
}