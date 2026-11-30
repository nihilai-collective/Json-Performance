
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3178.1 | 0.241413 | 5580.06ms | 183677 | 2560 | 4.53248e+07 | 55117.3 | 0.595498 | 0.778594 | 1(Win) | true |
| Jsonifier (two-stage) | 3064.8 | 0.122346 | 5694.38ms | 183677 | 1280 | 6.25885e+06 | 57154.7 | 0.102521 | 0.807367 | 2(Loss) | true |
| simdjson (reflection) | 2489.38 | 0.124585 | 7008.73ms | 183677 | 640 | 4.91854e+06 | 70366.2 | 0.0444951 | 0.994153 | 3(Loss) | true |
| Glaze | 2278.75 | 0.528059 | 8170.48ms | 183677 | 40 | 6.59085e+06 | 76870.3 | 0.388492 | 1.08607 | 4(Loss) | true |
| simdjson (ondemand) | 1942.35 | 0.305367 | 9039.29ms | 183677 | 30 | 2.27519e+06 | 90183.4 | 0.36367 | 1.27423 | 5(Loss) | true |
