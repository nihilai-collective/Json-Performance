
----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7525.09 | 0.0525299 | 3064.43ms | 183677 | 160 | 23923.2 | 23277.9 | 0.121615 | 0.673359 | 3.67744 | 0.501745 | 0.000513673 | 1.49719e-06 | 4.42353e-07 | 1(Win) | true |
| simdjson (ondemand) | 6592.65 | 0.0137332 | 3391.15ms | 183677 | 4890 | 65109.1 | 26570.2 | 0.0957648 | 0.768494 | 4.05966 | 0.475792 | 0.000766905 | 2.68543e-06 | 1.26589e-06 | 2(Loss) | true |
