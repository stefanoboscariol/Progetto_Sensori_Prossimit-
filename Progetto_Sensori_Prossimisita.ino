int SensoreOttico = 6;
int LedRosso = 4;
int SensoreMetallo = 5;
int LedGiallo = 3;
int LedVerde = 2;

void setup () {
  Serial.begin(115200);
  pinMode (SensoreOttico, INPUT);
  pinMode (SensoreMetallo, INPUT);
  pinMode (LedRosso, OUTPUT);
  pinMode (LedGiallo, OUTPUT);
  pinMode (LedVerde, OUTPUT);
}

void loop () {
  delay(350);
  digitalWrite (LedRosso, LOW);
  digitalWrite (LedGiallo, LOW);
  digitalWrite (LedVerde, LOW);
  int dataOggetto = digitalRead(SensoreOttico);
  int dataMetallo = digitalRead(SensoreMetallo);
  if(dataOggetto==LOW){                                                     
    if(dataMetallo==HIGH){                                                      //HIGH sensore Metalli = Si metallo
      Serial.println("Oggetto Rilevato, è un metallo");
      digitalWrite(LedVerde,HIGH);
      digitalWrite(LedGiallo, HIGH);
    }else{
      Serial.println("Oggetto Rilevato, NON è un metallo");   
      digitalWrite(LedVerde, HIGH);
      digitalWrite(LedGiallo, LOW);                                                //LOW senosre Metalli = NON metallo 
    }
  }else{
    digitalWrite(LedVerde, LOW);
    digitalWrite(LedGiallo, LOW);
    if(dataMetallo==LOW){
      Serial.println("Oggetto NON rilevato");
      digitalWrite(LedRosso, LOW);
    }else{
      Serial.println("ERRORE - Oggetto NON presente | Rilevamento avvenuto erroneamente");
      digitalWrite(LedRosso, HIGH);
      delay(200);
      digitalWrite(LedRosso, LOW);
      delay(200);
    }
  }
}
