# Tratamento dos dados (D13) — o mesmo cliente em grupos de servidores diferentes

Mudança em relação à proposta do enunciado, decidida após a exploração dos dados: a modelagem e o LRT usam só os testes contra o server07. Servidor "longe" se a mediana do RTT de download (todos os clientes) passa de 50 ms; "perto" exclui o server07.

| cliente | grupo | servidores | n | n por servidor | RTT down mediana (ms) | RTT down média (ms) | throughput down mediana (Mbps) | throughput down média (Mbps) | perda média (%) |
|---|---|---|---|---|---|---|---|---|---|
| client13 | perto | 01/02/03 | 149 | 45–56 | 8 | 9.532 | 597.5 | 596.4 | 5.975 |
| client13 | longe | 04/05/06 | 170 | 55–59 | 10.49 | 10.48 | 597.2 | 596.3 | 5.708 |
| client13 | server07 | 07 | 325 | 325 | 14 | 13.43 | 594.2 | 591.6 | 4.849 |
| client13 | todos | 01/02/03/04/05/06/07 | 644 | 45–325 | 11.93 | 11.75 | 596.1 | 593.9 | 5.336 |
| client01 | perto | 01/02/03 | 120 | 37–43 | 11 | 11.14 | 906.2 | 876.3 | 1.041 |
| client01 | longe | 04/05/06 | 102 | 26–39 | 119.0 | 119.7 | 174.2 | 167.5 | 0.3785 |
| client01 | server07 | 07 | 254 | 254 | 5.462 | 30.79 | 901.8 | 737.5 | 0.3383 |
| client01 | todos | 01/02/03/04/05/06/07 | 476 | 26–254 | 11 | 44.90 | 892.8 | 650.3 | 0.5241 |
