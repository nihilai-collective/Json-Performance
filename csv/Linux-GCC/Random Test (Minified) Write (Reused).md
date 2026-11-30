
----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14591.5 | 0.0741035 | 3797.16ms | 461466 | 40 | 19980.9 | 30160.5 | 0.07842 | 0.347114 | 1.52357 | 0.196782 | 4.29609e-05 | 0.0089557 | 3.44554e-05 | 1(Win) | true |
| simdjson (reflection) | 11929.4 | 0.0376541 | 4466.65ms | 461466 | 640 | 123494 | 36891.1 | 0.0859856 | 0.423159 | 2.22218 | 0.309145 | 0.0016637 | 0.00568536 | 5.43106e-06 | 2(Loss) | true |
| Glaze | 5183.8 | 0.018963 | 9313.82ms | 461466 | 2560 | 663493 | 84896.8 | 0.267748 | 0.973344 | 4.64554 | 0.711034 | 0.00904515 | 0.0120923 | 3.32272e-05 | 3(Loss) | true |
