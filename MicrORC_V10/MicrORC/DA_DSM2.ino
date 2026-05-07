//protocole DSM2 utilisant un module sur port série sur le TX de l'arduino


static byte DSM2_max=6;                // Nombre maximum de voie envoyer mais peut etre moindre.
static byte DSM2_header[2];
static byte DSM2_base[12] = {0x00,0xAA,0x05,0xFF,0x09,0xFF,0x0D,0xFF,0x13,0x54,0x14,0xAA};
static byte DSM2_trame[] = {0x00,0xAA,0x05,0xFF,0x09,0xFF,0x0D,0xFF,0x13,0x54,0x14,0xAA};

void DSM2bind_lp4dsm(void){ //pour le bind
  
  byte i,j;

  GlcdClear();//j'efface l'écran
  GlcdCurseur(0,1);
  GlcdString("Bind en cours",1);  
  GlcdCurseur(0,2);
  GlcdString("DSM2 LP4dsm",1);
  DSM2_header[0] = 0x80;   //mise en place du bind. on modifie l'entete.
  DSM2_header[1] = 0;
  
  delay(1000);
  j=i=0;
  
  do{Joystick(Jx,Jy,Ent,Ch);
          GlcdCurseur(i%12,4);
          GlcdString(">>",1);
          Serial.write(DSM2_header, 2);  //j'envoie l'ensemble
          Serial.write(DSM2_base, 12); //avec les valeur de base 12=au max(6) *2
          delay(14);
          GlcdString("  ",1);
          i++;
          if(i>60){i=0;j++;}
          if(j>10){GlcdCurseur(12,4);GlcdString("OK!",1);delay(1000);break;}
          
  }while(Jx==0);
  
  GlcdClear();
  
}


void DSM2view_out_lp4dsm(void){ //affichage des infos
char Str[2];
  DSM2_header[0] = 0;  
  DSM2_header[1] = 0;
  int pulse; 
          DSM2_max= 6; //limitte le nombre de data entre mini 4 et 6 suivant les entrées
     for (byte i=0; i<6; i++) { // prépare et copie les infos ppm vers dsm
          pulse=constrain(map(VX[i],-100,100,0,1000),0,0x3FF);
          DSM2_trame[i*2]   = (byte)(i<<2) | highByte(pulse); //on le convertie
          DSM2_trame[i*2+1] = lowByte(pulse); 
          }
   DSM2++;
}

void DSM2_out_lp4dsm(void){ //transmission du signal sur le tx
  Serial.write(DSM2_header, 2);
  Serial.write(DSM2_trame, DSM2_max*2); 
  DSM2++;
}
