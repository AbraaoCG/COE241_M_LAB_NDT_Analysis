# Pré-processamento

Valores negativos são sentinelas de ausência; saem só da variável afetada (D07). Unidades: throughput em Mbps, RTT em ms, perda em % (D08).

| item | valor |
|---|---|
| linhas no arquivo | 7087 |
| primeiro timestamp | 2025-08-01 00:02:31.000 +0000 |
| último timestamp | 2025-08-30 23:54:52.000 +0000 |
| arquivo em ordem temporal? | não |
| timestamps repetidos | 11 |
| sentinelas (valor < 0) em download_throughput_bps | 5 |
| sentinelas (valor < 0) em packet_loss_percent | 5 |
| sentinelas (valor < 0) em rtt_download_sec | 5 |
| sentinelas (valor < 0) em rtt_upload_sec | 2 |
| sentinelas (valor < 0) em upload_throughput_bps | 2 |
| linhas com ausência conjunta em dl+rtt_dl+loss | 5 |
| linhas com ausência conjunta em ul+rtt_ul | 2 |
| % do RTT de download com valor inteiro em ms | 42.4 |
| % do RTT de upload com valor inteiro em ms | 1.06 |
