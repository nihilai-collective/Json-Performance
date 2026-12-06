
----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26544.1 | 0.116469 | 3021.87ms | 837491 | 1280 | 1.57201e+06 | 30089.3 | 0.00695796 | 0.0931745 | 1(Win) | true |
| Glaze | 4193.27 | 0.178828 | 9857.29ms | 837491 | 80 | 9.28148e+06 | 190470 | 0.102326 | 0.590331 | 2(Loss) | true |
| simdjson (reflection) | 545.975 | 0.096023 | 9200.84ms | 837491 | 40 | 7.89269e+07 | 1.46288e+06 | 0.207175 | 4.5345 | 3(Loss) | true |
