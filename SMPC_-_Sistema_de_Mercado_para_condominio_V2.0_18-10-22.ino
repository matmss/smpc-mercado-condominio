//Programa: Leitor RFID RDM6300
//Alteracoes e adaptacoes: Arduino e Cia

//Baseado no programa original de Stephane Driussi


#include <SoftwareSerial.h>
#include <RDM6300.h>
//#include <Wire.h>
#include <SD.h>
#include <SPI.h>
#include <LiquidCrystal_I2C.h>

File myFile;
//------ INICIALIZAÇÃO DO SISTEMA--------
//Inicializa o display no endereco 0x27
LiquidCrystal_I2C lcd(0x27,16,2);

//Inicializa a serial nos pinos 2 (RX) e 3 (TX)
SoftwareSerial RFID(2, 3);
int Led = 13;
uint8_t Payload[6]; // used for read comparisons
RDM6300 RDM6300(Payload);

//----------------------------------------

//-------------- Variáveis -------------
int x = 0;
byte sel = 0;
byte c1 = 0;
byte c2 = 0;
byte c3 = 0;
String status = "";
String conteudo= "";
String cconteudo = "";
String usuario = "";
String nome = "";
char caractere;
char carac;

//----------------------------------------

//----------- Mensagem inicial -----------

void mensageminicial()
{
  lcd.setBacklight(HIGH);
  lcd.setCursor(0,0);
  lcd.print(" Aproxime o seu");  
  lcd.setCursor(0,1);
  lcd.print("cartao do leitor");
 }
 
//----------------------------------------

void setup()
{
  lcd.init();
  pinMode(Led, OUTPUT);
//Inicializa a serial para o leitor RDM6300
  RFID.begin(9600);
//Inicializa a serial para comunicacao com o PC
  Serial.begin(9600);
//inicializa a comunicação SPI
  SPI.begin();
//Informacoes iniciais
  Serial.println("Aproxime o seu cartao do leitor...");
  pinMode(9, OUTPUT);
  mensageminicial();
  SDCard();

}

void SDCard()
{
  // Faz a contagem do número de usuários cadastrados 
  if (SD.begin(10)) 
  {
    myFile = SD.open("rfid.txt");
    if (myFile) 
    {
      while (myFile.available()) 
      {
        for (x; myFile.read() == 13; x++) 
        {
          delay(10);
        }
      }
    }
     else 
     {
      Serial.println("Falha ao abrir banco de dados");
    }
    Serial.print(x);
    Serial.println(" usuarios cadastrados: ");
    myFile.close();
    !SD.begin(10);
  }
}

void loop()
{
 //Aguarda a aproximacao da tag RFID
 while (RFID.available() > 0)
 {
    digitalWrite(Led, HIGH);
    uint8_t c = RFID.read();
    if (RDM6300.decode(c))
   {
//Limpa os dados da leitura anterior
     myFile.close();
     conteudo = "";
     usuario = "";
     nome = "";
     status = "";
     c1 = 0;
     c2 = 0;
     c3 = 0;
     Serial.print("ID TAG: ");
//Mostra os dados no serial monitor

     for (int i = 0; i < 5; i++)
     {
      Serial.print(Payload[i], HEX);
      Serial.print(" ");
      conteudo.concat(String(Payload[i] < 0x10 ? " 0" : " "));
      conteudo.concat(String(Payload[i], HEX)); 
     }
     Serial.println();
     conteudo.toUpperCase();
     conteudo.trim();
     myFile = SD.open("rfid.txt");
//Leitura do cartão e comparação de dados
 
    if (myFile)
    {
      while (myFile.available() && (c2 == 0)) {
        caractere = 0;
        while (myFile.available() && (caractere != ';') && (caractere != 13) && (c1 == 0)) 
        {
          caractere = myFile.read();
          if ((caractere != ';') && (caractere != 13)) 
          {
            usuario.concat(caractere);
          }
        }
        usuario.trim();
        nome.trim();
        if ((conteudo == usuario ) && (c1 == 0) ) 
        {
          status = "Usuario encontrado";
          Serial.println(status);
          c1 = 1;
          c3 = 1;
        }
        else 
        {
          usuario = "";
          status = "Usuario nao encontrado ";
        }
        if (c3 == 1) 
        {
          carac = 0;
          while (myFile.available() && (carac != 13) && (c3 == 1)) 
          {
            carac = myFile.read();
            if ((carac != 13) && (carac != ';')) 
            {
              nome.concat(carac);
            }
            delay(10);
          }
          nome.trim();
          if (c3 == 1) 
          {
            c3 = 0;
            c2 = 1;
            sel = 1;
          }
        }
      }
    }
    else 
    {
      Serial.println("Falha ao abrir banco de dados");
    }
    if (status != "Usuario encontrado") 
    {
      Serial.println(status);
    }
//condição se por positivo    
   if (conteudo == usuario)
   {
    Serial.println("Deu Certo");
    Serial.println(nome);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(nome);
    lcd.setCursor(0,1);
    lcd.print("Acesso liberado!");
    delay(2000);
   }
 //condicao se for negativo
   if (conteudo != usuario)
   {
    Serial.println("Tag nao Cadastrada!");
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Sem Cadastro!");
    lcd.setCursor(0,1);
    lcd.print("Deseja Cadastrar?");
    delay(2000);
   }
  
  }
 }
 
 myFile.close();
 //Serial.println(nome);
 //lcd.print(nome);
 //digitalWrite(Led, LOW);
 delay(2000);
 //mensageminicial();
 
}
