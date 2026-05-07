/*Ensemble de sous programme pour afficher une menu déroulant sur l'écran
 En parametre j'envoie:
 la liste, le menu size, le max screen (permettant ainsi d'ajuster la hauteur du menu) et je renvoi l'index selectioner par le bp central, permettant ainsi d'etre traiter a l'extérieur.
 //Menu_Size=nombre d'article dans le menu
 //Max_screen=Nombre visible a l'écran
 */

#define NBR_LIGNE_MAX 5 // nombre de ligne maximum de la zone du menu. exclus le titre


unsigned long BL_Millis; //memoire pour le back light

char Menu(char* Titre, char* Menu[],int Menu_Size) //menu size correspond au nombre d'item sans le premier qui correspond au titre
{
  int i,j=1; //valeur pour le scroll

  int Menu_Start=0; //mise a 1 pour le premier tour, correspondant au premier index
  int Index=0; //index du menu, pointeur pour le défillement et la selection. vari de 0 a la valeur menu_size
  int show;//valeur de visu pour souligne le menu, indépendante de l'index désigne la surbrillance dans le menu.
  int Max_screen;
  if(Menu_Size<5){
    Max_screen=Menu_Size+1;
  }
  else{
    Max_screen=NBR_LIGNE_MAX;
  }//je definie le max screen en fonction du nombre d'information a afficher

  //Debut de fonctionnement du menu
  GlcdClear(); //J'efface l'écran
  //début de l'affichage
  char Str[5]; 
  while(1)       // je reste dans le menu jusqu'a une action de sélection spécifique (appuis sur le bp OK)
  {  

    GlcdCurseur(0,0);
    GlcdString("             ",1);
    GlcdCurseur(0,0);
    GlcdString(Titre,2); //affichage de la première ligne, celle ci ne change pas. il s'agit du premier item de la liste


          for(i=Menu_Start;i<(Menu_Start+Max_screen);i++) //on affiche les lignes du menu sur la zone visible de l'écran (le Max_screen, ici 5), les lignes sont les 5 de la listes meme si la liste est longue de 20 items
          {
          GlcdCurseur(0,j); //j sert a positionner le curseur sur les bonnes lignes. il est indépendant de i qui lui varie entre 0 et menu_size avec toujours une fenêtre de la valeur max_screen, donc i peut avoir la valeur 0 a 5 ou 3 à 8
          GlcdString("              ",1);//efface la ligne
          GlcdCurseur(0,j);//et je me repositionne
          if(i==Index){show=3;} //si dans l'index on affiche en inverse
          else {show=1;}
         if(i==0){
           GlcdString("Retour",show); //je suis au debut j'affiche le retour
           }else{
           GlcdString(Menu[i-1],show);//je rajoute 1 car le premier item de la liste est le titre
           }
          
          j++; //ligne suivante
          }
          
      if(Menu_Size>NBR_LIGNE_MAX-1){
        if(Menu_Start>0){GlcdgotoXY(78,1);GlcdASCII(0x80,1);}//affichage de la fleche vers le haut
        if((Menu_Start+Max_screen-1)<(Menu_Size)){GlcdgotoXY(78,NBR_LIGNE_MAX);GlcdASCII(0x81,1);}//affichage de la fleche vers le bas     
      }
      
         j=1; //remise a zéro pour l'index. première ligne, j est le numéro de la ligne  

    if(Menu_Size>NBR_LIGNE_MAX-1){
      if(Menu_Start>0){
        GlcdgotoXY(78,1);
        GlcdASCII(0x80,1);
      }//affichage de la fleche vers le haut
      if((Menu_Start+Max_screen-1)<(Menu_Size)){
        GlcdgotoXY(78,NBR_LIGNE_MAX);
        GlcdASCII(0x81,1);
      }//affichage de la fleche vers le bas     
    }

    do{
      Joystick(Jx,Jy,Ent,Ch); //je récupère les infos du joystick, et je ne sort que si il y a un changement
    }
    while(Ch==0);


  //  delay(200); //tempo

    Index=Index+Jy; //je modifie l'index en fonction du sens car Jy est égal soit a 1 soit a -1.
    if(Menu_Size>NBR_LIGNE_MAX-1){
      if(Index>Menu_Start+Max_screen-2){
        Menu_Start++;
      } //je déplace la zone visible lorsque je sort de l'encadrement. Le moins 2 est là pour toujours mettre l'élément en surbrillance a 1 ligne de la fin
      if(Index<Menu_Start+1){
        Menu_Start--;
      } //idem mais dans l'autre sens
      Menu_Start=constrain(Menu_Start,0,(Menu_Size-Max_screen+1)); //je contrant les valeur du menu start apres ce qui permet de sélectionner le dernier éléments comme le premier
    }   
    Index=constrain(Index,0,Menu_Size);
    
    
    if(Ent==1){
      if(Index==0){
        delay(20);
        return RETOUR;
      }
      else{
        delay(20);
        return Index-1;
      }
    }
  }
}


//-----Menu reglage

void Reglage(char* Titre, char* Menu[],char Value[], char Limits[][4], char* Text[], char Val_rt[], int Menu_Size) //menu size correspond au nombre d'item sans le premier qui correspond au titre, max_screen correspond a la taille de la liste a afficher
{
  int i,j=1; //valeur pour le scroll
  char* Str_Retour;
  int Menu_Start=0; //mise a 1 pour le premier tour, correspondant au premier index
  int Index =0,Indexx=0; //index du menu, pointeur pour le défillement et la selection. vari de 0 a la valeur menu_size
  int Show,Show1;//valeur de visu pour souligne le menu, indépendante de l'index désigne la surbrillance dans le menu.
  long TR_Millis;//valeur de mémorisation des millis pour affichage tranquille de la valeur Temps reel (Val_tr)
  int Max_screen;

  if(Menu_Size<5){
    Max_screen=Menu_Size+1;
  }
  else{
    Max_screen=NBR_LIGNE_MAX;
  }//je definie le max screen en fonction du nombre d'information a afficher

  //Debut de fonctionnement du menu
  GlcdClear(); //J'efface l'écran
  //début de l'affichage
  char Str[5]; 
  while(1)       // je reste dans le menu jusqu'a une action de sélection spécifique (appuis sur le bp OK)
  {  

    GlcdCurseur(0,0);
    GlcdString("             ",1);
    GlcdCurseur(0,0);
    GlcdLenString(Titre,2,5); //affichage de la première ligne, celle ci ne change pas. il s'agit du premier item de la liste
    //--Affichage de la valeur Temps Reel lors des miouvements dans le menu

    if(Limits[0][3]==TR ){
      GlcdCurseur(11,0);
      GlcdString(":    ",1);
      GlcdCurseur(12,0);
      if(Limits[Index][0]!=RETOUR){
        if(Limits[0][2]==-1){ //si egal a -1 alors je varie en fonctions de l'index sinon je garde une valeur fixe
          GlcdString(itoa(Val_rt[Value[Index-1]],Str,DEC),1);
        }
        else{
          GlcdString(itoa(Val_rt[Limits[0][2]],Str,DEC),1);//j'affiche la valeur demander dans le limits[][2]
        }
      }
    } 



    for(i=Menu_Start;i<(Menu_Start+Max_screen);i++) //on affiche les lignes du menu sur la zone visible de l'écran (le Max_screen, ici 5), les lignes sont les 5 de la listes meme si la liste est longue de 20 items
    {
      GlcdCurseur(0,j); //j sert a positionner le curseur sur les bonnes lignes. il est indépendant de i qui lui varie entre 0 et menu_size avec toujours une fenêtre de la valeur max_screen, donc i peut avoir la valeur 0 a 5 ou 3 à 8
      GlcdString("              ",1);//efface la ligne
      GlcdCurseur(0,j);//et je me repositionne
      if(i==Index){
        if(Indexx==0){
        Show=3;
        Show1=1;
        }else{
         Show=1;
         Show1=3;
        }
      } //si dans l'index on affiche en inverse
      else {
        Show=1;
        Show1=1;
      }
      if(i==0){
        GlcdString("Retour",Show); //je suis au debut j'affiche le retour
      }
      else{
        GlcdString(Menu[i-1],Show);//je rajoute 1 car le premier item de la liste est le titre
      }
      Value[i-1]=constrain((Value[i-1]),Limits[i][2],Limits[i][3]);//limitation direct des valeurs dans les limites prévu
      if(Limits[i][1]==VISIBLE && (Limits[i][0]==ANA || Limits[i][0]==TOR )){//si je suis pas sur VISIBLE j'affiche les valeurs valable pour autre chose que le retour
        GlcdCurseur(12,j);
        GlcdString(itoa(Value[i-1],Str,DEC),Show1);
      }
      if(Limits[i][1]==VISIBLE && Limits[i][0]==TXT ){//si je suis pas sur 201 j'affiche les valeurs valable pour autre chose que le retour
        GlcdCurseur(12,j);
        GlcdLenString(Text[Value[i-1]],Show1,4);//je limitte a 4 la longeurs
      }

      j++; //ligne suivante
    }

    if(Menu_Size>NBR_LIGNE_MAX-1){
      if(Menu_Start>0){
        GlcdgotoXY(78,1);
        GlcdASCII(0x80,1);
      }//affichage de la fleche vers le haut
      if((Menu_Start+Max_screen-1)<(Menu_Size)){
        GlcdgotoXY(78,NBR_LIGNE_MAX);
        GlcdASCII(0x81,1);
      }//affichage de la fleche vers le bas     
    }
    j=1; //remise a zéro pour l'index. première ligne   


    
    TR_Millis=millis();
    do{
      Joystick(Jx,Jy,Ent,Ch); //je récupère les infos du joystick, et je ne sort que si il y a un changement


      //--Affichage de la valeur Temps Reel pendant les temps d'attente
      if(Limits[0][3]==TR && millis() > TR_Millis){
        TR_Millis=millis()+100;
        GlcdCurseur(11,0);
        GlcdString(":    ",1);
        GlcdCurseur(12,0);
        if(Limits[Index][0]!=RETOUR){
          if(Limits[0][2]==-1){ //egal a zéro alors je varie en fonctions de l'index
            GlcdString(itoa(Val_rt[Value[Index-1]],Str,DEC),1);
          }
          else{
            GlcdString(itoa(Val_rt[Limits[0][2]],Str,DEC),1);
          }
        }
      }

    }
    while(Ch==0);

    //--pause pour ralentir le défilement
    delay(5);

    if(Indexx==0){
    //--Modification de la fenetre visible sur la liste total
    Index=Index+Jy; //je modifie l'index en fonction du sens car Jy est égal soit a 1 soit a -1.
    if(Menu_Size>NBR_LIGNE_MAX-1){
      if(Index>Menu_Start+Max_screen-2){
        Menu_Start++;
      } //je déplace la zone visible lorsque je sort de l'encadrement. Le moins 2 est là pour toujours mettre l'élément en surbrillance a 1 ligne de la fin
      if(Index<Menu_Start+1){
        Menu_Start--;
      } //idem mais dans l'autre sens
      Menu_Start=constrain(Menu_Start,0,(Menu_Size-Max_screen+1)); //je contrant les valeur du menu start apres ce qui permet de sélectionner le dernier éléments comme le premier
    }   
    Index=constrain(Index,0,Menu_Size);
    }
    if(Indexx==1){
    //--Exécution des commandes en fonction des codes
    if(Jx!=0 && Limits[Index][0]==ANA){
      Value[Index-1]=constrain((Value[Index-1]+Jx),Limits[Index][2],Limits[Index][3]);
    } //-3 sur les values car j'enleve le retour et le zéro et que je me base sur la longeur du menu
    if(Jx!=0 && Limits[Index][0]==TOR){
      Value[Index-1]=constrain((Value[Index-1]+(Jx<<1)),Limits[Index][2],Limits[Index][3]);
    }
    if(Jx!=0 && Limits[Index][0]==TXT){
      Value[Index-1]=constrain((Value[Index-1]+Jx),Limits[Index][2],Limits[Index][3]);
    }
    }
    if(Ent==1 && Indexx==0 && Limits[Index][0]!=RETOUR){ Indexx=1; Show1=3;
    }else{ //on bascule de l'un a l'autre
    if(Ent==1 && Indexx==1 && Limits[Index][0]!=RETOUR){ Indexx=0; Show1=1;}
    }
    if(Ent==1 && Limits[Index][0]==RETOUR){
      return;
    }

  }
}

