void show_1(word value){
  Serial.print(" ");
  Serial.print(value,DEC);
  Serial.print(" ");

}

void show_3(char* Nom, word value){
  Serial.print(Nom);
  Serial.print(":");
  Serial.print(value,DEC);
  Serial.print(" ");

}

void show_2(char index, word value){
  Serial.print(" ");
  Serial.print(index,DEC);
  Serial.print(">");
  Serial.print(value,DEC);
  Serial.print(" ");
}




