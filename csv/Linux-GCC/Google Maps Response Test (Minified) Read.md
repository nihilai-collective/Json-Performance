
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.89 | 0.114099 | 628.397ms | 11812 | 40 | 1949.92 | 6119.23 | 0.12092 | 1.3389 | 1(Win) | true |
| Jsonifier (two-stage) | 1690.18 | 0.112436 | 702.782ms | 11812 | 40 | 2246.23 | 6664.85 | 0.183463 | 1.45858 | 2(Loss) | true |
| Glaze | 1630.58 | 0.118517 | 690.906ms | 11812 | 4890 | 327814 | 6908.44 | 0.00126274 | 1.51238 | 3(Loss) | true |
| simdjson (reflection) | 1453.99 | 0.120454 | 784.724ms | 11812 | 40 | 3483.59 | 7747.5 | 0.0111877 | 1.69713 | 4(Loss) | true |
| simdjson (ondemand) | 1186.64 | 0.149607 | 1003.35ms | 11812 | 30 | 6051.14 | 9493.03 | 0.21793 | 2.08016 | 5(Loss) | true |
