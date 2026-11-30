
----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4303.21 | 0.0813059 | 9502.81ms | 6661989 | 40 | 5.76405e+07 | 1.47643e+06 | 0.22861 | 0.575315 | 1(Win) | true |
| Glaze | 2933.4 | 0.248564 | 6797.43ms | 6661897 | 80 | 2.31857e+09 | 2.16585e+06 | 0.536185 | 0.843923 | 2(Loss) | true |
| simdjson (reflection) | 399.312 | 2.52885 | 10689.7ms | 6661989 | 40 | 6.47576e+12 | 1.59108e+07 | 1.71654 | 6.19991 | 3(Loss) | true |
