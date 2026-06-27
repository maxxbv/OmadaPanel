\# Changelog



Todas as mudanças relevantes do projeto \*\*OmadaPanel\*\* serão documentadas neste arquivo.



O formato segue o padrão \*Keep a Changelog\*.



\---



\# v0.4.0 - 27/06/2026



\## ✨ Adicionado



\* Estrutura inicial do projeto em PlatformIO.

\* Arquitetura modular para futuras expansões.

\* Sistema de gerenciamento de telas (ScreenManager).

\* Sistema de navegação por toque.

\* Página \*\*Home\*\*.

\* Página \*\*Network\*\*.

\* Página \*\*System\*\*.

\* Página \*\*About\*\*.

\* Classe `Display` centralizada.

\* Classe `NetworkMonitor`.

\* Monitoramento de:



&#x20; \* Wi-Fi

&#x20; \* Gateway

&#x20; \* Internet

&#x20; \* Controller

\* Tema centralizado (`Theme.h`).

\* Indicadores visuais utilizando bolinhas de status.

\* Integração inicial com LovyanGFX.



\## 🎨 Interface



\* Novo layout inspirado no Omada Controller.

\* Cabeçalho padronizado.

\* Rodapé padronizado.

\* Interface simplificada.

\* Remoção dos textos \*\*Online/Offline\*\*.

\* Inclusão de indicadores visuais em verde/vermelho.

\* Melhor organização das informações nas telas.



\## ⚙️ Melhorias



\* Separação entre UI e lógica de monitoramento.

\* Organização do projeto em módulos.

\* Preparação para integração com a API do Omada Controller.

\* Navegação cíclica entre páginas.



\## 🐛 Correções



\* Ajuste da configuração do display ST7789.

\* Correção da inversão de cores (`invert = false`).

\* Correção da renderização do tema escuro.

\* Correção da exibição dos indicadores de status.

\* Ajustes no sistema de toque da CYD.



\## 📋 Estrutura atual



```

src/

├── core/

├── display/

├── network/

├── ui/

└── main.cpp

```



\## 🚧 Próximos passos



\### v0.5.0



\* Integração com a API do Omada Controller.

\* Login autenticado.

\* Leitura de dados reais da controladora.

\* Exibição de:



&#x20; \* Clientes conectados

&#x20; \* Access Points

&#x20; \* Switches

&#x20; \* Gateway

&#x20; \* Status da WAN

&#x20; \* CPU

&#x20; \* Memória

&#x20; \* Uptime



\### Futuro



\* Configuração via interface Web.

\* OTA (Over-the-Air Update).

\* Dashboard avançado.

\* Histórico de eventos.

\* Alertas visuais.

\* Gráficos de utilização.

\* Descoberta automática de dispositivos Omada.



