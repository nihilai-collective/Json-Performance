
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2492.28 | 0.252674 | 37.8125ms | 905 | 40 | 30.6256 | 346.3 | 0.144175 | 0.928398 | 1(Win) | true |
| Glaze | 2439.55 | 0.074167 | 38.3277ms | 905 | 320 | 22.0317 | 353.784 | 0.0732607 | 0.939655 | 2(Loss) | true |
| simdjson (reflection) | 1322.06 | 0.037323 | 68.3989ms | 905 | 320 | 18.9975 | 652.825 | 0.0239402 | 1.8005 | 3(Loss) | true |
| simdjson (ondemand) | 538.707 | 0.0619023 | 163.818ms | 905 | 40 | 39.3429 | 1602.12 | 0.210058 | 4.52398 | 4(Loss) | true |
