## Compilação e Execução do Projeto

O projeto utiliza a variável de cache `CONSTRUIR_GUI` (padrão `ON`) para controlar a inclusão da interface gráfica em Qt6, permitindo compilar o núcleo e o terminal mesmo em ambientes sem o Qt instalado.

### 1. Compilar e Executar com Interface Gráfica (Núcleo + Terminal + GUI)

Nesta configuração, ambos os executáveis (`app_cli` e `app_gui`) são gerados.

**Configurar e compilar:**
```bash
cmake -B build -DCONSTRUIR_GUI=ON
cmake --build build
```
Executar após a compilação:

```bash
./build/app_cli   # Executa o front-end de terminal
./build/app_gui   # Executa o front-end gráfico (Qt6)
```
