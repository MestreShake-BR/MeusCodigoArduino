int pino_som = 10; //define o pino que será utilizado para o sensor de som
int pino_led = 13; //define o pino que seráutilizado o rele
boolean led = HIGH; //define um booleano para poder usar a operação não

void setup()
{
 pinMode(pino_som, INPUT); //coloca o pino sensorde som como entrada
 pinMode(pino_led, OUTPUT); //rele como saida
} 

void loop()
{
 int som = digitalRead(pino_som); //verifica se a saida do sensor esta ativa

 if(som)
 {
   led = !led; //Operação Não: se estiver LOW, passa para HIGH e tambem o inverso
   digitalWrite(pino_led, led); //Manda o valor da variavel para o rele
   delay(1000); //aguarda 1 segundo para não ficar ligando e desligando sem parar
 }
}
