/*Joystick
 ici definition du retour du joystick
 avec quelque retours Jy compris entre +1 et -1 et Jx entre +1 et -1
 Le 06/07/2012: mise en place de la structure de base
 */
#define BP_DEBOUNCE    5 // Value for debounce. Lower for more speed, upper for slow. Good value 8 for rotary, 10 or 12 for BP
static char mem_rot;//memoire pour la touche entrÃ©e 

void Joystick(char &Jx, char &Jy, char &Ent, char &Ch)
{
 
 static byte mem_ent;//memoire pour la touche entrée 
 
  Jx=0; 
  Jy=0; 
  Ent=0; 
  Ch=0;
  //mise en place d'une structure simple pour la sÃ©lection. plus facile a comprendre. les valeurs sont a titre informatif car il varie lÃ©gÃ¨rement d'une platine a l'autre

  static byte mem_ent_1,mem_ent_2,mem_j_1,mem_j_2,mem_j_3;//memoire pour la touche entrée

  
  Ent=Jx=Jy=0;
  
    if(digitalRead(ROT_A)==1){mem_j_1++;}
    if(digitalRead(ROT_B)==1){mem_j_1++;}
  
    if(mem_j_1>BP_DEBOUNCE)
    {
      if(digitalRead(ROT_A)==0){mem_j_2++;}
                        if(mem_j_2>BP_DEBOUNCE){Jx=-1;Jy=-1;mem_j_2=mem_j_1=0;}
      if(digitalRead(ROT_B)==0){mem_j_3++;}
                        if(mem_j_3>BP_DEBOUNCE){Jx=1;Jy=1;mem_j_3=mem_j_1=0;}  
                }
                
                 if(digitalRead(ROT_ENT)==1 ){mem_ent_1++;}
             if(mem_ent_1>BP_DEBOUNCE)
                  {
                     if(digitalRead(ROT_ENT)==0 ){mem_ent_2++;}
             if(mem_ent_2>BP_DEBOUNCE){Ent=1;mem_ent_2=mem_ent_1=0;}
                  }

}




