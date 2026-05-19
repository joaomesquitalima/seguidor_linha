int motor1 = 6;
int mLeftA = 10;
int mLeftB = 11;

int motor2 = 6;
int mDireitoA = 8;
int mDireitoB = 9;

int sLeft = 2;
int sRight = 4;

String ultimaDirecao = "";

void girarDireita(){
    digitalWrite(mLeftA,HIGH);
    digitalWrite(mLeftB,LOW);

    digitalWrite(mDireitoA,LOW);
    digitalWrite(mDireitoB,LOW);

}

void girarEsquerda(){

  digitalWrite(mLeftA,LOW);
  digitalWrite(mLeftB,LOW);

  digitalWrite(mDireitoA,HIGH);
  digitalWrite(mDireitoB,LOW);

}

void reto(){
    digitalWrite(mLeftA,HIGH);
    digitalWrite(mLeftB,LOW);

    digitalWrite(mDireitoA,HIGH);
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
}

bool parado = false;
bool estavaNaLinha = false;

void pararMotores(){
  digitalWrite(mLeftA,LOW);
  digitalWrite(mLeftB,LOW);

  digitalWrite(mDireitoA,LOW);
  digitalWrite(mDireitoB,LOW);
}
int contador = 0;
bool naLinha = false;

bool perdeuLinha = false;

void loop() {
  // put your main code here, to run repeatedly:
  if(contador >= 2){
    pararMotores();
    parado = true;
  }

  int e = digitalRead(sLeft);
  int d = digitalRead(sRight);



  if(e == 0 && d == 0  && !parado){
    
    if( ultimaDirecao == "direito"){
      girarDireita();
    }
    else{
      if(ultimaDirecao == "esquerda"){
        girarEsquerda();
      }
      else{
        reto();
      }
    }  

}

  if(e == 1 && d == 0 && !parado){
    girarEsquerda();
    ultimaDirecao = "esquerda";
  }

  if(e == 0 && d == 1 && !parado){
    girarDireita();
    ultimaDirecao = "direito";


  }

  bool naLinha = (e == 1 && d == 1);

  if(naLinha && !estavaNaLinha){
    contador++;
    Serial.println(contador);
  }

  estavaNaLinha = naLinha;



  if(e == 1 && d == 1  && !parado){
    
    reto();
   
    
  }
  Serial.println(contador);

 
 

}
