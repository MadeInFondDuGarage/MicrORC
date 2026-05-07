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

#define GLCD_CONTRAST 0xBF	//plus la valeur est grande plus le contraste est important idélement entre B0 et B9

#define LCD_C     LOW
#define LCD_D     HIGH

#define LCD_X     84 // en largeur l'écran peut afficher 16 caractères de 5 de large
#define LCD_Y     48 // en hauteur l'écran peut afficher 8 lignes en réaliter j'ai 65 pixel de haut la dernière ligne peut être afficher en utilisant un GlcdWrit(data, 0x01)
#define LCD_CMD   0
#define Start_ASCII 0x20

#define GLCD_STR_BUFFER_SIZE	20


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
    0x3e, 0x51, 0x41, 0x45, 0x3e  } // 30 0 ->>passage a 41(49) pour la petite taille de caractère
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
    0x00, 0x08, 0x14, 0x22, 0x00  } // 3c <
  ,{
    0x14, 0x14, 0x14, 0x14, 0x14  } // 3d =
  ,{
    0x00, 0x22, 0x14, 0x08, 0x00  } // 3e >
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
  ,{
	0x00, 0x3C, 0x3C, 0xFF, 0x81  }	// 82 Batterie entete
  ,{
	0x00, 0x81, 0x81, 0xFF, 0x00  } // 83 batterie fin
};


byte GlcdGetASCII(int character,int index)
{
	return pgm_read_byte_near(&ASCII[character- Start_ASCII][index]);
}

byte GlcdGetASCII(char character,int index)
{
	return pgm_read_byte_near(&ASCII[character- Start_ASCII][index]);
}

void GlcdASCII(int character, unsigned char Type)
{
byte ascii;

	if(Type==GLCD_NORMAL || Type==GLCD_INVERSE) //Normal ou inverse
	{	
		if(Type==GLCD_INVERSE){Type=0xFF;}else{Type=0x00;}
		for (int index = 0; index < 5; index++)
		{
			ascii= GlcdGetASCII(character,index);
			GlcdWrite(LCD_D,Type ^ ascii );
		}
		GlcdWrite(LCD_D, Type);
	}
	else
	{
		if(Type==GLCD_GRAS || Type==GLCD_INVERSE_GRAS) //Normal gras
		{
			if(Type==GLCD_INVERSE_GRAS){Type=0xFF;}else{Type=0x00;}
			ascii= GlcdGetASCII(character,0);
			GlcdWrite(LCD_D,Type ^ ascii );
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,1);
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,2);
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,3);
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,4);
			GlcdWrite(LCD_D,Type ^ ascii );
			GlcdWrite(LCD_D,Type ^ ascii );
			GlcdWrite(LCD_D, Type);

		}
	}	
}
 
void GlcdCharacter(char character, unsigned char Type,byte size)
{
 
byte ascii;

if(size==GLCD_P_NORMAL)
{
	if(Type==GLCD_NORMAL || Type==GLCD_INVERSE) //Normal ou inverse
	{	if(Type==GLCD_INVERSE){Type=0xFF;}else{Type=0x00;}
		for (int index = 0; index < 5; index++)
			{
				ascii= GlcdGetASCII(character,index);
				GlcdWrite(LCD_D,Type ^ ascii );
			}
		GlcdWrite(LCD_D, Type);
	}
	else
	{
		if(Type==GLCD_GRAS || Type==GLCD_INVERSE_GRAS) //Normal gras
			{
			if(Type==GLCD_INVERSE_GRAS){Type=0xFF;}else{Type=0x00;}
			ascii= GlcdGetASCII(character,0);
			GlcdWrite(LCD_D,Type ^ ascii );
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,1);
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,2);
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,3);
			GlcdWrite(LCD_D,Type ^ ascii );
			ascii= GlcdGetASCII(character,4);
			GlcdWrite(LCD_D,Type ^ ascii );
			GlcdWrite(LCD_D,Type ^ ascii );
			GlcdWrite(LCD_D, Type);

			}
		}	
	}
	else
	{
		if(Type==GLCD_NORMAL || Type==GLCD_INVERSE) //Normal gras
		{
			if(Type==GLCD_INVERSE){Type=0xFF;}else{Type=0x00;}
		    ascii= GlcdGetASCII(character,0)|GlcdGetASCII(character,1);
		    GlcdWrite(LCD_D, Type ^ ascii);
		    ascii= GlcdGetASCII(character,2);
		    GlcdWrite(LCD_D, Type ^ ascii);
		    ascii= GlcdGetASCII(character,3)|GlcdGetASCII(character,4);
		    GlcdWrite(LCD_D, Type ^ ascii);
			GlcdWrite(LCD_D, Type);
		}
		if(Type==GLCD_GRAS || Type==GLCD_INVERSE_GRAS) //Normal gras
		{
			if(Type==4){Type=0xFF;}else{Type=0x00;}
			ascii= GlcdGetASCII(character,0)|GlcdGetASCII(character,1);
			GlcdWrite(LCD_D, Type ^ ascii);
			GlcdWrite(LCD_D, Type ^ ascii);
			ascii= GlcdGetASCII(character,2);
			GlcdWrite(LCD_D, Type ^ ascii);
			ascii= GlcdGetASCII(character,3)|GlcdGetASCII(character,4);
			GlcdWrite(LCD_D, Type ^ ascii);
			GlcdWrite(LCD_D, Type ^ ascii);
			GlcdWrite(LCD_D, Type);
		}   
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
  
  digitalWrite(PIN_RESET, HIGH);

  GlcdWrite( LCD_CMD, 0x21 );  // LCD Extended Commands.
  GlcdWrite( LCD_CMD, GLCD_CONTRAST );  // Set LCD Vop (Contrast).
  GlcdWrite( LCD_CMD, 0x04 );  // Set Temp coefficent. //0x04
  GlcdWrite( LCD_CMD, 0x14 );  // LCD bias mode 1:48. //0x13
  GlcdWrite( LCD_CMD, 0x0C );  // LCD in normal mode. 0x0d for inverse
  GlcdWrite(LCD_C, 0x20);
  GlcdWrite(LCD_C, 0x0C);
}

void GlcdString(char *characters, unsigned char Type,byte size)
{

  while (*characters)
  {
    GlcdCharacter(*characters++, Type,size);
  }
}

void GlcdString(char *characters, unsigned char Type)
{

	while (*characters)
	{
		GlcdCharacter(*characters++, Type,GLCD_P_COMPACT);
	}
}

void GlcdLenString(char *characters, unsigned char Type, byte Len,byte size)
{
	byte j=0;
  
	while (*characters && Len > j)
		{
		GlcdCharacter(*characters++, Type,size);
		j++;
		}
}

void GlcdLenString(char *characters, unsigned char Type, byte Len)
{
	byte j=0;
	
	while (*characters && Len > j)
	{
		GlcdCharacter(*characters++, Type,GLCD_P_COMPACT);
		j++;
	}
}

void GlcdString_P(const char *characters, unsigned char Type, byte size)
{
	char buffer[GLCD_STR_BUFFER_SIZE];
	strcpy_P(buffer, characters);
	GlcdString(buffer,Type,size);

}

void GlcdString_P(const char *characters, unsigned char Type)
{
	char buffer[GLCD_STR_BUFFER_SIZE];
	strcpy_P(buffer, characters);
	GlcdString(buffer,Type);

}

void GlcdLenString_P(const char *characters, unsigned char Type,byte Len, byte size)
{
	char buffer[GLCD_STR_BUFFER_SIZE];
	strcpy_P(buffer, characters);
	GlcdLenString(buffer,Type,Len,size);

}

void GlcdLenString_P(const char *characters, unsigned char Type,byte Len)
{
	char buffer[GLCD_STR_BUFFER_SIZE];
	strcpy_P(buffer, characters);
	GlcdLenString(buffer,Type,Len);

}

void GlcdPut(byte data)
{
	GlcdWrite(LCD_D,data);
}

void GlcdWrite(byte dc, byte data) 
{
#ifdef MODE_SPEED_ON //mode speed desactiver on passe par le shifout

	digitalWrite(PIN_DC, dc);
	digitalWrite(PIN_SCE, LOW);
	//cette fonction est la meme chose que le shiftout mais qui prend uniquement 45us contre 250us...
	//-- data a 0
	bitClear(PORT_SDIN,PIN_PORT_SDIN);
	//Envoi des 8byte en mode MSBFIRST
	for (int i=7; i>=0; i--)  {
		bitClear(PORT_SCLK,PIN_PORT_SCLK);
		//data a 1 ou 0
		if ( bitRead(data,i) == 1) {
			bitSet(PORT_SDIN,PIN_PORT_SDIN);
		}
		else {
			bitClear(PORT_SDIN,PIN_PORT_SDIN);
		}
		//clock a 1
		bitSet(PORT_SCLK,PIN_PORT_SCLK);
		//data a 0
		bitClear(PORT_SDIN,PIN_PORT_SDIN);
	}
	//clock a 0
	bitClear(PORT_SCLK,PIN_PORT_SCLK); //et on recommence
	digitalWrite(PIN_SCE, HIGH);
	
#else //sinon par l'autre méthode

	digitalWrite(PIN_DC, dc);
	digitalWrite(PIN_SCE, LOW);
	shiftOut(PIN_SDIN, PIN_SCLK, MSBFIRST, data);
	digitalWrite(PIN_SCE, HIGH);
	
#endif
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
{
  GlcdgotoXY(x,y/8);
  GlcdWrite(LCD_D, 0x01<<(y%8));
}

void GlcdVertiClean (char x, char Posy1, char Posy2)
{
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
{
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

