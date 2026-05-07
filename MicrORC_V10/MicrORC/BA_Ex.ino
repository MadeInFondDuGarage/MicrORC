char* M_ex_r[]={
  "Reverse",
  "PT1",
  "PT2",
  "PT3",
  "Course",
  "Expo"
};

char L_ex[][4]={
  {
    RETOUR,INVISIBLE,0,TR      }
  ,//valeur définissant le retour 121 pour une demande de retour
  {
    TOR,VISIBLE,-1,1      }
  ,
  {
    ANA,VISIBLE,-100,100      }
  ,
  {
    ANA,VISIBLE,-100,100      }
  ,
  {
    ANA,VISIBLE,-100,100      }
  ,
  {
    ANA,VISIBLE,1,100      }
  ,
  {
    ANA,VISIBLE,0,100      }
};

void Ex(void){

  //On choisi les informations lié au ailerons et autre
  while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Ex->Tx",Nom_ex,NBR_EX);      
    L_ex[0][2]=Menu_Index; //Attribution pour la valeur temps réel
    if(Menu_Index==RETOUR){
      break;
    }
    else{
      //je récupère le nom du réglage choisi
      Reglage(Nom_ex[Menu_Index],M_ex_r,Ex_reglage[Menu_Index],L_ex,0,EX,6);//6 est le nombre de réglage apres le titre et le retour
    }
  }
  
  Sauv_Ex(); //sauvegarde en EEproms

}

