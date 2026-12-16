# MLE — modelos ajustados (server07)

Ajuste no subconjunto completo de cada cliente (D21). AIC = 2p − 2·logL; ΔAIC em relação ao melhor modelo da variável. KS só para modelos contínuos. Na perda, média/desvio em pacotes por n_t.

| cliente | variável | modelo | papel | parâmetros (MLE) | n | média do modelo | desvio do modelo | média amostral | desvio amostral | logL | AIC | ΔAIC | KS D |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| client13 | RTT de download (ms) | Normal | principal | mu=13.4282; sigma2=54.3259 | 325 | 13.43 | 7.371 | 13.43 | 7.382 | -1110.343 | 2224.686 | 475.6 | 0.391 |
| client13 | RTT de download (ms) | Lognormal | alternativa | mu_log=2.54522; sigma2_log=0.0773861 | 325 | 13.25 | 3.758 | 13.43 | 7.382 | -872.5238 | 1749.048 | 0 | 0.255 |
| client13 | RTT de download (ms) | Gamma | alternativa | k=9.75436; beta=0.726407 | 325 | 13.43 | 4.300 | 13.43 | 7.382 | -923.7735 | 1851.547 | 102.5 | 0.299 |
| client13 | RTT de upload (ms) | Normal | principal | mu=15.407; sigma2=15.3013 | 325 | 15.41 | 3.912 | 15.41 | 3.918 | -904.4451 | 1812.890 | 477.9 | 0.435 |
| client13 | RTT de upload (ms) | Lognormal | alternativa | mu_log=2.72304; sigma2_log=0.0151658 | 325 | 15.34 | 1.897 | 15.41 | 3.918 | -665.4780 | 1334.956 | 0 | 0.362 |
| client13 | RTT de upload (ms) | Gamma | alternativa | k=42.6109; beta=2.76568 | 325 | 15.41 | 2.360 | 15.41 | 3.918 | -737.6970 | 1479.394 | 144.4 | 0.393 |
| client13 | Throughput de download (Mbps) | Gamma | principal | k=179.055; beta=0.302679 | 325 | 591.6 | 44.21 | 591.6 | 30.50 | -1691.951 | 3387.902 | 1040 | 0.413 |
| client13 | Throughput de download (Mbps) | Lognormal | alternativa | mu_log=6.37998; sigma2_log=0.00827738 | 325 | 592.4 | 54.00 | 591.6 | 30.50 | -1755.586 | 3515.172 | 1167 | 0.428 |
| client13 | Throughput de download (Mbps) | Weibull | alternativa | k=103.269; lambda=594.867 | 325 | 591.6 | 7.296 | 591.6 | 30.50 | -1171.875 | 2347.750 | 0 | 0.284 |
| client13 | Throughput de upload (Mbps) | Gamma | principal | k=183.109; beta=0.627151 | 325 | 292.0 | 21.58 | 292.0 | 17.54 | -1458.835 | 2921.670 | 433.6 | 0.315 |
| client13 | Throughput de upload (Mbps) | Lognormal | alternativa | mu_log=5.67392; sigma2_log=0.00702803 | 325 | 292.2 | 24.54 | 292.0 | 17.54 | -1499.527 | 3003.054 | 515.0 | 0.332 |
| client13 | Throughput de upload (Mbps) | Weibull | alternativa | k=36.9563; lambda=297.201 | 325 | 292.8 | 9.969 | 292.0 | 17.54 | -1242.011 | 2488.023 | 0 | 0.289 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Binomial | principal | n=1000; p=0.0484862 | 325 | 48.49 | 6.792 | 48.49 | 12.25 | -1504.821 | 3011.643 | 383.9 | — |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta-Binomial | alternativa | n=1000; a=17.5069; b=343.634 | 325 | 48.48 | 13.17 | 48.49 | 12.25 | -1311.877 | 2627.755 | 0 | — |
| client01 | RTT de download (ms) | Normal | principal | mu=30.788; sigma2=2365.82 | 254 | 30.79 | 48.64 | 30.79 | 48.74 | -1347.058 | 2698.116 | 619.2 | 0.422 |
| client01 | RTT de download (ms) | Lognormal | alternativa | mu_log=2.43852; sigma2_log=1.5746 | 254 | 25.17 | 49.26 | 30.79 | 48.74 | -1037.453 | 2078.906 | 0 | 0.249 |
| client01 | RTT de download (ms) | Gamma | alternativa | k=0.621744; beta=0.0201944 | 254 | 30.79 | 39.05 | 30.79 | 48.74 | -1101.337 | 2206.673 | 127.8 | 0.341 |
| client01 | RTT de upload (ms) | Normal | principal | mu=5.10395; sigma2=1.5176 | 254 | 5.104 | 1.232 | 5.104 | 1.234 | -413.3857 | 830.7713 | 230.3 | 0.248 |
| client01 | RTT de upload (ms) | Lognormal | alternativa | mu_log=1.61468; sigma2_log=0.0242581 | 254 | 5.088 | 0.7972 | 5.104 | 1.234 | -298.2265 | 600.4530 | 0 | 0.187 |
| client01 | RTT de upload (ms) | Gamma | alternativa | k=32.7822; beta=6.42291 | 254 | 5.104 | 0.8914 | 5.104 | 1.234 | -328.6160 | 661.2321 | 60.78 | 0.193 |
| client01 | Throughput de download (Mbps) | Gamma | principal | k=2.78113; beta=0.00377109 | 254 | 737.5 | 442.2 | 737.5 | 304.7 | -1874.461 | 3752.922 | 80.31 | 0.411 |
| client01 | Throughput de download (Mbps) | Lognormal | alternativa | mu_log=6.41282; sigma2_log=0.578022 | 254 | 813.9 | 720.0 | 737.5 | 304.7 | -1919.653 | 3843.306 | 170.7 | 0.416 |
| client01 | Throughput de download (Mbps) | Weibull | alternativa | k=2.61659; lambda=818.423 | 254 | 727.1 | 298.7 | 737.5 | 304.7 | -1834.308 | 3672.617 | 0 | 0.399 |
| client01 | Throughput de upload (Mbps) | Gamma | principal | k=68.6589; beta=0.0810987 | 254 | 846.6 | 102.2 | 846.6 | 91.08 | -1534.345 | 3072.691 | 178.1 | 0.230 |
| client01 | Throughput de upload (Mbps) | Lognormal | alternativa | mu_log=6.73394; sigma2_log=0.0166995 | 254 | 847.5 | 110.0 | 846.6 | 91.08 | -1551.099 | 3106.198 | 211.6 | 0.242 |
| client01 | Throughput de upload (Mbps) | Weibull | alternativa | k=15.7805; lambda=879.403 | 254 | 850.5 | 66.25 | 846.6 | 91.08 | -1445.283 | 2894.566 | 0 | 0.177 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Binomial | principal | n=1000; p=0.00337008 | 254 | 3.370 | 1.833 | 3.370 | 13.60 | -2074.135 | 4150.269 | 3404 | — |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta-Binomial | alternativa | n=1000; a=0.085358; b=25.0359 | 254 | 3.398 | 11.53 | 3.370 | 13.60 | -371.1563 | 746.3126 | 0 | — |
