/*
**Zone de texte MAXIMUM 15 CARATERES {IF LEN(STRING) > 15 -> BUG}
*/

PROGMEM const char T_FOMENAL[]="Made by F.Omenal";
PROGMEM const char T_VERSION[]="V1.1 26.04.2014";
#ifdef DSM2_OUT
PROGMEM const char T_PROTOCOLE[]="DSM2";
#endif
#ifdef PPM_OUT
PROGMEM const char T_PROTOCOLE[]="PPM";
#endif
#ifdef DEBUG_ON
PROGMEM const char T_PROTOCOLE[]="DEBUG";
#endif

PROGMEM const char T_SPEKTRUM[]="Sepktrum";
PROGMEM const char T_DELTA[]="Delta";
PROGMEM const char T_VTAIL[]="V-Tail";
PROGMEM const char T_AIL2DER[]="Ail2Der";
PROGMEM const char T_GAZ2PRO[]="Gaz2Pro";

PROGMEM const char	T_SUPERIEUR[]=">";
PROGMEM const char	T_INFERIEUR[]="<";

#ifdef ITALIANO //Italiano translation by Ivan2280 on RCGROUPS (thanck to you)
//------------------------------------------------------------------------------------------------------------------------
//Texte en Ram pour les noms des ELC (plus rapide et simple)
PROGMEM const char	T_AILERONS[]="Alettoni";
PROGMEM const char	T_PROFONDEUR[]=	"Elevatore";
PROGMEM const char	T_DERIVE[]="Timone";
PROGMEM const char	T_GAZ[]="Gas";
PROGMEM const char	T_AUX1[]="Aux1";
PROGMEM const char	T_AUX2[]="Aux2";

PROGMEM const char	T_PLUS[]="+";
PROGMEM const char	T_MOINS[]="-";
PROGMEM const char	T_MULTI[]="*";
PROGMEM const char	T_DIVIS[]="/";
PROGMEM const char	T_PLUS_UP[]="+ >0";
PROGMEM const char	T_PLUS_DOWN[]="+ <0";
PROGMEM const char	T_MOINS_UP[]="- >0";
PROGMEM const char	T_MOINS_DOWN[]="- <0";
PROGMEM const char	T_PC[]="%";
PROGMEM const char	T_VIDE[]=" ";
PROGMEM const char	T_SECONDE[]="Secondi";
PROGMEM const char	T_VALEUR[]="Valore";
PROGMEM const char	T_ALERT[]="Avviso";

//--Texte en Fla	sh pour les partie Menu directement dans la d?claration de la structure
//1-Text du Menu principal	->PROGMEM
PROGMEM const char	T_RETOUR[]="Indietro";
PROGMEM const char	T_MENU[]="Menu";
PROGMEM const char	T_MODEL[]="Modello";
PROGMEM const char	T_SELECT[]="Seleziona";
PROGMEM const char	T_RADIO[]="Radio";

//1-1-Text pour la partie model	->PROGMEM
PROGMEM const char	T_NOM[]="Nome Modello";
PROGMEM const char	T_EXTX[]="Ex->TX";
PROGMEM const char	T_MX[]="Miscelazioni";
PROGMEM const char	T_VXRX[]="Vx->RX";
PROGMEM const char	T_TIMER[]="Tempo";

//1-1-3-Text du menu mixage	->PROGMEM
PROGMEM const char	T_MIX[]="Mix";
PROGMEM const char	T_MX1[]="Mx1";
PROGMEM const char	T_MX2[]="Mx2";
PROGMEM const char	T_MX3[]="Mx3";
PROGMEM const char	T_MX4[]="Mx4";
PROGMEM const char	T_MX5[]="Mx5";
PROGMEM const char	T_MX6[]="Mx6";

//1-1-4-Text du menu mixage	->PROGMEM
PROGMEM const char	T_VX1[]="Vx1";
PROGMEM const char	T_VX2[]="Vx2";
PROGMEM const char	T_VX3[]="Vx3";
PROGMEM const char	T_VX4[]="Vx4";
PROGMEM const char	T_VX5[]="Vx5";
PROGMEM const char	T_VX6[]="Vx6";

//2-Text du menu select	->PROGMEM
PROGMEM const char	T_OUVRIR[]="Aperto";
PROGMEM const char	T_CLONE[]="Clone";
PROGMEM const char	T_TEMPLATE[]="Modelli";
PROGMEM const char	T_RAZ[]="Chiuso";

//2-2-Texte du menu RAZ ->PROGMEM
PROGMEM const char	T_RAZ_1[]="Chiuso ?";
PROGMEM const char	T_RAZ_2[]="Chiuso!";

//3-Reglage de la radio ->PROGMEM
PROGMEM const char	T_ETALO[]="Calibrazione";
PROGMEM const char	T_ATTRIB[]="Assegnazione Ex";
PROGMEM const char	T_VISU_B[]="Visu Brute EX";
PROGMEM const char	T_TIMER_RC[]="Tempo";
PROGMEM const char	T_V_BAT[]="Batteria";
PROGMEM const char	T_NOM_PROPRIO[]="Nome proprio";
PROGMEM const char	T_CONTRAST[]="Contrasto";

//General->PROGMEM
PROGMEM	const char	T_BONJOUR[]="Benvenuto";
PROGMEM const char	T_SAVE[]="Salva";
PROGMEM	const char	T_POINT[]=",";
PROGMEM	const char	T_VOLT[]="Volt";
PROGMEM const char	T_MODIF[]="Modifica";
PROGMEM const char	T_BIND_1[]="Connetti";
PROGMEM const char	T_BIND_2[]="LP4 DSM2";
PROGMEM const char	T_OK[]="OK!";
PROGMEM	const char	T_CHARGE[]="Caricamento";
PROGMEM	const char	T_NUM[]="Num:";
PROGMEM const char	T_CPU[]="Tempo CPU";
PROGMEM const char	T_ABOUT[]="info";

//General informations pour les menus reglages ->SRAM
PROGMEM const char	T_SEUIL[]="Soglia";
PROGMEM const char	T_IN[]="In";
PROGMEM const char	T_MIN[]="Min:";
PROGMEM const char	T_REVERSE[]="Inverti";
PROGMEM const char	T_PT1[]="PT1";
PROGMEM const char	T_PT2[]="PT2";
PROGMEM const char	T_PT3[]="PT3";
PROGMEM const char	T_COURSE[]="Corsa";
PROGMEM const char	T_EXPO[]="Expo";
PROGMEM const char	T_IN1[]="In 1";
PROGMEM const char	T_PC1[]="Corsa 1";
PROGMEM const char	T_OPE[]="Oper";
PROGMEM const char	T_IN2[]="In 2";
PROGMEM const char	T_PC2[]="Corsa 2";
PROGMEM const char	T_TRIMS[]="Trims PT";
PROGMEM const char	T_CUT[]="Val cut";

//------------------------------------------------------------------------------------------------------------------------
#endif //End of italiano


#ifdef ENGLISH
//------------------------------------------------------------------------------------------------------------------------
//Texte en Ram pour les noms des ELC (plus rapide et simple)
PROGMEM const char	T_AILERONS[]="Ailerons";
PROGMEM const char	T_PROFONDEUR[]=	"Elevator";
PROGMEM const char	T_DERIVE[]="Rudder";
PROGMEM const char	T_GAZ[]="Throttle";
PROGMEM const char	T_AUX1[]="Aux1";
PROGMEM const char	T_AUX2[]="Aux2";

PROGMEM const char	T_PLUS[]="+";			
PROGMEM const char	T_MOINS[]="-";
PROGMEM const char	T_MULTI[]="*";
PROGMEM const char	T_DIVIS[]="/";
PROGMEM const char	T_PLUS_UP[]="+ >0";
PROGMEM const char	T_PLUS_DOWN[]="+ <0";
PROGMEM const char	T_MOINS_UP[]="- >0";
PROGMEM const char	T_MOINS_DOWN[]="- <0";
PROGMEM const char	T_PC[]="%";
PROGMEM const char	T_VIDE[]=" ";
PROGMEM const char	T_SECONDE[]="Secondes";
PROGMEM const char	T_VALEUR[]="Values";
PROGMEM const char	T_ALERT[]="Warning";

//--Texte en Fla	sh pour les partie Menu directement dans la d�claration de la structure
//1-Text du Menu principal	->PROGMEM
PROGMEM const char	T_RETOUR[]="Back";
PROGMEM const char	T_MENU[]="Menu";
PROGMEM const char	T_MODEL[]="Model";
PROGMEM const char	T_SELECT[]="Select";
PROGMEM const char	T_RADIO[]="Radio";

//1-1-Text pour la partie model	->PROGMEM
PROGMEM const char	T_NOM[]="Name model";
PROGMEM const char	T_EXTX[]="Ex->TX";
PROGMEM const char	T_MX[]="Mixage";
PROGMEM const char	T_VXRX[]="Vx->RX";
PROGMEM const char	T_TIMER[]="Chrono";

//1-1-3-Text du menu mixage	->PROGMEM
PROGMEM const char	T_MIX[]="Mix";
PROGMEM const char	T_MX1[]="Mx1";
PROGMEM const char	T_MX2[]="Mx2";
PROGMEM const char	T_MX3[]="Mx3";
PROGMEM const char	T_MX4[]="Mx4";
PROGMEM const char	T_MX5[]="Mx5";
PROGMEM const char	T_MX6[]="Mx6";

//1-1-4-Text du menu mixage	->PROGMEM
PROGMEM const char	T_VX1[]="Vx1";
PROGMEM const char	T_VX2[]="Vx2";
PROGMEM const char	T_VX3[]="Vx3";
PROGMEM const char	T_VX4[]="Vx4";
PROGMEM const char	T_VX5[]="Vx5";
PROGMEM const char	T_VX6[]="Vx6";

//2-Text du menu select	->PROGMEM
PROGMEM const char	T_OUVRIR[]="Open";
PROGMEM const char	T_CLONE[]="Clone";
PROGMEM const char	T_TEMPLATE[]="Templates";
PROGMEM const char	T_RAZ[]="Reset";

//2-2-Texte du menu RAZ ->PROGMEM
PROGMEM const char	T_RAZ_1[]="Reset?";
PROGMEM const char	T_RAZ_2[]="Reset!";

//3-Reglage de la radio ->PROGMEM
PROGMEM const char	T_ETALO[]="Calibration Ex";
PROGMEM const char	T_ATTRIB[]="Assignement Ex";
PROGMEM const char	T_VISU_B[]="Visu Brute EX";
PROGMEM const char	T_TIMER_RC[]="Timer";
PROGMEM const char	T_V_BAT[]="V Bat";
PROGMEM const char	T_NOM_PROPRIO[]="Name proprio";
PROGMEM const char	T_CONTRAST[]="Contrast";

//General->PROGMEM
PROGMEM	const char	T_BONJOUR[]="Welcome";
PROGMEM const char	T_SAVE[]="Save";
PROGMEM	const char	T_POINT[]=",";
PROGMEM	const char	T_VOLT[]="Volt";
PROGMEM const char	T_MODIF[]="Ent to change";
PROGMEM const char	T_BIND_1[]="Bind ongoing";
PROGMEM const char	T_BIND_2[]="LP4 DSM2";
PROGMEM const char	T_OK[]="OK!";
PROGMEM	const char	T_CHARGE[]="Loading";
PROGMEM	const char	T_NUM[]="Num:";
PROGMEM const char	T_CPU[]="Time CPU";
PROGMEM const char	T_ABOUT[]="About";

//General informations pour les menus reglages ->SRAM
PROGMEM const char	T_SEUIL[]="Threshold";
PROGMEM const char	T_IN[]="In";
PROGMEM const char	T_MIN[]="Min:";
PROGMEM const char	T_REVERSE[]="Reverse";
PROGMEM const char	T_PT1[]="PT1";
PROGMEM const char	T_PT2[]="PT2";
PROGMEM const char	T_PT3[]="PT3";
PROGMEM const char	T_COURSE[]="Travel";
PROGMEM const char	T_EXPO[]="Expo";
PROGMEM const char	T_IN1[]="In 1";
PROGMEM const char	T_PC1[]="Travel 1";
PROGMEM const char	T_OPE[]="Oper";
PROGMEM const char	T_IN2[]="In 2";
PROGMEM const char	T_PC2[]="Travel 2";
PROGMEM const char	T_TRIMS[]="Trims PT";
PROGMEM const char	T_CUT[]="Val cut";

//------------------------------------------------------------------------------------------------------------------------
#endif //End of English


#ifdef FRANCAIS
//------------------------------------------------------------------------------------------------------------------------
//Texte en Ram pour les noms des ELC (plus rapide et simple)
PROGMEM const char	T_AILERONS[]="Ailerons";
PROGMEM const char	T_PROFONDEUR[]=	"Profondeur";
PROGMEM const char	T_DERIVE[]="Derive";
PROGMEM const char	T_GAZ[]="Gaz";
PROGMEM const char	T_AUX1[]="Aux1";
PROGMEM const char	T_AUX2[]="Aux2";

PROGMEM const char	T_PLUS[]="+";
PROGMEM const char	T_MOINS[]="-";
PROGMEM const char	T_MULTI[]="*";
PROGMEM const char	T_DIVIS[]="/";
PROGMEM const char	T_PLUS_UP[]="+ >0";
PROGMEM const char	T_PLUS_DOWN[]="+ <0";
PROGMEM const char	T_MOINS_UP[]="- >0";
PROGMEM const char	T_MOINS_DOWN[]="- <0";
PROGMEM const char	T_PC[]="%";
PROGMEM const char	T_VIDE[]=" ";
PROGMEM const char	T_SECONDE[]="Secondes";
PROGMEM const char	T_VALEUR[]="Valeur";
PROGMEM const char	T_ALERT[]="Alert";

//--Texte en Flash pour les partie Menu directement dans la d�claration de la structure
//1-Text du Menu principal	->PROGMEM
PROGMEM const char	T_RETOUR[]="Retour";
PROGMEM const char	T_MENU[]="Menu";
PROGMEM const char	T_MODEL[]="Model";
PROGMEM const char	T_SELECT[]="Select";
PROGMEM const char	T_RADIO[]="Radio";

//1-1-Text pour la partie model	->PROGMEM
PROGMEM const char	T_NOM[]="Nom model";
PROGMEM const char	T_EXTX[]="Ex->TX";
PROGMEM const char	T_MX[]="Mixage";
PROGMEM const char	T_VXRX[]="Vx->RX";
PROGMEM const char	T_TIMER[]="Chrono";

//1-1-3-Text du menu mixage	->PROGMEM
PROGMEM const char	T_MIX[]="Mix";
PROGMEM const char	T_MX1[]="Mx1";
PROGMEM const char	T_MX2[]="Mx2";
PROGMEM const char	T_MX3[]="Mx3";
PROGMEM const char	T_MX4[]="Mx4";
PROGMEM const char	T_MX5[]="Mx5";
PROGMEM const char	T_MX6[]="Mx6";

//1-1-4-Text du menu mixage	->PROGMEM
PROGMEM const char	T_VX1[]="Vx1";
PROGMEM const char	T_VX2[]="Vx2";
PROGMEM const char	T_VX3[]="Vx3";
PROGMEM const char	T_VX4[]="Vx4";
PROGMEM const char	T_VX5[]="Vx5";
PROGMEM const char	T_VX6[]="Vx6";

//2-Text du menu select	->PROGMEM
PROGMEM const char	T_OUVRIR[]="Ouvrir";
PROGMEM const char	T_CLONE[]="Clone";
PROGMEM const char	T_TEMPLATE[]="Modeles";
PROGMEM const char	T_RAZ[]="RAZ";

//2-2-Texte du menu RAZ ->PROGMEM
PROGMEM const char	T_RAZ_1[]="Raz ?";
PROGMEM const char	T_RAZ_2[]="Raz!";

//3-Reglage de la radio ->PROGMEM
PROGMEM const char	T_ETALO[]="Etalonnage Ex";
PROGMEM const char	T_ATTRIB[]="Attribution Ex";
PROGMEM const char	T_VISU_B[]="Visu Brute EX";
PROGMEM const char	T_TIMER_RC[]="Timer";
PROGMEM const char	T_V_BAT[]="V Bat";
PROGMEM const char	T_NOM_PROPRIO[]="Nom proprio";
PROGMEM const char	T_CONTRAST[]="Contraste";

//General
PROGMEM	const char	T_BONJOUR[]="Bonjour";
PROGMEM const char	T_SAVE[]="Sauvegarde";
PROGMEM	const char	T_POINT[]=",";
PROGMEM	const char	T_VOLT[]="Volt";
PROGMEM const char	T_MODIF[]="Ent pour Modif";
PROGMEM const char	T_BIND_1[]="Bind en cours";
PROGMEM const char	T_BIND_2[]="LP4 DSM2";
PROGMEM const char	T_OK[]="OK!";
PROGMEM	const char	T_CHARGE[]="Chargement";
PROGMEM	const char	T_NUM[]="Num:";
PROGMEM const char	T_CPU[]="Time CPU";
PROGMEM const char	T_ABOUT[]="A propos";

//General informations pour les menus reglages ->SRAM
PROGMEM const char	T_SEUIL[]="Seuil";
PROGMEM const char	T_IN[]="In";
PROGMEM const char	T_MIN[]="Min:";
PROGMEM const char	T_REVERSE[]="Reverse";
PROGMEM const char	T_PT1[]="PT1";
PROGMEM const char	T_PT2[]="PT2";
PROGMEM const char	T_PT3[]="PT3";
PROGMEM const char	T_COURSE[]="Course";
PROGMEM const char	T_EXPO[]="Expo";
PROGMEM const char	T_IN1[]="In 1";
PROGMEM const char	T_PC1[]="Course 1";
PROGMEM const char	T_OPE[]="Oper";
PROGMEM const char	T_IN2[]="In 2";
PROGMEM const char	T_PC2[]="Course 2";
PROGMEM const char	T_TRIMS[]="Trims PT";
PROGMEM const char	T_CUT[]="Val cut";


//------------------------------------------------------------------------------------------------------------------------
#endif //Fin de Francais
