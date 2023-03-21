-[1. Informace k implementaci](#informace-k-implementaci)
    -[1.1. UDP protokol](#udp-protokol)
        -[1.1.1. Naimplemntovano](#naimplementovano)
    -[1.2. TCP protokol](#tcp-protokol)
        -[1.2.2. Chyby](#chyby-1)

# 1. Informace k implementaci
- Client podporuje pouze IPv4 adresy.
- Zpracování argumentů z příkazové řádky je naimplementováno pomocí getopt knihovny.
- Client lze provozovat pouze na Linuxu.
- Při neuvedení žádného z parametrů budou použity výchozí parametry: hostname = 0.0.0.0, port = 2023 a protokol tcp.
## 1.1. UDP protokol
### 1.1.1. Naimplementovano
- Byl naimplementován tzv. "timeout". Při vypršení časového limitu se ukončí čekání na zprávu od serveru a uživatel může zadat novou zprávu.  
## 1.2. TCP protokol
### 1.2.1. Chyby
- Při ukončování komunikace klienta se serverem pomoci Ctrl-C je nutné za stisknutou klávesou stisknout Enter pro potvzení.