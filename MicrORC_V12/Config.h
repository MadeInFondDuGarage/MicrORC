//configuration file.
//------------------------------------------------------------------------------------------------------------------------

//Version number
#define MAJOR_NUM	1
#define MINOR_NUM	2
#define DEBUG_NUM	1

//------------------------------------------------------------------------------------------------------------------------
/*Protocole choice*/
#ifndef DEBUG_ON //desactiver pour le debug. j'utilise la sortie tx pour le serial
#define PPM_OUT	//Comment the one you dont want
#define PPM_DIRECT //Sens du PPM,DIRECT ou INVERSE #define PPM_INVERSE pour reverse the signal
//#define DSM2_OUT //Comment the one you dont want
#endif

//------------------------------------------------------------------------------------------------------------------------
/*Welcome page time*/
#define WELCOME_TIME  1000 //1000ms is 1 seconde

/*Language definitions*/
//#define FRANCAIS
#define ENGLISH
//#define ITALIANO

/*BP or Rotary and debounce*/
#define ROT_ENCODER_OFF	           //Define pour le rotarie encoder  if(Buttons or not Rot_encoder){define ROT_ENCODER_OFF}else{define ROT_ENCODER_ON}
#define BP_DEBOUNCE		10 // Value for debounce. Lower for more speed, upper for slow. Good value 8 for rotary, 10 or 12 for BP
#define R_BELC_DEB_TRIMS	8  //Value for debounce trims. good value 8 if DSM2 4~6 if PPM

/*Vbat setting*/
/* R1			100	//10kOhms
/* R2			32	//3.2kOhms //La gestion de la batterie ce trouve en MiniVbat(); you can use 3.3 or 3kohms */		
#define COEF			67  //Coef nned some adjustement if you do not have the good value on screen. check the correct value, and mod this value
#define MAX_VSEUIL		80  //Means 8.0v. Max value for low batterie warning.
#define MIN_VSEUIL		35  //Means 3.5v Min value for low batterie warning.
#define DEFAULT_VSEUIL	72	//Means 7.2v Default value on first boot.

#define NBR_ANA		        6  //nombre de voies ana en entré de l'arduino +1 pour le zéro mettre 6 si les 2 auxiliaire sont utilisé
