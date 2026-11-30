
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 1760.25 | 0.0779079 | 6803.32ms | 124597 | 2560 | 7.08062e+06 | 67504.7 | 0.144063 | 1.40595 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1739.17 | 0.412514 | 7412.69ms | 124597 | 30 | 2.38302e+06 | 68322.6 | 0.651489 | 1.42301 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1724.86 | 0.340952 | 6723.48ms | 124597 | 80 | 4.41353e+06 | 68889.8 | 0.0891935 | 1.43481 | 2(Tie) | true |
| Jsonifier (two-stage) | 1671.57 | 0.115216 | 7218.15ms | 124597 | 1280 | 8.58622e+06 | 71085.7 | 0.00729477 | 1.48053 | 4(Loss) | true |
| Glaze | 1566.62 | 0.102627 | 7522.49ms | 124597 | 1280 | 7.7558e+06 | 75848.2 | 0.150191 | 1.57975 | 5(Loss) | true |
