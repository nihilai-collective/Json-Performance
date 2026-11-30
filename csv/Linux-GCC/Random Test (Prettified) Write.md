
----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21533 | 0.257526 | 3709.02ms | 837491 | 640 | 5.83946e+06 | 37091.5 | 0.144028 | 0.114877 | 1(Win) | true |
| Glaze | 3589.02 | 0.205284 | 5666.22ms | 837491 | 160 | 3.33918e+07 | 222538 | 0.061052 | 0.689712 | 2(Loss) | true |
| simdjson (reflection) | 526.508 | 0.310582 | 9638.61ms | 837491 | 320 | 7.1032e+09 | 1.51697e+06 | 1.29236 | 4.70183 | 3(Loss) | true |
