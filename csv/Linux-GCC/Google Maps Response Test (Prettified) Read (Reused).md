
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4388.21 | 0.0587986 | 1330.48ms | 25388 | 1280 | 13471.8 | 5517.48 | 0.0954271 | 1.14792 | 5.77103 | 0.982118 | 0.00239468 | 7.97005e-06 | 1.84634e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3506.02 | 0.0464044 | 1482.07ms | 25388 | 160 | 1643.11 | 6905.79 | 0.142565 | 1.45115 | 7.22318 | 1.08035 | 0.00290541 | 9.35481e-06 | 9.84717e-07 | 2(Loss) | true |
| simdjson (reflection) | 3274.77 | 0.0522287 | 1532.12ms | 25388 | 320 | 4771.61 | 7393.47 | 0.0518348 | 1.55328 | 6.41823 | 0.919096 | 0.00214385 | 1.02164e-05 | 6.15448e-07 | 3(Loss) | true |
| Glaze | 2583.03 | 0.0960067 | 1728.55ms | 25388 | 40 | 3239.38 | 9373.45 | 0.0304143 | 1.9668 | 8.94356 | 1.70128 | 0.00549275 | 4.92359e-06 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 2539.45 | 0.0828495 | 1748.06ms | 25388 | 640 | 39933.6 | 9534.32 | 0.0476303 | 1.99023 | 8.36777 | 1.38274 | 0.00301927 | 3.49575e-05 | 2.03713e-05 | 5(Loss) | true |
