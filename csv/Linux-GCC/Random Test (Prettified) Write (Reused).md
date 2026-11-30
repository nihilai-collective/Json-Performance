
----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17487.3 | 0.0578693 | 5356.55ms | 837491 | 2560 | 1.78835e+06 | 45672.9 | 0.0296985 | 0.288395 | 0.890769 | 0.108429 | 3.18133e-05 | 0.0161285 | 5.62506e-06 | 1(Win) | true |
| Glaze | 5722.36 | 0.0726242 | 7564.93ms | 837491 | 1280 | 1.31517e+07 | 139574 | 0.0223974 | 0.869669 | 4.42726 | 0.728068 | 0.00574465 | 0.0194694 | 2.66887e-05 | 2(Loss) | true |
| simdjson (reflection) | 527.418 | 0.326617 | 9636.86ms | 837491 | 320 | 7.82848e+09 | 1.51435e+06 | 1.0067 | 9.48616 | 37.1827 | 7.1047 | 0.0242044 | 0.352458 | 0.00566449 | 3(Loss) | true |
