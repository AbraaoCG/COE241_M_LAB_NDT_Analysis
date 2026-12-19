# Bayes — posterior e comparação com o MLE

MLE e posterior calculados só no treino (D21). Prior fraca vale 1 pseudo-observação; informativa vale n_treino pseudo-observações; média a priori = média dos outros clientes no mesmo servidor (D19).

| cliente | variável | modelo | prior | hiperparâmetros da prior | parâmetro | n treino | MLE (treino) | E[θ|r] | DP[θ|r] | diferença E[θ|r] vs MLE (%) | hiperparâmetros da posterior |
|---|---|---|---|---|---|---|---|---|---|---|---|
| client13 | RTT de download (ms) | Normal–Normal | fraca (n0=1) | mu0=31.1705; tau0^2=54.7037 | μ (ms) | 227 | 13.4108 | 13.4887 | 0.4898 | 0.581 | mu_n=13.4887; tau_n^2=0.239929 |
| client13 | RTT de download (ms) | Normal–Normal | informativa (n0=n treino) | mu0=31.1705; tau0^2=0.240986 | μ (ms) | 227 | 13.4108 | 22.2907 | 0.3471 | 66.2 | mu_n=22.2907; tau_n^2=0.120493 |
| client13 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=2.40137; tau0^2=0.0712711 (escala log) | μ de ln y | 227 | 2.54751 | 2.54686 | 0.01768 | -0.0252 | mu_n=2.54686; tau_n^2=0.000312593 |
| client13 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=2.40137; tau0^2=0.00031397 (escala log) | μ de ln y | 227 | 2.54751 | 2.47444 | 0.01253 | -2.87 | mu_n=2.47444; tau_n^2=0.000156985 |
| client13 | RTT de upload (ms) | Normal–Normal | fraca (n0=1) | mu0=6.90657; tau0^2=1.40878 | μ (ms) | 227 | 15.1383 | 15.1022 | 0.07861 | -0.238 | mu_n=15.1022; tau_n^2=0.00617886 |
| client13 | RTT de upload (ms) | Normal–Normal | informativa (n0=n treino) | mu0=6.90657; tau0^2=0.00620608 | μ (ms) | 227 | 15.1383 | 11.0225 | 0.05570 | -27.2 | mu_n=11.0225; tau_n^2=0.00310304 |
| client13 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=1.75729; tau0^2=0.00412713 (escala log) | μ de ln y | 227 | 2.71488 | 2.71068 | 0.004255 | -0.155 | mu_n=2.71068; tau_n^2=1.81015e-05 |
| client13 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=1.75729; tau0^2=1.81812e-05 (escala log) | μ de ln y | 227 | 2.71488 | 2.23608 | 0.003015 | -17.6 | mu_n=2.23608; tau_n^2=9.0906e-06 |
| client13 | Throughput de download (Mbps) | Gama–Gama (k=156.15) | fraca (n0=1) | a0=156.15; b0=584.958 | β (1/Mbps) | 227 | 0.263913 | 0.263926 | 0.001399 | 0.00498 | a_n=35602.1; b_n=134894 |
| client13 | Throughput de download (Mbps) | Gama–Gama (k=156.15) | informativa (n0=n treino) | a0=35446; b0=132786 | β (1/Mbps) | 227 | 0.263913 | 0.265419 | 0.0009969 | 0.570 | a_n=70891.9; b_n=267095 |
| client13 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=6.03364; tau0^2=0.00989638 (escala log) | μ de ln y | 227 | 6.37974 | 6.37823 | 0.006588 | -0.0238 | mu_n=6.37823; tau_n^2=4.34052e-05 |
| client13 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=6.03364; tau0^2=4.35964e-05 (escala log) | μ de ln y | 227 | 6.37974 | 6.20669 | 0.004669 | -2.71 | mu_n=6.20669; tau_n^2=2.17982e-05 |
| client13 | Throughput de upload (Mbps) | Gama–Gama (k=140.11) | fraca (n0=1) | a0=140.111; b0=464.077 | β (1/Mbps) | 227 | 0.481523 | 0.480270 | 0.002687 | -0.260 | a_n=31945.3; b_n=66515.3 |
| client13 | Throughput de upload (Mbps) | Gama–Gama (k=140.11) | informativa (n0=n treino) | a0=31805.2; b0=105345 | β (1/Mbps) | 227 | 0.481523 | 0.371130 | 0.001472 | -22.9 | a_n=63610.4; b_n=171397 |
| client13 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=5.69485; tau0^2=0.00933902 (escala log) | μ de ln y | 227 | 5.66966 | 5.66977 | 0.006400 | 0.00195 | mu_n=5.66977; tau_n^2=4.09606e-05 |
| client13 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=5.69485; tau0^2=4.11411e-05 (escala log) | μ de ln y | 227 | 5.66966 | 5.68226 | 0.004535 | 0.222 | mu_n=5.68226; tau_n^2=2.05705e-05 |
| client13 | Perda (pacotes perdidos em n_t=100) | Beta–Binomial | fraca (n0=1) | a0=1.36429; b0=98.6357 | p | 227 | 0.0476652 | 0.0475160 | 0.001409 | -0.313 | a_n=1083.36; b_n=21716.6 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial | uniforme Beta(1,1) | a0=1; b0=1 | p | 227 | 0.0480441 | 0.0480480 | 0.0004489 | 0.00829 | a_n=10907; b_n=216095 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial | fraca (n0=1) | a0=13.6429; b0=986.357 | p | 227 | 0.0480441 | 0.0478932 | 0.0004472 | -0.314 | a_n=10919.6; b_n=217080 |
| client13 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial | informativa (n0=n treino) | a0=3096.94; b0=223903 | p | 227 | 0.0480441 | 0.0308435 | 0.0002566 | -35.8 | a_n=14002.9; b_n=439997 |
| client13 | Perda (pacotes perdidos em n_t=10000) | Beta–Binomial | fraca (n0=1) | a0=136.429; b0=9863.57 | p | 227 | 0.0480471 | 0.0478962 | 0.0001414 | -0.314 | a_n=109203; b_n=2.1708e+06 |
| client01 | RTT de download (ms) | Normal–Normal | fraca (n0=1) | mu0=29.5461; tau0^2=2671.07 | μ (ms) | 177 | 33.7522 | 33.7286 | 3.874 | -0.0700 | mu_n=33.7286; tau_n^2=15.006 |
| client01 | RTT de download (ms) | Normal–Normal | informativa (n0=n treino) | mu0=29.5461; tau0^2=15.0908 | μ (ms) | 177 | 33.7522 | 31.6492 | 2.747 | -6.23 | mu_n=31.6492; tau_n^2=7.54539 |
| client01 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=2.41206; tau0^2=1.6981 (escala log) | μ de ln y | 177 | 2.50223 | 2.50173 | 0.09767 | -0.0202 | mu_n=2.50173; tau_n^2=0.00953991 |
| client01 | RTT de download (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=2.41206; tau0^2=0.00959381 (escala log) | μ de ln y | 177 | 2.50223 | 2.45715 | 0.06926 | -1.80 | mu_n=2.45715; tau_n^2=0.0047969 |
| client01 | RTT de upload (ms) | Normal–Normal | fraca (n0=1) | mu0=7.82883; tau0^2=2.07712 | μ (ms) | 177 | 5.20779 | 5.22251 | 0.1080 | 0.283 | mu_n=5.22251; tau_n^2=0.0116692 |
| client01 | RTT de upload (ms) | Normal–Normal | informativa (n0=n treino) | mu0=7.82883; tau0^2=0.0117352 | μ (ms) | 177 | 5.20779 | 6.51831 | 0.07660 | 25.2 | mu_n=6.51831; tau_n^2=0.00586758 |
| client01 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=1.85755; tau0^2=0.0313006 (escala log) | μ de ln y | 177 | 1.63021 | 1.63149 | 0.01326 | 0.0783 | mu_n=1.63149; tau_n^2=0.000175846 |
| client01 | RTT de upload (ms) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=1.85755; tau0^2=0.00017684 (escala log) | μ de ln y | 177 | 1.63021 | 1.74388 | 0.009403 | 6.97 | mu_n=1.74388; tau_n^2=8.84199e-05 |
| client01 | Throughput de download (Mbps) | Gama–Gama (k=2.5325) | fraca (n0=1) | a0=2.53245; b0=574.473 | β (1/Mbps) | 177 | 0.00351047 | 0.00351449 | 0.0001655 | 0.115 | a_n=450.777; b_n=128262 |
| client01 | Throughput de download (Mbps) | Gama–Gama (k=2.5325) | informativa (n0=n treino) | a0=448.244; b0=101682 | β (1/Mbps) | 177 | 0.00351047 | 0.00390849 | 0.0001305 | 11.3 | a_n=896.489; b_n=229370 |
| client01 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=6.0383; tau0^2=0.635069 (escala log) | μ de ln y | 177 | 6.37095 | 6.36909 | 0.05973 | -0.0293 | mu_n=6.36909; tau_n^2=0.0035678 |
| client01 | Throughput de download (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=6.0383; tau0^2=0.00358796 (escala log) | μ de ln y | 177 | 6.37095 | 6.20463 | 0.04236 | -2.61 | mu_n=6.20463; tau_n^2=0.00179398 |
| client01 | Throughput de upload (Mbps) | Gama–Gama (k=57.814) | fraca (n0=1) | a0=57.8144; b0=420.234 | β (1/Mbps) | 177 | 0.0686493 | 0.0688431 | 0.0006786 | 0.282 | a_n=10291; b_n=149484 |
| client01 | Throughput de upload (Mbps) | Gama–Gama (k=57.814) | informativa (n0=n treino) | a0=10233.2; b0=74381.5 | β (1/Mbps) | 177 | 0.0686493 | 0.0915941 | 0.0006402 | 33.4 | a_n=20466.3; b_n=223446 |
| client01 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | fraca (n0=1) | mu0=5.61732; tau0^2=0.0200056 (escala log) | μ de ln y | 177 | 6.72731 | 6.72107 | 0.01060 | -0.0927 | mu_n=6.72107; tau_n^2=0.000112391 |
| client01 | Throughput de upload (Mbps) | Lognormal (Normal–Normal em ln y) | informativa (n0=n treino) | mu0=5.61732; tau0^2=0.000113026 (escala log) | μ de ln y | 177 | 6.72731 | 6.17232 | 0.007518 | -8.25 | mu_n=6.17232; tau_n^2=5.65129e-05 |
| client01 | Perda (pacotes perdidos em n_t=100) | Beta–Binomial | fraca (n0=1) | a0=1.76343; b0=98.2366 | p | 177 | 0.00350282 | 0.00358222 | 0.0004478 | 2.27 | a_n=63.7634; b_n=17736.2 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial | uniforme Beta(1,1) | a0=1; b0=1 | p | 177 | 0.00363842 | 0.00364403 | 0.0001432 | 0.154 | a_n=645; b_n=176357 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial | fraca (n0=1) | a0=17.6343; b0=982.366 | p | 177 | 0.00363842 | 0.00371705 | 0.0001442 | 2.16 | a_n=661.634; b_n=177338 |
| client01 | Perda (pacotes perdidos em n_t=1000) | Beta–Binomial | informativa (n0=n treino) | a0=3121.27; b0=173879 | p | 177 | 0.00363842 | 0.0106364 | 0.0001724 | 192 | a_n=3765.27; b_n=350235 |
| client01 | Perda (pacotes perdidos em n_t=10000) | Beta–Binomial | fraca (n0=1) | a0=176.343; b0=9823.66 | p | 177 | 0.00362429 | 0.00370300 | 4.553e-05 | 2.17 | a_n=6591.34; b_n=1.77341e+06 |
