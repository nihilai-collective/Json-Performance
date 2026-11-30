
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3955.32 | 0.180743 | 915.078ms | 7932 | 30 | 358.466 | 1912.5 | 0.0766297 | 1.33031 | 5.58359 | 1.05345 | 0.000617751 | 2.10119e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3242.55 | 0.170625 | 957.368ms | 7932 | 30 | 475.334 | 2332.9 | 0.151686 | 1.6163 | 6.66717 | 1.05724 | 0.000626156 | 0.000142881 | 0.00010506 | 2(Loss) | true |
| simdjson (reflection) | 2801.99 | 0.0702684 | 997.056ms | 7932 | 1280 | 4606.41 | 2699.7 | 0.0104768 | 1.85357 | 7.69037 | 1.04438 | 0.000536986 | 1.76303e-05 | 2.65932e-06 | 3(Loss) | true |
| Glaze | 2534.5 | 0.0580226 | 1026ms | 7932 | 2560 | 7677.42 | 2984.63 | 0.0143464 | 2.0443 | 8.07527 | 1.55648 | 0.00199996 | 1.74826e-05 | 6.35283e-06 | 4(Loss) | true |
| simdjson (ondemand) | 2400.76 | 0.0402333 | 1045.21ms | 7932 | 320 | 514.268 | 3150.9 | 0.0491173 | 2.17344 | 8.79488 | 1.42234 | 0.000852559 | 1.41831e-05 | 2.75782e-06 | 5(Loss) | true |
