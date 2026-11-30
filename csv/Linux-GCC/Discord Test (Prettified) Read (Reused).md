
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4121.25 | 0.0568155 | 3037.67ms | 83958 | 320 | 38989.6 | 19428.2 | 0.207086 | 1.22461 | 5.83202 | 1.12554 | 0.00183812 | 7.92807e-06 | 2.49381e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3274.17 | 0.029476 | 3547.73ms | 83958 | 2560 | 133015 | 24454.6 | 0.088461 | 1.53916 | 7.69613 | 1.21043 | 0.00183304 | 1.31623e-05 | 6.36014e-06 | 2(Loss) | true |
| Glaze | 3248.92 | 0.0568281 | 3548.17ms | 83958 | 1280 | 251064 | 24644.7 | 0.0233846 | 1.55309 | 8.49046 | 1.73169 | 0.00202949 | 7.66752e-06 | 3.03351e-06 | 3(Loss) | true |
| simdjson (reflection) | 2599.19 | 0.0239406 | 4198ms | 83958 | 2560 | 139238 | 30805.2 | 0.00638548 | 1.94315 | 8.59057 | 1.3444 | 0.00229767 | 9.05401e-06 | 2.75435e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2342.9 | 0.0214651 | 4560.49ms | 83958 | 4890 | 263141 | 34174.9 | 0.0465861 | 2.14947 | 9.00966 | 1.51675 | 0.0056412 | 1.08293e-05 | 4.29663e-06 | 5(Loss) | true |
