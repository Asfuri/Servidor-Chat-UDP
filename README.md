# **Chat UDP em C++ para 3 Pessoas (POSIX)**

Este é um programa de chat simples que utiliza o protocolo UDP para permitir a comunicação entre três usuários no mesmo computador. Ele é projetado para funcionar em sistemas POSIX, como Linux e macOS.

## **Como Funciona**

O programa utiliza múltiplas threads: uma para receber mensagens de outros usuários e a principal para capturar a entrada do teclado e enviar mensagens.

Cada usuário precisa executar uma instância do programa, especificando sua própria porta para "escutar" e as portas dos outros dois usuários para enviar mensagens.

## **Compilação (Linux / macOS)**

Abra o terminal e execute o seguinte comando para compilar o programa:
```
g++ -std=c++11 -o chat udp_chat.cpp -pthread
```
## **Execução**

Para iniciar o chat, você precisará abrir **três terminais separados**. Em cada terminal, você executará o programa com uma configuração de porta diferente.

O formato do comando é:
```
./chat <ip> <sua_porta> <porta_peer1> <porta_peer2>  
```
Vamos usar o IP 127.0.0.1 (localhost) e as portas 8000, 8001 e 8002.

**1\. No Terminal 1 (Usuário A):**

* Vai escutar na porta 8000\.  
* Vai enviar para as portas 8001 e 8002\.

Execute o comando:
```
./chat 127.0.0.1 8000 8001 8002
```
**2\. No Terminal 2 (Usuário B):**

* Vai escutar na porta 8001\.  
* Vai enviar para as portas 8000 e 8002\.

Execute o comando:
```
./chat 127.0.0.1 8001 8000 8002
```
**3\. No Terminal 3 (Usuário C):**

* Vai escutar na porta 8002\.  
* Vai enviar para as portas 8000 e 8001\.

Execute o comando:
```
./chat 127.0.0.1 8002 8000 8001
```
Após executar os três comandos, tudo o que for digitado em um terminal e enviado com Enter aparecerá nos outros dois. Para sair, digite sair e pressione Enter.