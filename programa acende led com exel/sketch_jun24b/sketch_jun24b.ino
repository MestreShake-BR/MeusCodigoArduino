char comando;
 
void setup() {
 
    Serial.begin(9600);
    pinMode(13,OUTPUT);
  
  }
 
void loop() {
 
    if (Serial.available()>0)
    {
        comando = Serial.read();
        
        switch (comando) 
        {
            case 'A':
                digitalWrite(13, HIGH);
            break;
  
            case 'a':
                digitalWrite(13,LOW);
            break;
         }
   }
}
