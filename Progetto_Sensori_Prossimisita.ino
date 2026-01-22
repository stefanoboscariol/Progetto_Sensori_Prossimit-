int SensoreOttico = 6;
int LedRosso = 4;
int SensoreMetallo = 5;
int LedGiallo = 3;

void setup () {
  Serial.begin(115200);
  pinMode (SensoreOttico, INPUT);
  pinMode (SensoreMetallo, INPUT);
  pinMode (LedRosso, OUTPUT);
  pinMode (LedGiallo, OUTPUT);
}

void loop () {
  delay(1000);
  digitalWrite (LedRosso, LOW);
  int dataOggetto = digitalRead(SensoreOttico);
  int dataMetallo = digitalRead(SensoreMetallo);
  if(dataOggetto==LOW){                                                          //LOW sensore Ottico = VEDE
    digitalWrite(LedRosso, HIGH);
    digitalWrite(LedGiallo, LOW);                                         
    if(dataMetallo==HIGH){                                                      //HIGH sensore Metalli = Si metallo
      Serial.println("Oggetto Rilevato, è un metallo");
      digitalWrite(LedRosso,HIGH);
      digitalWrite(LedGiallo, HIGH);
    }else{
      Serial.println("Oggetto Rilevano, NON è un metallo");   
      digitalWrite(LedRosso, HIGH);
      digitalWrite(LedGiallo, LOW);                                                //LOW senosre Metalli = NON metallo 
    }
  }else{
    digitalWrite(LedRosso, LOW);
    digitalWrite(LedGiallo, LOW);
    if(dataMetallo==LOW){
      Serial.println("Oggetto NON rilevato");
      //digitalWrite(LedVerde, LOW);
    }else{
      Serial.println("ERRORE - Oggetto NON presente");
      //digitalWrite(ledVerde, HIGH);
    }
  }
}
