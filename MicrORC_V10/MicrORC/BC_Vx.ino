

char* M_vx[]={
  "Vx1",
  "Vx2",
  "Vx3",
  "Vx4",
  "Vx5",
  "Vx6"
};

char* M_vx_r[]={
  "In",
  "Reverse",
  "PT1",
  "PT2",
  "PT3",
};

char L_vx[][4]={
  {
    RETOUR,INVISIBLE,0,TR      }
  ,//valeur définissant le retour 121 pour une demande de retour
  
  { 
    TXT,VISIBLE,0,NBR_EX+NBR_MX -1 } //je lis la liste en entier
  
   ,
  {
    ANA,VISIBLE,-1,1      } //au passage par zéro cela permet de désactiver la sortie
  ,
  {
    ANA,VISIBLE,-100,100      }
  ,
  {
    ANA,VISIBLE,-100,100      }
  ,
  {
    ANA,VISIBLE,-100,100      }
};

void Vx(void){

  while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Vx->Rx",M_vx,6);
    L_vx[0][2]=Menu_Index; //Attribution pour la valeur temps réel
    if(Menu_Index==RETOUR){
      break;
    }
     else{
      //je récupère le nom du réglage choisi
      Reglage(M_vx[Menu_Index],M_vx_r,Vx_reglage[Menu_Index],L_vx,Nom_ex,VX,5);//6 est le nombre de réglage apres le titre et le retour
    }
  }
    Sauv_Vx();
}

