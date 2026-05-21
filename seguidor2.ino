
int mLeftA = 10;
int mLeftB = 11;


int mDireitoA = 8;
int mDireitoB = 9;

int sLeft = 2;
int sRight = 12;

int velLeft = 6; 
int velRight = 5;

String ultimaDirecao = "";



void girarDireita(int ie = 255, int id = 0){
    analogWrite(velLeft, ie);
    analogWrite(velRight, id);

    digitalWrite(mLeftA,HIGH);
    digitalWrite(mLeftB,LOW);

    digitalWrite(mDireitoA,LOW);
    digitalWrite(mDireitoB,LOW);

}

void girarEsquerda(int ie = 0,int id = 255){

  analogWrite(velLeft, ie);
  analogWrite(velRight, id);

  digitalWrite(mLeftA,LOW);
  digitalWrite(mLeftB,LOW);

  digitalWrite(mDireitoA,HIGH);
  digitalWrite(mDireitoB,LOW);



}

void reto(int velx = 255, int vely = 180){

    analogWrite(velLeft, velx);
    analogWrite(velRight, vely);

    digitalWrite(mLeftA,HIGH);
    digitalWrite(mLeftB,LOW);

    digitalWrite(mDireitoA,HIGH);
    digitalWrite(mDireitoB,LOW);

}

void pararMotores(){

  analogWrite(velLeft, 0);
  analogWrite(velRight, 0);

  digitalWrite(mLeftA,LOW);
  digitalWrite(mLeftB,LOW);

  digitalWrite(mDireitoA,LOW);
  digitalWrite(mDireitoB,LOW);
}

void setup() { 
  // put your setup code here, to run once:
  // pinMode(motor2,OUTPUT);
  pinMode(mLeftA,OUTPUT);
  pinMode(mLeftB,OUTPUT);
  pinMode(mDireitoA,OUTPUT);
  pinMode(mDireitoB,OUTPUT);
  Serial.begin(9600);
  analogWrite(velLeft, 255);
  analogWrite(velRight, 255);
}

bool parado = false;
bool estavaNaLinha = false;


int contador = 0;
bool naLinha = false;

bool perdeuLinha = false;

int tempoPerdido = 0;

void loop() {
  // put your main code here, to run repeatedly:
  if(contador >= 20){
    pararMotores();
    parado = true;
  }

  int e = digitalRead(sLeft);
  int d = digitalRead(sRight);

  if(e == 0 && d == 0  && !parado){

    tempoPerdido++;



    if(tempoPerdido >= 20){

      if( ultimaDirecao == "direito"){
            girarDireita(200,120);
          }
          else{
            if(ultimaDirecao == "esquerda"){
              girarEsquerda(120,200);
            }
            else{
              reto(255,255);
            }
          }  
    }
    else{
      reto(255,255);
    }


}
else{
  if(e == 1 && d == 0 && !parado){
    girarEsquerda();
    ultimaDirecao = "esquerda";
    tempoPerdido = 0;
  }
  else{

    if(e == 0 && d == 1 && !parado){
      girarDireita();
      ultimaDirecao = "direito";
      tempoPerdido = 0;
    }

  }

}
  

  bool naLinha = (e == 1 && d == 1);

  if(naLinha && !estavaNaLinha){
    // contador++;
    Serial.println(contador);
  }

  estavaNaLinha = naLinha;



  if(e == 1 && d == 1  && !parado){
    tempoPerdido = 0;
    reto(255,255);
    delay(200);
    ultimaDirecao = "";
   
    
  }
  Serial.println(contador);

 
 

}
