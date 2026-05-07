/*Joystick
 ici definition du retour du joystick
 avec quelque retours Jy compris entre +1 et -1 et Joy.Jx entre +1 et -1
 Le 06/07/2012: mise en place de la structure de base
 */
 
static char mem_rot;//memoire pour la touche entrée en statique car je m'en sert en dehors et aussi pour lme debounce

//------------------------------------------------------------------------------------------------------------------------
#ifdef ROT_ENCODER_ON
/*definition pour le codeur rotatif*/
void Joystick(void)
{
 static byte mem_ent_1, mem_ent_2;//memoire pour la touche entrée 
 
 Joy.Ch=Joy.Ent=Joy.Jx=Joy.Jy=0;
 
 retro_Delay=millis()+20;
	
        while(retro_Delay>millis() && Joy.Ch==0)
		{
         if(mem_rot==-1){Joy.Jx=-1;Joy.Jy=-1;Joy.Ch=1;mem_rot=0;}
		 if(mem_rot==1){Joy.Jx=1;Joy.Jy=1;Joy.Ch=1;mem_rot=0;}

		 if(digitalRead(ROT_ENT)==1 ){mem_ent_1++;}
		 if(mem_ent_1>BP_DEBOUNCE)
                  {
                 if(digitalRead(ROT_ENT)==0 ){mem_ent_2++;}
    		     if(mem_ent_2>BP_DEBOUNCE){Joy.Ent=1;Joy.Ch=1;mem_ent_2=mem_ent_1=0;}
                  }
		}	 
	 
 }

void RotaryEncoder(void)
{
  if(digitalRead(ROT_B)){
    if(digitalRead(ROT_A)){mem_rot=1;}else{mem_rot=-1;}
  }else{
    if(digitalRead(ROT_A)){mem_rot=-1;}else{mem_rot=1;}
  }

}

#else
/*definition pour 3 bp*/
void Joystick(void)
{

	static byte mem_ent_1,mem_ent_2,mem_j_1,mem_j_2,mem_j_3;//memoire pour la touche entrée

	
	Joy.Ch=Joy.Ent=Joy.Jx=Joy.Jy=0;
	
                if(digitalRead(ROT_A)==1){mem_j_1++;}
		if(digitalRead(ROT_B)==1){mem_j_1++;}
	
		if(mem_j_1>BP_DEBOUNCE)
		{
			if(digitalRead(ROT_A)==0){mem_j_2++;}
                        if(mem_j_2>BP_DEBOUNCE){Joy.Jx=-1;Joy.Jy=-1;Joy.Ch=1;mem_j_2=mem_j_1=0;}
			if(digitalRead(ROT_B)==0){mem_j_3++;}
                        if(mem_j_3>BP_DEBOUNCE){Joy.Jx=1;Joy.Jy=1;Joy.Ch=1;mem_j_3=mem_j_1=0;}	
                }
                
                 if(digitalRead(ROT_ENT)==1 ){mem_ent_1++;}
		 if(mem_ent_1>BP_DEBOUNCE)
                  {
                     if(digitalRead(ROT_ENT)==0 ){mem_ent_2++;}
    		     if(mem_ent_2>BP_DEBOUNCE){Joy.Ent=1;Joy.Ch=1;mem_ent_2=mem_ent_1=0;}
                  }

}


#endif
