// inclusão das bibliotecas
 
#include <SPI.h>
#include <Ethernet.h>
 
//Definições de IP, máscara de rede e gateway
byte mac[] = {
0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
IPAddress ip(192,168,0,30); //Define o endereco IP que pode ser alterado
IPAddress gateway(192,168,1,1); //Define o gateway
IPAddress subnet(255, 255, 255, 0); //Define a máscara de rede
 
//Inicializa o servidor web na porta 80
EthernetServer server(80);
 
void setup()
{
//Inicializa a interface de rede
Ethernet.begin(mac, ip, gateway, subnet);
server.begin();
 
//Inicia o monitor serial
Serial.begin(9600);
}
 
void loop() {
 
//Aguarda conexão do browser
EthernetClient client = server.available();
if (client){
Serial.println("novo dispositivo conectado");
boolean currentLineIsBlank = true;
while (client.connected()) {
if (client.available()) {
char c = client.read();
Serial.write(c);
Serial.println("");
// se a solicitação http terminou então envia a resposta
if (c == 'n' && currentLineIsBlank) {
// envia o cabeçalho padrão http para o navegador
client.println("HTTP/1.1 200 OK");
client.println("Content-Type: text/html");
client.println("Connection: close");
client.println();
client.println("<!DOCTYPE HTML>");
client.println("<html>");
client.println("<head>");
client.println("<meta charset=\"utf-8\">");
client.println("<title>shield ethernet</title>");
client.println("</head>");
client.println("<body>");
//Configura o texto e o imprime no browser
client.print("<font color=#FF0000>");
client.print("Teste de WebServer com ethernet shield e arduino Usinainfo.");
client.print("</font>");
client.println("<br />");
client.println("</body>");
client.println("</html>");
break;
}
if (c == 'n') {
// começando nova linha
currentLineIsBlank = true;
}
else if (c != 'r') {
// novo caractere na linha atual
currentLineIsBlank = false;
}
}
}
// tempo para o navegador receber as informações
delay(1);
// fechamento da conexão
client.stop();
}
}
