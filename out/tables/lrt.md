# LRT — client13 (A) × client01 (B), contra o server07

α = 0.05. Gamma: k comum = MLE em A∪B. Normal: σ² = variância MLE combinada dentro dos grupos (D23). As duas colunas de W devem coincidir: a fórmula fechada é o −2 log Λ das verossimilhanças.

| variável | modelo | papel | n_A | n_B | Ȳ_A | Ȳ_B | Ȳ (A∪B) | plug-in (k ou σ²) | W (fórmula) | W = −2 log Λ (via logL) | χ²₁ crítico | p-valor | decisão |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Throughput de download (Mbps) | Gamma (k comum) | principal | 325 | 254 | 591.57 | 737.49 | 655.58 | 5.6479 | 39.4167 | 39.4167 | 3.841 | 3.42e-10 | rejeita H0 |
| Throughput de upload (Mbps) | Gamma (k comum) | complemento | 325 | 254 | 291.97 | 846.61 | 535.28 | 3.6338 | 585.430 | 585.430 | 3.841 | < 1e-16 | rejeita H0 |
| RTT de download (ms) | Normal (sigma2 conhecida) | principal | 325 | 254 | 13.428 | 30.788 | 21.044 | 1068.3 | 40.2174 | 40.2174 | 3.841 | 2.27e-10 | rejeita H0 |
| RTT de upload (ms) | Normal (sigma2 conhecida) | complemento | 325 | 254 | 15.407 | 5.1039 | 10.887 | 9.2546 | 1635.36 | 1635.36 | 3.841 | < 1e-16 | rejeita H0 |
