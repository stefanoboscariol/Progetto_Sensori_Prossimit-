int LedVerde = 2;                                                                               //Led VERDE  =  PRESENZA OGGETTO ------> Pin 2
int LedGiallo = 3;                                                                              //Led GIALLO =  METALLO SI/NO ---------> Pin 3
int LedRosso = 4;                                                                               //Led ROSSO  =  ERRORE ----------------> Pin 4
int SensoreMetallo = 5;                                                                         //Sensore METALLO SI/NO ---------------> Pin 5
int SensoreOttico = 6;                                                                          //Sensore OTTICO ----------------------> Pin 6

void setup () {
  Serial.begin(115200);                                                                         //Velocità dialogo Seriale/Scheda
  pinMode (LedVerde, OUTPUT);                                                                   //Definizione Pin 2 INPUT/OUTPUT ------> OUTPUT
  pinMode (LedGiallo, OUTPUT);                                                                  //Definizione Pin 3 INPUT/OUTPUT ------> OUTPUT
  pinMode (LedRosso, OUTPUT);                                                                   //Definizione Pin 4 INPUT/OUTPUT ------> OUTPUT
  pinMode (SensoreMetallo, INPUT);                                                              //Definizione Pin 5 INPUT/OUTPUT ------> INPUT
  pinMode (SensoreOttico, INPUT);                                                               //Definizione Pin 6 INPUT/OUTPUT ------> INPUT
  }
  
void loop () {
  delay(350);
  digitalWrite (LedRosso, LOW);                                                                 //Led ROSSO ---------------------------> OFF
  digitalWrite (LedGiallo, LOW);                                                                //Led GIALLO --------------------------> OFF
  digitalWrite (LedVerde, LOW);                                                                 //Led VERDE ---------------------------> OFF
  int dataOggetto = digitalRead(SensoreOttico);                                                 //Cambio "SensoreOttico" ------in------> "dataOggetto"
  int dataMetallo = digitalRead(SensoreMetallo);                                                //Cambio "SensoreMetallo" ------in-----> "dataMetallo"
  if(dataOggetto==LOW){                                                                         //Se "DataOggeto" LOW -----------------> Sensore VEDE l'oggetto
    if(dataMetallo==HIGH){                                                                      //Se "DataMetallo" HIGH ---------------> Oggetto È di metallo
      Serial.println("Oggetto Rilevato, È un metallo");                                         //SCrive, sulla seriale ---------------> "Oggetto Rilevato, È un metallo"
      digitalWrite(LedVerde,HIGH);                                                              //Led VERDE ---------------------------> ON
      digitalWrite(LedGiallo, HIGH);                                                            //Led GIALLO --------------------------> ON
    }else{                                                                                      //Se OPPOSTO di "DataMetallo HIGH" ----> Oggetto NON È un metallo"
      Serial.println("Oggetto Rilevato, NON È un metallo");                                     //SCrive, sulla seriale ---------------> "Oggetto Rilevato, NON È un metallo"   
      digitalWrite(LedVerde, HIGH);                                                             //Led VERDE ---------------------------> ON
      digitalWrite(LedGiallo, LOW);                                                             //Led GIALLO --------------------------> OFF
    }
  }else{                                                                                        //Se OPPOSTO DI "DataOggeto" LOW ------> Sensore NON vede l'oggetto
    digitalWrite(LedVerde, LOW);                                                                //Led VERDE ---------------------------> OFF
    digitalWrite(LedGiallo, LOW);                                                               //Led GIALLO --------------------------> OFF
    if(dataMetallo==LOW){                                                                       //Se "DataMetallo" LOW ----------------> Oggetto NON È di metallo
      Serial.println("Oggetto NON rilevato");                                                   //Scrive, sulla seriale ---------------> "Oggetto NON rilevato"
      digitalWrite(LedRosso, LOW);                  //CHIEDERE A DAVIDE
    }else{                                                                                      //Se OPPOSTO di "dataMetallo" ma non presente oggetto 
      Serial.println("ERRORE - Oggetto NON presente | Rilevamento avvenuto erroneamente");      //SCrive, sulla seriale ---------------> "ERRORE - Oggetto NON presente ecc..."
      digitalWrite(LedRosso, HIGH);                                                             //Led ROSSO ---------------------------> ON
      delay(200);                                                                               //Lampeggio con il delay
      digitalWrite(LedRosso, LOW);                                                              //Led ROSSO ---------------------------> ON
      delay(200);                                                                               //Lampeggio con il delay
    }
  }
}
