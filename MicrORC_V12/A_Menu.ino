/*Ensemble de sous programme pour afficher une menu déroulant sur l'écran
 En parametre j'envoie:
 la liste, le menu size, le max screen (permettant ainsi d'ajuster la hauteur du menu) et je renvoi l'index selectioner par le bp central, permettant ainsi d'etre traiter a l'extérieur.
 //Menu_Size=nombre d'article dans le menu
 //Max_screen=Nombre visible a l'écran
 */


char Affichage_Menu(struct Menu_Base Affichage[],void (*Valeur_Temps_Reel)(void)) //menu size correspond au nombre d'item sans le premier qui correspond au titre
{
	/* ---Fonctionnement---
	Le menu est defini par la structure du main 
		struct Menu_Base {
			const char* Nom;
			void (*Fonction)(void);
			const byte Act;
		};
		#define M_RETOUR	2
		#define M_FONCTION	1	//Information pour lancer la fonction associer
		#define M_INDEX		0	//Information pour remonter l'index
		typedef void(*funct_t)();
		void (*MaFunction)(void);
		void Vide(){}
	//--Infos definissant le menu réglages et les commandent possible
	#define	 TITRE				0  //commande pour info titre
	#define  RETOUR				50 //commande retour
	#define  INVISIBLE			52	//commande de masquage des valeurs
	#define  VISIBLE			51	//
	#define  TOR				53 //valeurs entre 2 points
	#define  ANA				54 //Valeur varient entre 2 points
	#define  TXT				55 //affichage du text en loop
	#define  TR					56 //affichage de la valeur Temp réel pour voir l'évolution en fonction des modifications
	
	Dans le cadre  de cette structure, le Struct[0].Nom est le titre, les Struct[0].Len est la longeur du menu total (inclus le titre mais exclus le zéro)
	Le Struct[0].Fonction doit être Vide en rapport avec une fonction inexistante-> void Vide(){}. Les autres .Fonction doivent comporter les noms des void 
	*/
		
	//-------------declaration des variables
	int i,j=1; //valeur pour le scroll
	char Menu_Start=1; //mise a 1 pour le premier tour, correspondant au premier index
	char Index=2; //index du menu, pointeur pour le défillement et la selection. vari de 1 a la valeur menu_size
	char show;//valeur de visu pour souligne le menu, indépendante de l'index désigne la surbrillance dans le menu.
	char Max_screen;
	byte Menu_Size = Affichage[0].Act-1;
	
	if(Menu_Size<5){Max_screen=Menu_Size;}
	else{Max_screen=NBR_LIGNE_MAX;}//je definie le max screen en fonction du nombre d'information a afficher

	//Debut de fonctionnement du menu
	GlcdClear(); //J'efface l'écran
	//début de l'affichage
	while(1)       // je reste dans le menu jusqu'a une action de sélection spécifique (appuis sur le bp OK)
	{
		
		//------------------Affichage du Titre
		GlcdCurseur(0,0);
		GlcdString("             ",1,GLCD_P_NORMAL);
		GlcdCurseur(0,0);
		GlcdString_P(Affichage[0].Nom,GLCD_GRAS,GLCD_P_NORMAL); //affichage de la première ligne, celle ci ne change pas. il s'agit du premier item de la liste
		
		//------------------Affichage du Menu
		for(i=Menu_Start;i<(Menu_Start+Max_screen);i++){ //on affiche les lignes du menu sur la zone visible de l'écran (le Max_screen, ici 5), les lignes sont les 5 de la listes meme si la liste est longue de 20 items
			GlcdCurseur(0,j); //j sert a positionner le curseur sur les bonnes lignes. il est indépendant de i qui lui varie entre 0 et menu_size avec toujours une fenêtre de la valeur max_screen, donc i peut avoir la valeur 0 a 5 ou 3 à 8
			GlcdString("              ",GLCD_NORMAL,GLCD_P_NORMAL);//efface la ligne
			GlcdCurseur(0,j);//et je me repositionne
			if(i==Index){show=GLCD_INVERSE;}else{show=GLCD_NORMAL;} //si dans l'index on affiche en inverse
			GlcdString_P(Affichage[i].Nom,show,Taille_MENU);
			j++; //ligne suivante
		}
		j=1; //remise a zéro pour l'index. première ligne, j est le numéro de la ligne a afficher

		//------------------Affichage des fleches de defilement
		if(Menu_Size>NBR_LIGNE_MAX-1){
			if(Menu_Start>1){GlcdgotoXY(78,1);GlcdASCII(0x80,1);}//affichage de la fleche vers le haut
			if((Menu_Start+Max_screen-1)<(Menu_Size)){GlcdgotoXY(78,NBR_LIGNE_MAX);GlcdASCII(0x81,1);}//affichage de la fleche vers le bas
		}
		
		//-------------------Appel du joystick pour la gestion du menu
		do{
			Mini_Nfo.B_Index=Index;
			Mini_Nfo.C_Menu_start=Menu_Start;
			(*Valeur_Temps_Reel)();
            Joystick();	 //je récupère les infos du joystick, et je ne sort que si il y a un changement
		}while(Joy.Ch==0);
		
		//------------------Gestion de l'index
		Index=Index+Joy.Jy; //je modifie l'index en fonction du sens car Jy est égal soit a 1 soit a -1.
		if(Menu_Size>NBR_LIGNE_MAX-1){
			if(Index>Menu_Start+Max_screen-2){
				Menu_Start++;
			} //je déplace la zone visible lorsque je sort de l'encadrement. Le moins 2 est là pour toujours mettre l'élément en surbrillance a 1 ligne de la fin
			if(Index<Menu_Start+1){
				Menu_Start--;
			} //idem mais dans l'autre sens
			Menu_Start=constrain(Menu_Start,1,(Menu_Size-Max_screen+1)); //je contrant les valeur du menu start apres ce qui permet de sélectionner le dernier éléments comme le premier
		}
		Index=constrain(Index,1,Menu_Size);
		
		if(Joy.Ent==1){
			if(Affichage[Index].Act==M_RETOUR) //choix du retour dans la liste
				{
				return RETOUR;
				}
			if(Affichage[Index].Act==M_FONCTION) //choix du lancement de la fonction dans le menu
				{
				funct_t MaFunction=(funct_t) (Affichage[Index].Fonction);
				(*MaFunction)();
				GlcdClear();
				}
			else	
				{
				return Index-2;
				}

			
		}
	}
}

void Affichage_Reglage(struct Reglage_Base Affichage[],char Valeurs[],char* Texte[], void (*Valeur_Temps_Reel)(void) ) //menu size correspond au nombre d'item sans le premier qui correspond au titre
{
	/*
	la structure du menu est defini comme suis. l'ensembles des texte sont en progmem.
	les Valeur[] sont les valeurs que l'on souhaite modifier, sous la forme d'une array., le Texte est l'ensemble des informations qui seront utilisé par le define TXT (il utilise l'index en affichant le n° correspondant de l'array Texte.
	La fonction Valeur_Temp_Reel, est là pour fournir la possibilité d'afficher des informations spécifique ou la mise en place d'une action spécifique (ex mise a jour du contraste ou mise a jour de paramètre en fonction des réglages) seul l'index est passé en argument, aucun retour possible
	cela nécéssite une fonction vide si elle n'existe pas déja.
	struct Reglage_Base
	{
		const char* Nom;		//Pour le Nom du reglage, le titre en sram, les autres qui sont fixes en flash PROGMEM
		char Type;				//pour le type TITRE,RETOUR,TXT, ANA, TOR
		char Mini;				//La plage de déplacement des valeurs (les limittes ex: entre -100 et 0 ou entre 0 et 10
		char Maxi;				//La plage de déplacement des valeurs (les limittes ex: entre -100 et 0 ou entre 0 et 10
		const char* Unit;		//pour les unités que l'on souhaite affucher en plus PROGMEM obligatoire
	};
	void Vide(){}
	//--Infos definissant le menu réglages et les commandent possible
	#define	 TITRE				0  //commande pour info titre
	#define  RETOUR				50 //commande retour
	#define  INVISIBLE			52	//commande de masquage des valeurs
	#define  VISIBLE			51	//
	#define  TOR				53 //valeurs entre 2 points
	#define  ANA				54 //Valeur varient entre 2 points
	#define  TXT				55 //affichage du text en loop
	#define  TR					56 //affichage de la valeur Temp réel pour voir l'évolution en fonction des modifications
	
	*/
	//-------------declaration des varaibles
	int i,j=1; //valeur pour le scroll
	char Menu_Start=1; //mise a 1 pour le premier tour, correspondant au premier index
	byte Index=2,Indexx=0; //index du menu, pointeur pour le défillement et la selection. vari de 1 a la valeur menu_size
	char show,show1=GLCD_NORMAL,Str[5];//valeur de visu pour souligne le menu, indépendante de l'index désigne la surbrillance dans le menu.
	char Max_screen;
	byte Menu_Size = Affichage[0].Maxi-1;
	char Valeur_Mini, Valeur_Maxi,Valeur_Type, Valeur_start=Affichage[0].Mini,Valeur_Unit;

	if(Menu_Size<5){Max_screen=Menu_Size;}
	else{Max_screen=NBR_LIGNE_MAX;}//je definie le max screen en fonction du nombre d'information a afficher

	//Debut de fonctionnement du menu
	GlcdClear(); //J'efface l'écran
	//début de l'affichage
	while(1)       // je reste dans le menu jusqu'a une action de sélection spécifique (appuis sur le bp OK)
	{
		
		//------------------Affichage du Titre
		GlcdCurseur(0,0);
		GlcdString("             ",1,GLCD_P_NORMAL);
		GlcdCurseur(0,0);
		GlcdLenString_P(Affichage[0].Nom,GLCD_GRAS,5,GLCD_P_NORMAL); //affichage de la première ligne, celle ci ne change pas. il s'agit du premier item de la liste
		
		//------------------Affichage du Menu
		for(i=Menu_Start;i<(Menu_Start+Max_screen);i++){ //on affiche les lignes du menu sur la zone visible de l'écran (le Max_screen, ici 5), les lignes sont les 5 de la listes meme si la liste est longue de 20 items
			GlcdCurseur(0,j); //j sert a positionner le curseur sur les bonnes lignes. il est indépendant de i qui lui varie entre 0 et menu_size avec toujours une fenêtre de la valeur max_screen, donc i peut avoir la valeur 0 a 5 ou 3 à 8
			GlcdString("              ",GLCD_NORMAL,GLCD_P_NORMAL);//efface la ligne
			GlcdCurseur(0,j);//et je me repositionne
			
		//------------------Basculement du mode d'affichage pour le choix
			if(i==Index)
			{
				if(Indexx==0){show=GLCD_INVERSE;show1=GLCD_NORMAL;}
				else{show=GLCD_NORMAL;show1=GLCD_INVERSE;}
			} //si dans l'index on affiche en inverse
			else{show=GLCD_NORMAL;show1=GLCD_NORMAL;}
			
			GlcdString_P(Affichage[i].Nom,show,Taille_MENU);
				
			Valeur_Mini=Affichage[i].Mini;
			Valeur_Maxi=Affichage[i].Maxi;
			Valeur_Type=Affichage[i].Type;
			

			if(Valeur_Type==ANA || Valeur_Type==TOR ){//si je suis pas sur VISIBLE j'affiche les valeurs valable pour autre chose que le retour
				GlcdCurseur(11,j);
				GlcdString(itoa(Valeurs[i-Valeur_start],Str,DEC),show1);
				GlcdLenString_P(Affichage[i].Unit,show1,1);
				}
			if(Valeur_Type==TXT ){//si je suis pas sur 201 j'affiche les valeurs valable pour autre chose que le retour
				GlcdCurseur(11,j);
				GlcdLenString_P(Texte[Valeurs[i-Valeur_start]],show1,4);//je limitte a 4 la longeurs
				GlcdLenString_P(Affichage[i].Unit,show1,1);
				}
			j++; //ligne suivante
		}
		j=1; //remise a zéro pour l'index. première ligne, j est le numéro de la ligne a afficher

		//------------------Affichage des fleches de defilement
		if(Menu_Size>NBR_LIGNE_MAX-1){
			if(Menu_Start>1){GlcdgotoXY(78,1);GlcdASCII(0x80,1);}//affichage de la fleche vers le haut
			if((Menu_Start+Max_screen-1)<(Menu_Size)){GlcdgotoXY(78,NBR_LIGNE_MAX);GlcdASCII(0x81,1);}//affichage de la fleche vers le bas
		}
		
		//-------------------Appel du joystick pour la gestion du menu
		do{
			Joystick();	 //je récupère les infos du joystick, et je ne sort que si il y a un changement
			
		//-------------------gestion de la mini fonction pour les affichage de la valeur temps réel	
		Mini_Nfo.B_Index=Index;
		Mini_Nfo.C_Menu_start=Menu_Start;
		(*Valeur_Temps_Reel)();
		delay(5); //pour ralentir un peu 
			
		}while(Joy.Ch==0);
		
		//------------------Gestion de l'index
		if(Indexx==0)
		{
			Index=Index+Joy.Jy; //je modifie l'index en fonction du sens car Jy est égal soit a 1 soit a -1.
			if(Menu_Size>NBR_LIGNE_MAX-1){
				if(Index>Menu_Start+Max_screen-2){
					Menu_Start++;
				} //je déplace la zone visible lorsque je sort de l'encadrement. Le moins 2 est là pour toujours mettre l'élément en surbrillance a 1 ligne de la fin
				if(Index<Menu_Start+1){
					Menu_Start--;
				} //idem mais dans l'autre sens
				Menu_Start=constrain(Menu_Start,1,(Menu_Size-Max_screen+1)); //je contrant les valeur du menu start apres ce qui permet de sélectionner le dernier éléments comme le premier
			}
			Index=constrain(Index,1,Menu_Size);
		}

		//------------------Gestion des infos et modification
		if(Indexx==1){
			Valeur_Mini=Affichage[Index].Mini;
			Valeur_Maxi=Affichage[Index].Maxi;
			Valeur_Type=Affichage[Index].Type;			
			//--Exécution des commandes en fonction des codes
			if(Joy.Jx!=0 && Valeur_Type==ANA){
				Valeurs[Index-Valeur_start]=constrain((Valeurs[Index-Valeur_start]+Joy.Jx),Valeur_Mini,Valeur_Maxi);
			} //-3 sur les values car j'enleve le retour et le zéro et que je me base sur la longueur du menu
			if(Joy.Jx!=0 && Valeur_Type==TOR){
				Valeurs[Index-Valeur_start]=constrain((Valeurs[Index-Valeur_start]+(Joy.Jx<<1)),Valeur_Mini,Valeur_Maxi);
			}
			if(Joy.Jx!=0 && Valeur_Type==TXT){
				Valeurs[Index-Valeur_start]=constrain((Valeurs[Index-Valeur_start]+Joy.Jx),Valeur_Mini,Valeur_Maxi);
			}
		}
		//------------------Gestion de l'indexx pour le basculement de gauche a droite
		if(Joy.Ent==1 && Indexx==0 && Affichage[Index].Type!=RETOUR){Indexx=1;}//on bascule de l'un a l'autre
		else{ if(Joy.Ent==1 && Indexx==1 && Affichage[Index].Type!=RETOUR){ Indexx=0;}}
		
		//------------------Fin avec le retour
		if(Joy.Ent==1){
			if(Affichage[Index].Type==RETOUR) //choix du retour dans la liste
				{
				return ;
				}		
		}
	}
}

void Affichage_Nom (const char* Titre, char Nom[], char Len_Nom)
{
	 byte index_menu, index_nom,exit,modif;

	 index_menu=1;
	 index_nom=0;
	 exit=0;
	 modif=0;
	 GlcdClear();

	 while(exit==0){
  		 //preparation de l'écran
		 GlcdCurseur(0,0);
		 GlcdLenString_P(Titre,GLCD_GRAS,15);
		 GlcdCurseur(0,1);
		 GlcdString_P(T_MODIF,GLCD_NORMAL);
		 GlcdCurseur(0,3);
		 GlcdString("-",1);
		 for(byte i=0;i<Len_Nom;i++){
			 if(i==index_nom && index_nom <Len_Nom){
				 if(modif==1){GlcdASCII(Nom[i],GLCD_GRAS);}
				 else{ GlcdASCII(Nom[i],GLCD_INVERSE);}
			 }else{GlcdASCII(Nom[i],GLCD_NORMAL); }
		 }
		 GlcdString("- ",1);
		 
		 GlcdgotoXY(0,5);
		 if(index_nom<Len_Nom){
			 GlcdString_P(T_RETOUR,GLCD_NORMAL);
		 }
		 else{
			 GlcdString_P(T_RETOUR,GLCD_INVERSE);
			 if(Joy.Ent==1){
				 exit=1;
			 }
		 }
		 do{delay(5);Joystick();}while(Joy.Ch==0);
                 if(Joy.Ent==1){modif++;delay(100);}
                 else{
                         if(modif==0){
        			 index_nom=constrain(index_nom+Joy.Jx,0,Len_Nom);
        		 }
        		 if(modif==1){
        			 index_nom=constrain(index_nom,0,Len_Nom-1);
        			 Nom[index_nom]=constrain(Nom[index_nom]+Joy.Jx,0x20,0x7A);
        		 }
                         if(modif==2){
        			 modif=0;
        		 }
                 }
	 }

}

void VueEx(byte x, byte y,const char* Nom,char pt2,char Valeur)
{
	char Str[5];
	GlcdgotoXY(x,y);
	GlcdLenString_P(Nom,GLCD_NORMAL,4);
	itoa(pt2,Str,DEC);
	GlcdgotoXY(x,y+1);
	GlcdString("    ",GLCD_NORMAL);
	GlcdgotoXY(x+8-strlen(Str)*2,y+1);
	GlcdString(Str,GLCD_NORMAL);

	GlcdVertiClean(x+6,(y*8)+16,(y*8)+32);
	GlcdVertiLine(x+6, (y*8)+22-(Valeur/16), (y*8)+25-(Valeur/16));
	GlcdVertiClean(x+7,(y*8)+16,(y*8)+32);
	GlcdVertiLine(x+7, (y*8)+16,(y*8)+32);
	GlcdVertiClean(x+8,(y*8)+16,(y*8)+32);
	GlcdVertiLine(x+8, (y*8)+22-(Valeur/16), (y*8)+25-(Valeur/16));
}

void VueSmallEx(byte x, byte y,char Valeur)
{
	GlcdVertiClean(x,(y*8),(y*8)+16);
	GlcdVertiLine(x, (y*8)+7-(Valeur/16), (y*8)+9-(Valeur/16));
	GlcdVertiClean(x+1,(y*8),(y*8)+16);
	GlcdVertiLine(x+1, (y*8),(y*8)+16);
	GlcdVertiClean(x+2,(y*8),(y*8)+16);
	GlcdVertiLine(x+2, (y*8)+7-(Valeur/16), (y*8)+9-(Valeur/16));
	
}
