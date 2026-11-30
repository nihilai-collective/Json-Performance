
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1364.36 | 0.133344 | 305.567ms | 4215 | 40 | 617.372 | 2946.25 | 0.0594328 | 1.79821 | 1(Win) | true |
| Glaze | 990.534 | 0.340328 | 397.592ms | 4215 | 40 | 7629.77 | 4058.15 | 0.048849 | 2.48247 | 2(Loss) | true |
| simdjson (reflection) | 983.254 | 0.0612825 | 403.483ms | 4215 | 30 | 188.303 | 4088.2 | 0.378118 | 2.50108 | 3(Loss) | true |
| simdjson (ondemand) | 752.077 | 0.1112 | 546.005ms | 4215 | 40 | 1413 | 5344.85 | 0.0420789 | 3.27633 | 4(Loss) | true |
