
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 645.234 | 0.120608 | 8343.25ms | 1834197 | 30 | 3.20725e+08 | 2.711e+06 | 0.435956 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 508.586 | 1.02991 | 5172.16ms | 1834197 | 30 | 3.76431e+10 | 3.43939e+06 | 2.1722 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 505.349 | 0.883849 | 5112.74ms | 1834197 | 40 | 3.74391e+10 | 3.46142e+06 | 0.571797 | 2(Tie) | true |
| Glaze | 490.479 | 0.104361 | 5314.82ms | 1834197 | 80 | 1.10821e+09 | 3.56636e+06 | 1.08313 | 4(Loss) | true |
| simdjson (ondemand) | 395.65 | 0.538808 | 6865.68ms | 1834197 | 80 | 4.53971e+10 | 4.42115e+06 | 1.95451 | 5(Loss) | true |
