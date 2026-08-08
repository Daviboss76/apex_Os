# 🚀 Apex OS

**Apex OS** é um microkernel / firmware minimalista desenvolvido em C para microcontroladores (focado na arquitetura AVR / ATmega). 

O sistema foi desenhado para gerenciar de forma eficiente e com foco em ultra baixo consumo de energia os componentes internos de um controle remoto de portão de garagem RF.

---

## 🛠️ Funcionalidades e Módulos

- **Kernel Core (`kernel.c / kernel.h`):** Agendador de tarefas enxuto com temporização por interrupção de hardware (System Tick) e controle de *Sleep Mode* (Power-down).
- **Driver de Rádio RF (`rf_driver.c / rf_driver.h`):** Emissor de sinal OOK em 433.92 MHz com modulação por largura de pulso (PWM) e préambulo de sincronização.
- **Motor Criptográfico KeeLoq (`keeloq.c / keeloq.h`):** Algoritmo de codificação de 64 bits para suporte a protocolo de segurança *Rolling Code*.
- **Arquitetura Portável:** Compatível com compilação cruzada para microcontrolador (`avr-gcc`) ou simulação e testes nativos no PC via `gcc`.

---

## 💻 Como Compilar e Executar no PC

Para testar a lógica do kernel e do transmissor no terminal Linux/macOS ou Windows (GCC):

```bash
gcc -o teste_kernel main.c kernel.c rf_driver.c keeloq.c
./teste_kernel

