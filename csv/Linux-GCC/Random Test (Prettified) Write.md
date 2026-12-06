
----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26203.2 | 0.0724423 | 3026.73ms | 837491 | 4890 | 2.38422e+06 | 30480.8 | 0.453096 | 0.0943924 | 1(Win) | true |
| Glaze | 3733.58 | 0.0565344 | 5465.63ms | 837491 | 1280 | 1.87217e+07 | 213922 | 0.0992999 | 0.662997 | 2(Loss) | true |
| simdjson (reflection) | 561.48 | 0.103137 | 9034.76ms | 837491 | 160 | 3.44379e+08 | 1.42248e+06 | 0.04124 | 4.40928 | 3(Loss) | true |
