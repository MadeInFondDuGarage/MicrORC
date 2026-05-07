
char* M_mx[]={
  "Mx1",
  "Mx2",
  "Mx3",
  "Mx4",
  "Mx5",
  "Mx6"
};    

char* M_mx_r[]={
  "In 1",
  "Course 1",
  "Oper",
  "In 2",
  "Course 2",
};

char L_mx[][4]={
  {
    RETOUR,INVISIBLE,0,TR        }
  ,//valeur définissant le retour 121 pour une demande de retour

  { 
    TXT,VISIBLE,0,NBR_EX+NBR_MX -1    }  ,
  {
    ANA,VISIBLE,-100,100        }  ,
  { 
    TXT,VISIBLE,NBR_EX+NBR_MX,NBR_EX+NBR_MX +3    }  ,
  { 
    TXT,VISIBLE,0,NBR_EX+NBR_MX -1     }  ,
  {
    ANA,VISIBLE,-100,100        }   

};

void Mixage(void){

  while(1)       // Ce menu étant la racine on ne peut en sortir que avec le retour a 1
  { 
    char Menu_Index = Menu("Mix",M_mx,6);
    L_mx[0][2]=Menu_Index; //Attribution pour la valeur temps réel
    if(Menu_Index==RETOUR){
      break;
    }
     else{
      //je récupère le nom du réglage choisi
      Reglage(M_mx[Menu_Index],M_mx_r,Mx_reglage[Menu_Index],L_mx,Nom_ex,MX,5);
    }
  }
  
  Sauv_Mx();

}


