/*
This Code has extra features 
 including a XY positioning function on Display
 and a Line Draw function on Nokia 3310 LCD 
 It is modded from the original 
 http://www.arduino.cc/playground/Code/PCD8544
 */

/* fonction utilisable
 LcdInitialise(void)            -> Initialisation.. logique forcement en setup
 LcdClear(void)                 -> pour effacer l'écran, écrit des 0 partout.
 LcdCharacter(char character)   -> écriture d'un charactère de la table ascii.
 LcdString(char *characters)    -> permet d'écrire une chaine de caractère
 LcdWrite(byte dc, byte data)   -> ecrit la valeur de data directement DC permet de stipuler si c'est une commande ou une donnée.
 GlcdPut(data)                  ->permet d'ecrire une valeur hex directement
 gotoXY(int x, int y)           -> permet de postionner le curseur avant de réaliser une écriture X egal au maxi a la largeur de l'écran et y en modulo de 8 
 GlcdsetPixel( unsigned char x, unsigned char y ) -> pour inscrire un pixel en noir.
 */

#define LCD_C     LOW
#define LCD_D     HIGH
#define NORM      1
#define INV       2

#define LCD_X     84 // en largeur l'écran peut afficher 16 caractères de 5 de large
#define LCD_Y     48 // en hauteur l'écran peut afficher 8 lignes en réaliter j'ai 65 pixel de haut la dernière ligne peut être afficher en utilisant un GlcdWrit(data, 0x01)
#define LCD_CMD   0
#define Start_ASCII 0x20

int a = 0;

PROGMEM const byte ASCII[][5] =             // table ascii des caractère utilisable. on peut en ajouter dans les 20 premiers et un peu a la fin
{
  {
    0x00, 0x00, 0x00, 0x00, 0x00  } // 20  
  ,{
    0x00, 0x00, 0x5f, 0x00, 0x00  } // 21 !
  ,{
    0x00, 0x07, 0x00, 0x07, 0x00  } // 22 "
  ,{
    0x14, 0x7f, 0x14, 0x7f, 0x14  } // 23 #
  ,{
    0x24, 0x2a, 0x7f, 0x2a, 0x12  } // 24 $
  ,{
    0x23, 0x13, 0x08, 0x64, 0x62  } // 25 %
  ,{
    0x36, 0x49, 0x55, 0x22, 0x50  } // 26 &
  ,{
    0x00, 0x06, 0x09, 0x09, 0x06  } // 27 '
  ,{
    0x00, 0x1c, 0x22, 0x41, 0x00  } // 28 (
  ,{
    0x00, 0x41, 0x22, 0x1c, 0x00  } // 29 )
  ,{
    0x14, 0x08, 0x3e, 0x08, 0x14  } // 2a *
  ,{
    0x08, 0x08, 0x3e, 0x08, 0x08  } // 2b +
  ,{
    0x00, 0x50, 0x30, 0x00, 0x00  } // 2c ,
  ,{
    0x08, 0x08, 0x08, 0x08, 0x08  } // 2d -
  ,{
    0x00, 0x60, 0x60, 0x00, 0x00  } // 2e .
  ,{
    0x20, 0x10, 0x08, 0x04, 0x02  } // 2f /
  ,{
    0x3e, 0x51, 0x49, 0x45, 0x3e  } // 30 0
  ,{
    0x00, 0x42, 0x7f, 0x40, 0x00  } // 31 1
  ,{
    0x42, 0x61, 0x51, 0x49, 0x46  } // 32 2
  ,{
    0x21, 0x41, 0x45, 0x4b, 0x31  } // 33 3
  ,{
    0x18, 0x14, 0x12, 0x7f, 0x10  } // 34 4
  ,{
    0x27, 0x45, 0x45, 0x45, 0x39  } // 35 5
  ,{
    0x3c, 0x4a, 0x49, 0x49, 0x30  } // 36 6
  ,{
    0x01, 0x71, 0x09, 0x05, 0x03  } // 37 7
  ,{
    0x36, 0x49, 0x49, 0x49, 0x36  } // 38 8
  ,{
    0x06, 0x49, 0x49, 0x29, 0x1e  } // 39 9
  ,{
    0x00, 0x36, 0x36, 0x00, 0x00  } // 3a :
  ,{
    0x00, 0x56, 0x36, 0x00, 0x00  } // 3b ;
  ,{
    0x08, 0x14, 0x22, 0x41, 0x00  } // 3c <
  ,{
    0x14, 0x14, 0x14, 0x14, 0x14  } // 3d =
  ,{
    0x00, 0x41, 0x22, 0x14, 0x08  } // 3e >
  ,{
    0x02, 0x01, 0x51, 0x09, 0x06  } // 3f ?
  ,{
    0x32, 0x49, 0x79, 0x41, 0x3e  } // 40 @
  ,{
    0x7e, 0x11, 0x11, 0x11, 0x7e  } // 41 A
  ,{
    0x7f, 0x49, 0x49, 0x49, 0x36  } // 42 B
  ,{
    0x3e, 0x41, 0x41, 0x41, 0x22  } // 43 C
  ,{
    0x7f, 0x41, 0x41, 0x22, 0x1c  } // 44 D
  ,{
    0x7f, 0x49, 0x49, 0x49, 0x41  } // 45 E
  ,{
    0x7f, 0x09, 0x09, 0x09, 0x01  } // 46 F
  ,{
    0x3e, 0x41, 0x49, 0x49, 0x7a  } // 47 G
  ,{
    0x7f, 0x08, 0x08, 0x08, 0x7f  } // 48 H
  ,{
    0x00, 0x41, 0x7f, 0x41, 0x00  } // 49 I
  ,{
    0x20, 0x40, 0x41, 0x3f, 0x01  } // 4a J
  ,{
    0x7f, 0x08, 0x14, 0x22, 0x41  } // 4b K
  ,{
    0x7f, 0x40, 0x40, 0x40, 0x40  } // 4c L
  ,{
    0x7f, 0x02, 0x0c, 0x02, 0x7f  } // 4d M
  ,{
    0x7f, 0x04, 0x08, 0x10, 0x7f  } // 4e N
  ,{
    0x3e, 0x41, 0x41, 0x41, 0x3e  } // 4f O
  ,{
    0x7f, 0x09, 0x09, 0x09, 0x06  } // 50 P
  ,{
    0x3e, 0x41, 0x51, 0x21, 0x5e  } // 51 Q
  ,{
    0x7f, 0x09, 0x19, 0x29, 0x46  } // 52 R
  ,{
    0x46, 0x49, 0x49, 0x49, 0x31  } // 53 S
  ,{
    0x01, 0x01, 0x7f, 0x01, 0x01  } // 54 T
  ,{
    0x3f, 0x40, 0x40, 0x40, 0x3f  } // 55 U
  ,{
    0x1f, 0x20, 0x40, 0x20, 0x1f  } // 56 V
  ,{
    0x3f, 0x40, 0x38, 0x40, 0x3f  } // 57 W
  ,{
    0x63, 0x14, 0x08, 0x14, 0x63  } // 58 X
  ,{
    0x07, 0x08, 0x70, 0x08, 0x07  } // 59 Y
  ,{
    0x61, 0x51, 0x49, 0x45, 0x43  } // 5a Z
  ,{
    0x00, 0x7f, 0x41, 0x41, 0x00  } // 5b [
  ,{
    0x02, 0x04, 0x08, 0x10, 0x20  } // 5c ¥
  ,{
    0x00, 0x41, 0x41, 0x7f, 0x00  } // 5d ]
  ,{
    0x04, 0x02, 0x01, 0x02, 0x04  } // 5e ^
  ,{
    0x40, 0x40, 0x40, 0x40, 0x40  } // 5f _
  ,{
    0x00, 0x01, 0x02, 0x04, 0x00  } // 60 `
  ,{
    0x20, 0x54, 0x54, 0x54, 0x78  } // 61 a
  ,{
    0x7f, 0x48, 0x44, 0x44, 0x38  } // 62 b
  ,{
    0x38, 0x44, 0x44, 0x44, 0x20  } // 63 c
  ,{
    0x38, 0x44, 0x44, 0x48, 0x7f  } // 64 d
  ,{
    0x38, 0x54, 0x54, 0x54, 0x18  } // 65 e
  ,{
    0x08, 0x7e, 0x09, 0x01, 0x02  } // 66 f
  ,{
    0x0c, 0x52, 0x52, 0x52, 0x3e  } // 67 g
  ,{
    0x7f, 0x08, 0x04, 0x04, 0x78  } // 68 h
  ,{
    0x00, 0x44, 0x7d, 0x40, 0x00  } // 69 i
  ,{
    0x20, 0x40, 0x44, 0x3d, 0x00  } // 6a j 
  ,{
    0x7f, 0x10, 0x28, 0x44, 0x00  } // 6b k
  ,{
    0x00, 0x41, 0x7f, 0x40, 0x00  } // 6c l
  ,{
    0x7c, 0x04, 0x18, 0x04, 0x78  } // 6d m
  ,{
    0x7c, 0x08, 0x04, 0x04, 0x78  } // 6e n
  ,{
    0x38, 0x44, 0x44, 0x44, 0x38  } // 6f o
  ,{
    0x7c, 0x14, 0x14, 0x14, 0x08  } // 70 p
  ,{
    0x08, 0x14, 0x14, 0x18, 0x7c  } // 71 q
  ,{
    0x7c, 0x08, 0x04, 0x04, 0x08  } // 72 r
  ,{
    0x48, 0x54, 0x54, 0x54, 0x20  } // 73 s
  ,{
    0x04, 0x3f, 0x44, 0x40, 0x20  } // 74 t
  ,{
    0x3c, 0x40, 0x40, 0x20, 0x7c  } // 75 u
  ,{
    0x1c, 0x20, 0x40, 0x20, 0x1c  } // 76 v
  ,{
    0x3c, 0x40, 0x30, 0x40, 0x3c  } // 77 w
  ,{
    0x44, 0x28, 0x10, 0x28, 0x44  } // 78 x
  ,{
    0x0c, 0x50, 0x50, 0x50, 0x3c  } // 79 y
  ,{
    0x44, 0x64, 0x54, 0x4c, 0x44  } // 7a z
  ,{
    0x00, 0x08, 0x36, 0x41, 0x00  } // 7b {
  ,{
    0x00, 0x00, 0x7f, 0x00, 0x00  } // 7c |
  ,{
    0x00, 0x41, 0x36, 0x08, 0x00  } // 7d }
  ,{
    0x10, 0x08, 0x08, 0x10, 0x08  } // 7e ?
  ,{
    0x00, 0x06, 0x09, 0x09, 0x06  } // 7f °
  ,{
    0x60, 0x78, 0x3E, 0x78, 0x60  } // 80 fleche vers le haut
  ,{
    0x06, 0x1E, 0x7C, 0x1E, 0x06  } // 81 fleche vers le bas
};

void GlcdASCII(int Nbr, unsigned char Type)
{
  byte ascii;

  for (int index = 0; index < 5; index++)
  {
    ascii= pgm_read_byte_near(&ASCII[Nbr- Start_ASCII][index]);

    switch(Type)
    {

    case 1: //mode 1 normal
      GlcdWrite(LCD_D, ascii);
      break;
    case 2 : //mode 2 normal Large
      GlcdWrite(LCD_D,ascii );
      GlcdWrite(LCD_D,ascii );
      break;   
    case 3: //mode 3 inverse 
      GlcdWrite(LCD_D,0xFF ^ ascii );
      break;
    case 4 : //mode 4 inverse Large
      GlcdWrite(LCD_D,0xFF ^ ascii );
      GlcdWrite(LCD_D,0xFF ^ ascii );
      break;   
    }

  }
  switch(Type)
  {
  case 1://mode 1 normal
    GlcdWrite(LCD_D, 0x00);
    break;
  case 2://mode 2 normal Large
    GlcdWrite(LCD_D, 0x00);
    break;
  case 3://mode 1 normal
    GlcdWrite(LCD_D, 0xFF);
    break;
  case 4://mode 2 normal Large
    GlcdWrite(LCD_D, 0xFF);
    break;
  }
}
void GlcdCharacter(char character, unsigned char Type)
{
  byte ascii;

  for (int index = 0; index < 5; index++)
  {

    ascii= pgm_read_byte_near(&ASCII[character- Start_ASCII][index]);

    switch(Type)
    {

    case 1: //mode 1 normal
      GlcdWrite(LCD_D,ascii );
      break;
    case 2 : //mode 2 normal Large
      GlcdWrite(LCD_D,ascii );
      GlcdWrite(LCD_D,ascii );
      break;   
    case 3: //mode 3 inverse 
      GlcdWrite(LCD_D,0xFF ^ ascii );
      break;
    case 4 : //mode 4 inverse Large
      GlcdWrite(LCD_D,0xFF ^ ascii );
      GlcdWrite(LCD_D,0xFF ^ ascii );
      break;   
    }

  }
  switch(Type)
  {
  case 1://mode 1 normal
    GlcdWrite(LCD_D, 0x00);
    break;
  case 2://mode 2 normal Large
    GlcdWrite(LCD_D, 0x00);
    break;
  case 3://mode 3 normal inverse
    GlcdWrite(LCD_D, 0xFF);
    break;
  case 4://mode 4 Large inverse
    GlcdWrite(LCD_D, 0xFF);
    break;
  }
}

void GlcdClear(void)
{
  for (int index = 0; index < LCD_X * (LCD_Y/7) ; index++)
  {
    GlcdWrite(LCD_D, 0x00);
  }
}

void GlcdInitialise(void)
{
  pinMode(PIN_SCE,   OUTPUT);
  pinMode(PIN_RESET, OUTPUT);
  pinMode(PIN_DC,    OUTPUT);
  pinMode(PIN_SDIN,  OUTPUT);
  pinMode(PIN_SCLK,  OUTPUT);

  digitalWrite(PIN_RESET, LOW);
  // delay(1);
  digitalWrite(PIN_RESET, HIGH);

  GlcdWrite( LCD_CMD, 0x21 );  // LCD Extended Commands.
  GlcdWrite( LCD_CMD, CONTRAST );  // Set LCD Vop (Contrast).
  GlcdWrite( LCD_CMD, 0x04 );  // Set Temp coefficent. //0x04
  GlcdWrite( LCD_CMD, 0x14 );  // LCD bias mode 1:48. //0x13
  GlcdWrite( LCD_CMD, 0x0C );  // LCD in normal mode. 0x0d for inverse
  GlcdWrite(LCD_C, 0x20);
  GlcdWrite(LCD_C, 0x0C);
}

void GlcdString(char *characters, unsigned char Type)
{

  while (*characters)
  {
    GlcdCharacter(*characters++, Type);
  }
}

void GlcdLenString(char *characters, unsigned char Type, byte Len)
{
  byte j=0;
  
  while (*characters && Len > j)
  {
    GlcdCharacter(*characters++, Type);
    j++;
  }
}

void GlcdPut(byte data)
{
  GlcdWrite(LCD_D,data);
}

/*void GlcdWrite(byte dc, byte data)
{
  digitalWrite(PIN_DC, dc);
  digitalWrite(PIN_SCE, LOW);
  shiftOut(PIN_SDIN, PIN_SCLK, MSBFIRST, data);
  digitalWrite(PIN_SCE, HIGH);
}*/

void GlcdWrite(byte dc, byte data) //version rapide mais sans utiliser le spi hard.
{
  digitalWrite(PIN_DC, dc);
  digitalWrite(PIN_SCE, LOW);
 
  {
    //cette fonction est la meme chose que le shiftout mais qui prend uniquement 45us contre 250us...
    //--- data a 0
    bitClear(PORTD,6);

    //Envoi des 8byte en mode MSBFIRST
    for (int i=7; i>=0; i--)  {
      bitClear(PORTD,5);
      //data a 1 ou 0
      if ( bitRead(data,i) == 1) {
        bitSet(PORTD,6);
      }
      else {      
        bitClear(PORTD,6);
      }
      //clock a 1  
      bitSet(PORTD,5);
      //data a 0
      bitClear(PORTD,6);
    }
    //clock a 0
    bitClear(PORTD,5); //et on recommence
  }
  digitalWrite(PIN_SCE, HIGH);
}

void GlcdgotoXY(int x, int y)
{
  GlcdWrite( 0, 0x80 | x);  // Column.
  GlcdWrite( 0, 0x40 | y);  // Row.  

}
void GlcdCurseur(int x, int y)
{
  GlcdWrite( 0, 0x80 | x*5);  // Column.
  GlcdWrite( 0, 0x40 | y);  // Row.  
}

void GlcdsetPixel( unsigned char x, unsigned char y ) 
{//500us par appel
  GlcdgotoXY(x,y/8);
  GlcdWrite(LCD_D, 0x01<<(y%8));
}

void GlcdBitmap( unsigned char x, unsigned char y,unsigned char Sizex, unsigned char Sizey,const unsigned char *data) // x et y corresponde a la taille du bitmap on le positionne avec le Glcdgotoxy
{
  unsigned int Largeur, Hauteur, calcul1, calcul2;
  unsigned char xx,yy;
  unsigned int xy;

  Largeur = Sizex +1;
  Hauteur = Sizey/8;
  if ((Hauteur*8) < Sizey){
    Hauteur++;
  }

  xy =0; 
  GlcdgotoXY(x,y); //mise en postion de l'ensemble

  for (yy = 1; yy < (Hauteur+1);yy++)
  {
    for (xx = 0; xx < (Largeur-1); xx++)
    { 
      GlcdWrite(LCD_D,data[xy] );
      xy++;
    }
    GlcdgotoXY(x,(y)+yy);
  }


}

void GlcdVertiClean (char x, char Posy1, char Posy2)
{//1,5ms par appel, c'est trop!!
  char Taille, y1, y2; //y1 doit toujours être le plus petit si pas le cas alors on inverse
  if(Posy2>Posy1){
    y1=Posy1;
    y2=Posy2;
  }
  else{
    y2=Posy1;
    y1=Posy2;
  }
  Taille = (y2/8-y1/8); 

  for(char i=0; i<Taille;i++)
  {
    GlcdgotoXY(x,(y1/8)+i); //je positione le curseur pour effacer
    GlcdPut(0x00);
  }
}

void GlcdVertiLine(char x, char Posy1, char Posy2)
{//2,5ms trop pour une pauvre ligne
  char Taille, car1,car2,y1,y2;
  if(Posy2>Posy1){
    y1=Posy1;
    y2=Posy2;
  }
  else{
    y2=Posy1;
    y1=Posy2;
  } //on verifie qui est le plus grand pour réaliser le tracer

  Taille = (y2/8-y1/8);
  if(Taille!=0)
  {
    GlcdgotoXY(x,(y1/8));
    GlcdPut(0xFF << (y1%8));
    if(y2-y1>8)
    {
      for(char i=1; i<Taille;i++)
      {
        GlcdgotoXY(x,(y1/8)+i); 
        GlcdPut(0xFF);
      }
    }
    GlcdgotoXY(x,(y2/8));
    GlcdPut(0xFF >>(8-y2%8));
  }
  else
  {
    GlcdgotoXY(x,(y1/8));
    car1=0xFF<<(y1%8);
    car2=0xFF >>(8-y2%8);
    GlcdPut( car1 & car2 );
  }
}

void Grille(char h, char y) //affichage de la grille h est la hauteur de l'axe x en ligne et y est la position en hauteur del 'axe y
{
  // dessin de la partie horizontal
  for( char i = 0; i< LCD_X;i++)
  {
    GlcdgotoXY(i,y);
    if((i%10-2) == 0)
    {
      GlcdPut(0x07);
    } //Grille par pas de 10
    else
    {
      GlcdPut(0x01);
    }
  }
  for(char j=0; j<h+1;j++)
  {
    GlcdgotoXY(2,y-j);
    GlcdPut(0xFF);
    if((y*8-j*10) > (y-h)*8)
    {
      GlcdsetPixel(1,(y*8-j*10));
    }
  }
}  
//  Gestion Scroll Horizontal et vertical pour les effet de texte ou de visu.


void ScrollH (unsigned char Posy,unsigned char Sizex,const unsigned char *data, char Speed)
{
  //Scroll Horizontal d'un Texte. Rien de compliqué. On décalle apres chaque affichage la position du X.
  //Cela nécéssite de connaitre le nombre de caractère ou  pour un Bitmap le nombre de colonne
  unsigned char xx;
  int i, Size;
  char Start,End; //pour encadrement du bitmap
  char Buffer[LCD_X+Sizex+LCD_X]; //Création d'un buffer comprenant la taille du bitmap et de l'écran

  Size=LCD_X+Sizex+LCD_X; //Longeur du buffer

  //j'initalise mon buffer a 0 partout
  for(i=0; i<Size;i++){
    Buffer[i]=0x00;
  } 
  //Je copie le bitmap au millieu du buffer
  for(i=0; i<Sizex;i++){
    Buffer[i+LCD_X]=data[i];
  }


  //Scroll avec apparition et disparition en aller retour
  i=0;
  while(i<Size-LCD_X){
    i=constrain(i,0,Size-LCD_X);//on restreint la longeur de l'affichage
    Serial.println(Posy);
    GlcdgotoXY(0,Posy); //mise en postion de l'ensemble sur la ligne choisi
    for (xx = 0; xx < LCD_X+1; xx++){
      GlcdWrite(LCD_D,Buffer[xx+i]);
    }//on écrit le bitmap du buffer uniquement sur la zone correspondant a la largeur d'un écran.
    i++; // 
    delay(Speed); // temp minmum pour le voir sans effet bizarre sur l'écran.
  }  
  while(i>0){
    i=constrain(i,0,Size-LCD_X);//on restreint la longeur de l'affichage
    GlcdgotoXY(0,Posy); //mise en postion de l'ensemble sur la ligne choisi
    for (xx = 0; xx < LCD_X+1; xx++){
      GlcdWrite(LCD_D,Buffer[xx+i]);
    }//on écrit le bitmap du buffer uniquement sur la zone correspondant a la largeur d'un écran.
    i--; // 
    delay(Speed); // temp minmum pour le voir sans effet bizarre sur l'écran.
  }
  i=0;         



}

void ScrollV (unsigned char Posx,unsigned char Posy,unsigned char Sizex,const unsigned char *data,const unsigned char *Chenille, char Speed)
{
  char Jx,Jy;
  int cycle = 0;//Sizex * 10; //nombre de rotation minimum egal a la longeur du bitmap
  int Pos,xx; //position dans la chenille 
  char Buffer[Sizex]; // buffer de la positions V de chaque ligne

  for(int i=0; i<Sizex;i++){
    Buffer[i]=0x00;
  } //initialisation du Buffer

  while(1)
  {

    for(xx=0;xx< Sizex+1;xx++)
    {
      GlcdgotoXY(Posx+xx,Posy);
      GlcdPut(data[xx]<<Buffer[xx]);   
      GlcdgotoXY(Posx+xx,Posy+1); //ligne du dessous    
      GlcdPut(data[xx]>>(7-Buffer[xx]));
    }
    delay(Speed);
    //écriture du bitmap
    for(xx=1;xx<Sizex+1;xx++){
      Buffer[Sizex-xx]=Buffer[Sizex-xx-1];
    } //décallage vers la droite du buffer d'affichage
    Buffer[0]=Chenille[cycle];
    if(cycle==30){
      cycle=0;
    }
    else{
      cycle++;
    }
  }  


}

