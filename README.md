# 1. IPKCalcClient
## 1.1. Testy
### 1.1.1. TCP
- Použití nesprávného formátu zprávy SOLVE.
![](tests/TCP_bad_solve_msg.png)
- Serveru nebyla zaslána uvítací zpráva HELLO.
![](tests/TCP_no_hello_msg.png)
- Server, na který byl klient připojen po předání zprávy HELLO od serveru, se vypnul.
![](tests/TCP_server_crashed_after_hello.png)
- Ukončení klienta pomocí Ctrl-C.
![](tests/TCP_terminating_ctrl-c.png)
### 1.1.2. UDP
- Zde se testuje správný vstup, dále nevalidní vstup, ztráta paketu a nakonec ukončení klienta pomocí Ctrl-C.
![](tests/UDP_all_in_one.png)

# 1.2. Bibliografie
[1] https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Stubs/cpp/DemoTcp/client.c
[2] https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Stubs/cpp/DemoUdp/client.c
[3] https://www.geeksforgeeks.org/write-a-c-program-that-doesnt-terminate-when-ctrlc-is-pressed/
[4] https://man7.org/linux/man-pages/man7/socket.7.html
[5] https://man7.org/linux/man-pages/man2/close.2.html
[6] https://stackoverflow.com/questions/27347250/stop-recvfrom-after-certain-time?fbclid=IwAR1IcWJUq2b3mx07-TWoWLC5aRFYbOBx3_EEgCcw22wZsE314v-_4VdDtYY