
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1214.03 | 0.428059 | 5169.05ms | 124597 | 320 | 5.61717e+07 | 97876.8 | 0.151797 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1170.94 | 0.604761 | 5535.37ms | 124597 | 320 | 1.20521e+08 | 101478 | 0.435478 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1166.15 | 0.175333 | 5129.94ms | 124597 | 2560 | 8.17105e+07 | 101896 | 0.203661 | 2(Tie) | true |
| simdjson (reflection) | 1043.28 | 0.182025 | 5774.95ms | 124597 | 2560 | 1.10031e+08 | 113895 | 1.80312 | 4(Loss) | true |
| simdjson (ondemand) | 978.57 | 0.823177 | 6246.31ms | 124597 | 160 | 1.5986e+08 | 121427 | 0.107932 | 5(Loss) | true |
