# Bayes — preditiva × dados de teste

Variância do teste com divisor n−1. IP95 = quantis 2.5% e 97.5% da preditiva. Na perda, valores em pacotes perdidos por n_t.

| cliente | variável | modelo | prior | E[Y_novo|r] | Var[Y_novo|r] | média teste | variância teste | erro da média (%) | Var pred / Var teste | IP95 inf | IP95 sup | cobertura IP95 no teste (%) | n teste |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| client13 | RTT de download (ms) | Normal–Normal | fraca (n0=1) | 13.49 | 54.94 | 13.47 | 54.00 | 0.149 | 1.02 | -1.039 | 28.02 | 99.0 | 98 |
| client13 | RTT de download (ms) | Normal–Normal | informativa (n0=n treino) | 22.29 | 54.82 | 13.47 | 54.00 | 65.5 | 1.02 | 7.778 | 36.80 | 98.0 | 98 |
| client13 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 13.23 | 12.99 | 13.47 | 54.00 | -1.75 | 0.241 | 7.557 | 21.57 | 95.9 | 98 |
| client13 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 12.31 | 11.21 | 13.47 | 54.00 | -8.63 | 0.208 | 7.033 | 20.05 | 95.9 | 98 |
| client13 | RTT de upload (ms) | Normal–Normal | fraca (n0=1) | 15.10 | 1.415 | 16.03 | 47.41 | -5.78 | 0.0298 | 12.77 | 17.43 | 93.9 | 98 |
| client13 | RTT de upload (ms) | Normal–Normal | informativa (n0=n treino) | 11.02 | 1.412 | 16.03 | 47.41 | -31.2 | 0.0298 | 8.694 | 13.35 | 0 | 98 |
| client13 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 15.07 | 0.9434 | 16.03 | 47.41 | -5.98 | 0.0199 | 13.26 | 17.06 | 93.9 | 98 |
| client13 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 9.376 | 0.3644 | 16.03 | 47.41 | -41.5 | 0.00769 | 8.249 | 10.61 | 0 | 98 |
| client13 | Throughput de download (Mbps) | Gama–Gama (Beta-prime escalada) | fraca (n0=1) | 591.7 | 2252 | 591.3 | 866.7 | 0.0562 | 2.60 | 502.3 | 688.2 | 99.0 | 98 |
| client13 | Throughput de download (Mbps) | Gama–Gama (Beta-prime escalada) | informativa (n0=n treino) | 588.3 | 2222 | 591.3 | 866.7 | -0.508 | 2.56 | 499.6 | 684.2 | 99.0 | 98 |
| client13 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 591.8 | 3499 | 591.3 | 866.7 | 0.0830 | 4.04 | 484.4 | 716.0 | 99.0 | 98 |
| client13 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 498.5 | 2477 | 591.3 | 866.7 | -15.7 | 2.86 | 408.1 | 603.0 | 99.0 | 98 |
| client13 | Throughput de upload (Mbps) | Gama–Gama (Beta-prime escalada) | fraca (n0=1) | 291.7 | 610.2 | 294.3 | 122.1 | -0.860 | 5.00 | 245.3 | 342.1 | 99.0 | 98 |
| client13 | Throughput de upload (Mbps) | Gama–Gama (Beta-prime escalada) | informativa (n0=n treino) | 377.5 | 1020 | 294.3 | 122.1 | 28.3 | 8.35 | 317.6 | 442.6 | 0 | 98 |
| client13 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 291.3 | 799.9 | 294.3 | 122.1 | -1.000 | 6.55 | 239.8 | 350.6 | 99.0 | 98 |
| client13 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 295.0 | 818.3 | 294.3 | 122.1 | 0.243 | 6.70 | 242.9 | 354.9 | 99.0 | 98 |
| client13 | Perda (pacotes perdidos em n_t=100) | Beta–Binomial (preditiva Beta-Binomial) | fraca (n0=1) | 4.752 | 4.545 | 4.898 | 1.783 | -2.99 | 2.55 | 1 | 9 | 98.0 | 98 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial (preditiva Beta-Binomial) | uniforme Beta(1,1) | 48.05 | 45.94 | 49.51 | 170.3 | -2.95 | 0.270 | 35 | 62 | 74.5 | 98 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial (preditiva Beta-Binomial) | fraca (n0=1) | 47.89 | 45.80 | 49.51 | 170.3 | -3.27 | 0.269 | 35 | 62 | 74.5 | 98 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial (preditiva Beta-Binomial) | informativa (n0=n treino) | 30.84 | 29.96 | 49.51 | 170.3 | -37.7 | 0.176 | 21 | 42 | 28.6 | 98 |
| client13 | Perda (pacotes perdidos em n_t=10000) | Beta–Binomial (preditiva Beta-Binomial) | fraca (n0=1) | 479.0 | 458.0 | 494.9 | 17057 | -3.22 | 0.0269 | 437 | 521 | 22.4 | 98 |
| client01 | RTT de download (ms) | Normal–Normal | fraca (n0=1) | 33.73 | 2686 | 23.97 | 1619 | 40.7 | 1.66 | -67.85 | 135.3 | 100 | 77 |
| client01 | RTT de download (ms) | Normal–Normal | informativa (n0=n treino) | 31.65 | 2679 | 23.97 | 1619 | 32.0 | 1.65 | -69.79 | 133.1 | 100 | 77 |
| client01 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 28.66 | 3710 | 23.97 | 1619 | 19.6 | 2.29 | 0.9422 | 158.1 | 100 | 77 |
| client01 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 27.35 | 3358 | 23.97 | 1619 | 14.1 | 2.07 | 0.9044 | 150.6 | 100 | 77 |
| client01 | RTT de upload (ms) | Normal–Normal | fraca (n0=1) | 5.223 | 2.089 | 4.865 | 0.1516 | 7.34 | 13.8 | 2.390 | 8.055 | 100 | 77 |
| client01 | RTT de upload (ms) | Normal–Normal | informativa (n0=n treino) | 6.518 | 2.083 | 4.865 | 0.1516 | 34.0 | 13.7 | 3.690 | 9.347 | 100 | 77 |
| client01 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 5.193 | 0.8622 | 4.865 | 0.1516 | 6.73 | 5.69 | 3.610 | 7.237 | 100 | 77 |
| client01 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 5.810 | 1.076 | 4.865 | 0.1516 | 19.4 | 7.10 | 4.042 | 8.094 | 98.7 | 77 |
| client01 | Throughput de download (Mbps) | Gama–Gama (Beta-prime escalada) | fraca (n0=1) | 722.2 | 207564 | 774.5 | 76688 | -6.75 | 2.71 | 121.6 | 1851 | 97.4 | 77 |
| client01 | Throughput de download (Mbps) | Gama–Gama (Beta-prime escalada) | informativa (n0=n treino) | 648.7 | 166803 | 774.5 | 76688 | -16.2 | 2.18 | 109.4 | 1660 | 97.4 | 77 |
| client01 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 803.0 | 576449 | 774.5 | 76688 | 3.69 | 7.52 | 121.8 | 2794 | 97.4 | 77 |
| client01 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 680.7 | 412581 | 774.5 | 76688 | -12.1 | 5.38 | 103.6 | 2366 | 97.4 | 77 |
| client01 | Throughput de upload (Mbps) | Gama–Gama (Beta-prime escalada) | fraca (n0=1) | 839.9 | 12271 | 856.8 | 5163 | -1.98 | 2.38 | 637.0 | 1071 | 98.7 | 77 |
| client01 | Throughput de upload (Mbps) | Gama–Gama (Beta-prime escalada) | informativa (n0=n treino) | 631.2 | 6912 | 856.8 | 5163 | -26.3 | 1.34 | 478.9 | 804.3 | 19.5 | 77 |
| client01 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | 838.1 | 14274 | 856.8 | 5163 | -2.18 | 2.76 | 628.3 | 1096 | 98.7 | 77 |
| client01 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | 484.1 | 4750 | 856.8 | 5163 | -43.5 | 0.920 | 363.1 | 632.7 | 1.30 | 77 |
| client01 | Perda (pacotes perdidos em n_t=100) | Beta–Binomial (preditiva Beta-Binomial) | fraca (n0=1) | 0.3582 | 0.3589 | 0.2597 | 1.011 | 37.9 | 0.355 | 0 | 2 | 97.4 | 77 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial (preditiva Beta-Binomial) | uniforme Beta(1,1) | 3.644 | 3.651 | 2.753 | 109.2 | 32.4 | 0.0334 | 0 | 8 | 92.2 | 77 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial (preditiva Beta-Binomial) | fraca (n0=1) | 3.717 | 3.724 | 2.753 | 109.2 | 35.0 | 0.0341 | 1 | 8 | 19.5 | 77 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial (preditiva Beta-Binomial) | informativa (n0=n treino) | 10.64 | 10.55 | 2.753 | 109.2 | 286 | 0.0967 | 5 | 17 | 14.3 | 77 |
| client01 | Perda (pacotes perdidos em n_t=10000) | Beta–Binomial (preditiva Beta-Binomial) | fraca (n0=1) | 37.03 | 37.10 | 28.23 | 10987 | 31.2 | 0.00338 | 26 | 49 | 2.60 | 77 |
